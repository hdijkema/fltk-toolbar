# Scoped native menu SVG icons, fltk-toolbar 0.2

Header `<fltk_menu_icons.h>`; link `fltk-toolbar::fltk-toolbar` (C++17, FLTK/images).
This adds no CSS or application dependency. Build all items and apply any CSS
padding first, then attach images for the synchronous popup:

```cpp
fltk_toolbar::MenuIcons images(menu, source_window.screen_num());
images.svg(copy_index, themed_copy_svg, 16);
menu.popup();
```

The menu must outlive the adapter. Do not add/remove/replace items or change
label types while icons are attached. A popup may append submenu children at
earlier indices during construction: resolve item indices after construction,
preferably by stable command IDs rather than remembering `add()` positions.
The host supplies themed SVG markup. Size is 1..64 logical pixels; invalid screen,
index, markup or duplicate index rejects without replacing a previous label.
The explicit screen supports temporary context menus with no parent window;
-1 derives the menu's owner screen or the current pointer screen.

MenuIcons materializes RGBA pixels at that screen's scale, adds a transparent
four-pixel gap, and combines image and original text/type with Fl_Multi_Label.
Native shortcuts, checked/radio flags, callback arguments and CSS label padding
remain intact. Disabled icons are desaturated and faded when attached; keep menu
state stable for this scope. The destructor restores the exact original caption
pointer/type before releasing multilabels/images. FLTK still owns caption strings.
All operations require the GUI thread. This is a borrowed menu lifetime, not a
menu owner or a mutable menu model.

Tests exercise actual native light/dark popups, check/disabled/shortcut metadata,
custom padded label types, duplicate rejection, cancellation and callback behavior
after restoration. Installed consumers run the same fixtures through exports.
Typelior qualifies the CSS integration and nested context commands separately.
No claim is made for OS input injection or complete accessibility qualification.
