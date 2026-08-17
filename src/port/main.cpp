
#include <dolphin/os.h>

#if _WIN32
#define WIN32_LEAN_AND_MEAN 1
#include <windows.h>
#endif

void OSInitRAM(u32 size);
int gc_main(int argc, const char* argv[]);

int main(int argc, const char* argv[]) {
#ifdef _WIN32
    //const UINT codepage = 932;
    const UINT codepage = CP_UTF8;
    if (IsValidCodePage(codepage)) {
        SetConsoleOutputCP(codepage);
    }
#endif
    OSInitRAM(0);
    OSInit();
    DVDDiskID* disk = DVDGetCurrentDiskID();
    disk->game_version = 0xff; // will enable developer mode
    gc_main(argc, argv);
}

// Some structs for natvis
#pragma push
#pragma pack(1)
struct GXBPCmd {
    u8 cmd;
    u32 v1;
};
struct GXCPCmd {
    u8 cmd;
    u8 v1;
    u32 v2;
};
struct GXXFCmd {
    u8 cmd;
    u16 v1;
    u16 v2;
    u32 v3[1];
};
#pragma pack()
#pragma pop

GXXFRegs debug_xf_reg;
GXBPCmd debug_bp;
GXCPCmd debug_cp;
GXXFCmd debug_xf;
