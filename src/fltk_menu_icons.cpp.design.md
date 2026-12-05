# fltk_menu_icons.cpp design

Data owns stable Entry allocations with original text/type, RGBA buffers/images and multilabels. Materialize SVG at the actual screen scale; preserve transparent gap and disabled ink. Publish only after allocation/validation, restore captions before resources die. Host resolves indices after submenu construction.

See docs/MENU-ICONS.md for API, ownership and qualification limits.
