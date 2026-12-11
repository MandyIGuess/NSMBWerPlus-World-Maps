# NSMBWer+ - World Maps Fork
## TODO List

* Dehardcoded Palm Tree actors
* Add support for XX-10 -> XX-19 course nodes
* Dehardcoded WM_PAKKUNHEAD
* Dehardcoded WM_IBARA
* Optional ability to remove post 1-3 cutscene (Toad Rescue introduction)
* Fix "ice" point flag not making ice particles (seems like it might need a custom effect?)
* Allow Sprite 423 to count for Rescue Toad check
* Dehardcode sand geysers, potentially the lava geysers too?

### New Features (Not guaranteed):
* Reimplement WM_TOWER course object with fortress-like interactions
* NewerSMBW World Map Shops
* Add support for standalone SRT route anims (they work with an accompanying texMask, but not by themselves?)
* Replacement for World 6 extending pipes that are much more user-friendly(?)
* Add new `anime_NAME` bones that will start playing `NAME` anim (regardless of type, CHR/CLR/SRT)
* Recreate some world map objects found in NSMBDS:
  * Flying red ? blocks with items
  * Star Coin Signs that block paths

### Feature Requests
* Allow for per-world titlescreens via LevelInfo entries (requested by TheMarioMan)
* Add animations that start playing while standing on a specific level node (requested by B1 Gaming)

### Meta
* Add secondary branch based on NSMBWer+ Vanilla
* Apply official symbols in some places(?)
* Overhaul CHANGELOG to use sections and more advanced formatting for easier readability
  * Rename to `FEATURES.md`(?)
