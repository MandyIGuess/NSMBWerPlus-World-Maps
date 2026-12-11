#include <game.h>

class daWmIsland_c : public dActor_c {
public:
    int onExecute();
    void createMdl();

    // Retail calls
    void setAnmTexSrt(); // 0x808D38D0
    void setAnmClr();    // 0x808D39C0
    void setAnmTexPat();  // 0x808D3AB0

    void setAnmChr(); // 0x808D3E40
    void setFogIdx(); // 0x808D3F30
    void calcAngle(); // 0x808D4470

    mHeapAllocator_c allocator;
    m3d::mdl_c model;
    m3d::anmChr_c anmChr;
    m3d::anmTexSrt_c anmTexSrt;
    m3d::anmClr_c anmClr;
    m3d::anmTexPat_c anmTexPat;
    nw4r::g3d::ResFile resFile; // This is actually the BRRES from 'rcha.arc'

    u8 unk[0x24];
    int currChrAnm;
    u8 unk2[0x8];
    bool isModelCreated;
    bool isVisible;
    u8 unk3[0x3];

    // These next two are repurposed padding bytes
    bool hasCLR;
    bool hasSRT;

    int worldID;
};

void daWmIsland_c::createMdl() {
    char resName[6];

    allocator.link(-1, GameHeaps[0], 0x0, 0x20);
    snprintf(resName, 6, "WS_W%X", worldID + 1);

    nw4r::g3d::ResFile res(getResource(resName, "g3d/model.brres"));
    nw4r::g3d::ResMdl mdl = res.GetResMdl(resName);

    model.setup(mdl, &allocator, 0x32F, 1, 0x0);

    resFile.data = getResource("rcha", "g3d/model.brres");

    // CHR anim
    nw4r::g3d::ResAnmChr resChr = resFile.GetResAnmChr("WS_Select");
    anmChr.setup(mdl, resChr, &allocator, 0x0);
    anmChr.bind(&model, resChr, 0);
    model.bindAnim(&anmChr, 1.0f);
    anmChr.setUpdateRate(1.0f);

    // PAT anim for the language, we'll make this optional
    nw4r::g3d::ResAnmTexPat resPat = res.GetResAnmTexPat(resName);
    if (resPat.data != 0x0) {
        setAnmTexPat();
    }

    // CLR anim
    nw4r::g3d::ResAnmClr resClr = res.GetResAnmClr(resName);
    if (resClr.data != 0x0) {
        hasCLR = true;
        setAnmClr();
    }

    // SRT anim
    nw4r::g3d::ResAnmTexSrt resSrt = res.GetResAnmTexSrt(resName);
    if (resSrt.data != 0x0) {
        hasSRT = true;
        setAnmTexSrt();
    }

    SetupTextures_Map(&model, 1);
    allocator.unlink();
}

int daWmIsland_c::onExecute() {
    if (isModelCreated && isVisible) {
        setFogIdx();
        setAnmChr();
        calcAngle();
        if (currChrAnm != 0) {
            model._vf1C();
            if (hasCLR) {
                anmClr.process();
            }

            if (hasSRT) {
                anmTexSrt.process();
            }
        }
    }

    return true;
}
