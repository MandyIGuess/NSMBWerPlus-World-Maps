# NSMBWer+ - World Maps Fork
## Changelog

* Removed hardcoded default return nodes when failing an Enemy Ambush (now uses point 0).
* Dynamic resource lists! See `/src/world_maps/data/resource_lists.h` to change these.
* Support for editing World Map culling:
  * See `/src/world_maps/data/culling_actor.h` for Map Actor culling
  * See `/src/world_maps/data/culling_map_model.h` for culling the map itself
  * See `/src/world_maps/data/culling_wm_cloud.h` for culling the World 7 clouds
  * See `/src/world_maps/data/culling_wm_ibara.h` for culling the World 5 vines
* Support for changing which boss is present in a world.
* Fixed a bug where the Tower appears jumped on when bosses jump into a Castle.
* Dehardcoded the HUD icon for the Start Nodes, they will display the direction of the node itself.
* Fixed a bug with CLR route animations where they would improperly report as being completed, thus
making the next route anim (or the course unlock) happen earlier than intended.
* Support for removing World 3-4 (switch course) hardcodes. Uncomment `wm_W304.yaml` in the project YAML to remove them
* Added support for Tower/Castle 2 courses having Star Coins with the retail condition system (no difference is noticable when using LevelInfo)
* Added patches to remove the "hint" messages seen when exiting Toad Houses, Peach's Castle, or getting a Game Over (off by default)
* Added support for changing the "Last Course" list, which controls some behavior regarding 8-Castle's completion, and if the W5 vines spawn
* Added support for playing different background music in sub-areas
  * This is currently limited to existing non-stage BGM tracks (menu tracks and other map themes), however this may be changed in the future
* Updated effect removal patches to properly remove the effect instead of disabling it for the entire World Map system
  * As a result, this splits the patches into multiple parts, allowing for more control over what is and isn't enabled
  * Added missing patch to remove the poison bubbles under the raft in World 5
* Sub-areas can now use unique lighting:
  * It first searches for `WX.blight/blmap`. If not found, it will then try to load `WXa.blight/blmap` instead.
  * The last char can be 'a', 'b', 'c', or 'd', depending on the current sub-area
* Dehardcoded the CLR, SRT, and PAT animations on the World Select islands.
* Sprite 423 (the Toad Brick Block) will now be searched for when checking for valid Toad Rescue stages.
* Support for removing the Toad cutscene after 1-3. Uncomment `wm_kinopio.yaml` to remove it.
