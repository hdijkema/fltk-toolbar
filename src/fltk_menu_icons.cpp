// SPDX-License-Identifier: LGPL-2.0-only WITH FLTK-exception
#include <fltk_menu_icons.h>
#include <FL/Fl.H>
#include <FL/Fl_Window.H>
#include <FL/Fl_Menu_.H>
#include <FL/Fl_Multi_Label.H>
#include <FL/Fl_SVG_Image.H>
#include <algorithm>
#include <cmath>
#include <cstring>
#include <stdexcept>
#include <vector>
namespace fltk_toolbar {
struct MenuIcons::Data {
    struct Entry {
        int index=0;
        const char* text=nullptr;
        Fl_Labeltype type=FL_NORMAL_LABEL;
        std::vector<unsigned char> pixels;
        std::unique_ptr<Fl_RGB_Image> image;
        Fl_Multi_Label label{};
    };
    Fl_Menu_& menu;
    const Fl_Menu_Item* items;
    int screen;
    std::vector<std::unique_ptr<Entry>> entries;
    Data(Fl_Menu_& source,int monitor) : menu(source),items(source.menu()),screen(monitor) {}
};
MenuIcons::MenuIcons(Fl_Menu_& menu,int screen) {
    if(screen<-1 || screen>=Fl::screen_count()) throw std::invalid_argument("Invalid menu icon screen");
    if(screen==-1) screen=menu.window() ? menu.window()->screen_num() : Fl::screen_num(Fl::event_x_root(),Fl::event_y_root());
    data_=std::make_unique<Data>(menu,screen);
}
// FLTK still owns its original caption allocation. Put that pointer back before
// native menu cleanup; multilabel and pixel buffers remain scoped here.
MenuIcons::~MenuIcons() {
    if(data_->menu.menu()!=data_->items) return; // Structural mutation violates the documented contract.
    auto* items=const_cast<Fl_Menu_Item*>(data_->items);
    for(const auto& entry:data_->entries) items[entry->index].label(entry->type,entry->text);
}
// Eager RGBA pixels avoid lazy SVG behavior in native popup windows. A transparent
// four-pixel gap preserves original text padding, shortcuts and selection chrome.
void MenuIcons::svg(int index,const std::string& markup,int size) {
    auto& d=*data_;
    if(d.menu.menu()!=d.items || index<0 || index>=d.menu.size() || !d.items[index].label() || size<1 || size>64 || markup.empty()) throw std::invalid_argument("Invalid SVG menu item");
    for(const auto& entry:d.entries) if(entry->index==index) throw std::invalid_argument("Duplicate SVG menu item");
    Fl_SVG_Image source(nullptr,markup.c_str()); if(source.fail()) throw std::invalid_argument("Invalid menu SVG");
    const float scale=Fl::screen_scale(d.screen);
    const int pixels=static_cast<int>(std::ceil(size*scale)),gap=static_cast<int>(std::ceil(4*scale));
    source.resize(pixels,pixels); source.normalize();
    std::unique_ptr<Fl_RGB_Image> raster(static_cast<Fl_RGB_Image*>(source.Fl_RGB_Image::copy(pixels,pixels)));
    if(!raster || raster->fail() || !raster->array || raster->d()!=4) throw std::runtime_error("Cannot render menu SVG");
    auto entry=std::make_unique<Data::Entry>(); entry->index=index; entry->text=d.items[index].label(); entry->type=d.items[index].labeltype();
    const int width=pixels+gap; entry->pixels.resize(static_cast<std::size_t>(width)*pixels*4,0);
    for(int y=0;y<pixels;++y) std::memcpy(entry->pixels.data()+y*width*4,raster->array+y*pixels*4,static_cast<std::size_t>(pixels)*4);
    if(d.items[index].flags&FL_MENU_INACTIVE) for(std::size_t at=0;at<entry->pixels.size();at+=4) {
        const auto gray=static_cast<unsigned char>((entry->pixels[at]+entry->pixels[at+1]+entry->pixels[at+2])/3);
        entry->pixels[at]=entry->pixels[at+1]=entry->pixels[at+2]=gray; entry->pixels[at+3]/=2;
    }
    entry->image=std::make_unique<Fl_RGB_Image>(entry->pixels.data(),width,pixels,4);
    entry->image->scale(size+4,size,0,1);
    entry->label.labela=reinterpret_cast<const char*>(entry->image.get()); entry->label.typea=static_cast<unsigned char>(FL_IMAGE_LABEL);
    entry->label.labelb=entry->text; entry->label.typeb=static_cast<unsigned char>(entry->type);
    auto* label=&entry->label; d.entries.push_back(std::move(entry));
    const_cast<Fl_Menu_Item*>(d.items)[index].multi_label(label);
}
}
