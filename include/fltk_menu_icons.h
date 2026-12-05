// SPDX-License-Identifier: LGPL-2.0-only WITH FLTK-exception
#pragma once
#include <memory>
#include <string>
class Fl_Menu_;
namespace fltk_toolbar {
// Scoped SVG icons for a completely constructed, mutable native menu. GUI thread.
// The menu must outlive this scope; do not add/remove/replace items while attached.
// Items retain captions, custom label types (including CSS), shortcuts and commands.
// svg() validates index/markup/size before changing an item; duplicate indices
// reject. The destructor restores original labels before releasing owned images.
// Intended for a synchronous popup; no widget, stylesheet or document dependency.
class MenuIcons {
public:
    explicit MenuIcons(Fl_Menu_& menu,int screen=-1); // -1: menu owner, or current pointer screen.
    ~MenuIcons();
    MenuIcons(const MenuIcons&)=delete;
    MenuIcons& operator=(const MenuIcons&)=delete;
    void svg(int index,const std::string& markup,int size=16);
private:
    struct Data;
    std::unique_ptr<Data> data_;
};
}
