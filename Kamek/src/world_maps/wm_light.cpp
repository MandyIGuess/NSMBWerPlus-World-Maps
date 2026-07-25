#include <game.h>
#include <dScWMap_c.h>

extern "C" EGG::LightMgr *GetSceneLightInfo(int);
extern "C" void LoadBlight(EGG::LightMgr *lightMgr, void *res);
extern "C" void LoadBlmap(void *lTexMgr, void *res);

void CreateLightName(char *buffer, const char *fileExt, bool addSubWorld) {
    int worldNo = dScWMap_c::m_WorldNo + 1;
    char sceneNo = 'a' + dScWMap_c::m_SceneNo;

    if (addSubWorld) {
        sprintf(buffer, "light/W%X%c.%s", worldNo, sceneNo, fileExt);
    } else {
        sprintf(buffer, "light/W%X.%s", worldNo, fileExt);
    }
}

void dScWMap_c::initLight(int sceneID) {
    char blightName[32], blmapName[32];

    CreateLightName(blightName, "blight", false);
    CreateLightName(blmapName, "blmap", false);

    // Try to get the lighting for the entire world
    void *blight = DVD_GetFileSilently(GetDVDClass2(), "Env_world", blightName);
    if (blight == 0x0) {
        // Failed, it must be a per-scene light
        CreateLightName(blightName, "blight", true);
        blight = DVD_GetFile(GetDVDClass2(), "Env_world", blightName);
    }

    // Do the same for the lightmap
    void *blmap = DVD_GetFileSilently(GetDVDClass2(), "Env_world", blmapName);
    if (blmap == 0x0) {
        CreateLightName(blmapName, "blmap", true);
        blmap = DVD_GetFile(GetDVDClass2(), "Env_world", blmapName);
    }

    // Load it in
    if ((blight != 0x0) && (blmap != 0x0)) {
        EGG::LightMgr *lightMgr = GetSceneLightInfo(sceneID);
        LoadBlight(lightMgr, blight);
        LoadBlmap(lightMgr->mpLightTexMgr, blmap);
    }
}
