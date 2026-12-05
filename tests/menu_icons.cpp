// SPDX-License-Identifier: LGPL-2.0-only WITH FLTK-exception
#include <fltk_menu_icons.h>
#include <FL/Fl.H>
#include <FL/Fl_Double_Window.H>
#include <FL/Fl_Menu_Button.H>
#include <FL/Fl_PNG_Image.H>
#include <FL/fl_draw.H>
#include <filesystem>
#include <iostream>
#include <memory>
#include <stdexcept>
namespace {
void require(bool v,const char* m) { if(!v) throw std::runtime_error(m); }
void draw_label(const Fl_Label* l,int x,int y,int w,int h,Fl_Align a) { auto label=*l; label.type=FL_NORMAL_LABEL; label.draw(x+8,y,w-16,h,a); }
void measure_label(const Fl_Label* l,int& w,int& h) { auto label=*l; label.type=FL_NORMAL_LABEL; label.measure(w,h); w+=16; }
struct Probe {
    std::string capture; bool seen=false;
    static void cancel(void* data) {
        auto& self=*static_cast<Probe*>(data); auto* popup=Fl::grab(); require(popup,"Native icon popup missing"); self.seen=true;
        Fl::check(); Fl::flush(); std::unique_ptr<Fl_RGB_Image> image(fl_capture_window(popup,0,0,popup->w(),popup->h())); require(image && !fl_write_png(self.capture.c_str(),image.get()),"Cannot capture menu icons");
        const auto key=Fl::e_keysym; Fl::e_keysym=FL_Escape; popup->handle(FL_KEYDOWN); Fl::e_keysym=key; Fl::repeat_timeout(.02,cancel,data);
    }
};
}
// Test native item lifetime and custom label preservation without a CSS dependency.
int main(int argc,char** argv) {
 try {
    require(argc==2,"Supply artifact directory"); const auto directory=std::filesystem::path(argv[1]); std::filesystem::create_directories(directory);
    Fl::set_labeltype(static_cast<Fl_Labeltype>(FL_FREE_LABELTYPE+3),draw_label,measure_label);
    Fl_Double_Window window(420,260,"Menu SVG contracts"); Fl_Menu_Button menu(20,30,160,28,"Actions"); window.end(); window.show(); Fl::check();
    int actions=0; menu.add("Copy",FL_CTRL+'c',[](Fl_Widget*,void* p) { ++*static_cast<int*>(p); },&actions); menu.add("Unavailable",0,nullptr,nullptr,FL_MENU_INACTIVE); menu.add("Check",0,nullptr,nullptr,FL_MENU_TOGGLE|FL_MENU_VALUE);
    auto* items=const_cast<Fl_Menu_Item*>(menu.menu()); const auto type=static_cast<Fl_Labeltype>(FL_FREE_LABELTYPE+3); items[0].labeltype(type);
    const auto* original=items[0].label(); const auto flags=items[2].flags;
    for(bool dark:{false,true}) {
        const auto before=actions;
        menu.color(dark ? fl_rgb_color(32,32,32) : FL_BACKGROUND2_COLOR); menu.textcolor(dark ? FL_WHITE : FL_BLACK); menu.selection_color(fl_rgb_color(0,100,200));
        {
            fltk_toolbar::MenuIcons images(menu);
            const auto ink=dark ? "#ffffff" : "#212121";
            const std::string svg=std::string("<svg xmlns='http://www.w3.org/2000/svg' width='24' height='24'><path fill='")+ink+"' d='M3 3h12v12H3zm6 6h12v12H9z'/></svg>";
            images.svg(0,svg); images.svg(1,svg); images.svg(2,svg);
            require(items[0].labeltype()==FL_MULTI_LABEL && items[0].shortcut()==FL_CTRL+'c' && items[2].flags==flags,"Image labels changed native item behavior");
            bool rejected=false; try { images.svg(0,svg); } catch(const std::invalid_argument&) { rejected=true; } require(rejected,"Duplicate icon accepted");
            Probe probe{(directory/(dark ? "dark.png" : "light.png")).string()}; Fl::add_timeout(.03,Probe::cancel,&probe);
            menu.menu()->popup(window.x()+20,window.y()+80,nullptr,&items[0],&menu); Fl::remove_timeout(Probe::cancel,&probe);
            require(probe.seen && actions==before,"Popup Cancel activated a command");
        }
        require(items[0].label()==original && items[0].labeltype()==type && std::string(items[0].label())=="Copy","Scoped images did not restore original label ownership/type");
        items[0].do_callback(&menu); require(actions==before+1,"Restored command callback changed");
    }
    window.hide(); std::cout<<"PASS native SVG menu, disabled/check/shortcut callbacks, scoped label restoration and popup Cancel\n"; return 0;
 } catch(const std::exception& e) { std::cerr<<e.what()<<'\n'; return 1; }
}
