# fltk_menu_icons.h design

Public GUI-thread-only scoped adapter. Completed mutable menu outlives adapter; stable structure/type/flags are a precondition. Native labels, ownership and actions restore on destruction. See docs/MENU-ICONS.md.

See docs/MENU-ICONS.md for API, ownership and qualification limits.
