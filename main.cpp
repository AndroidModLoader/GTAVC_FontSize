#include <mod/amlmod.h>

MYMOD(net.firehead.vcfontsize, GTA:VC FontSize, 1.0, FireHead & RusJJ)
NEEDGAME(com.rockstargames.gtavc)

struct tFontTable
{  
    unsigned short aProportionalValues[208];
    unsigned short nReplacementSpaceChar;
    unsigned short nUnproportionalValue;
};
struct tFontSize
{
    tFontTable aFonts[2];
    unsigned short foreign_table[338];
};

tFontSize* CFont__Size;


#define ARRLEN(a) (sizeof(a)/sizeof(a[0]))

void (*SetDir)(const char*);
uintptr_t (*OpenFile)(const char*, const char*);
const char* (*LoadLine)(uintptr_t);
void (*CloseFile)(uintptr_t);

void LoadFontValues()
{
    unsigned int aValues[8];
    unsigned char id = 0;

    SetDir("");
    uintptr_t file = OpenFile("DATA\\FONTS.DAT", "rb");

    if(!file) return; // FIX_BUGS // using default values

    for ( const char* line = LoadLine(file); line; line = LoadLine(file) )
    {
        if ( line[0] != '#' && line[0] )
        {
            char buffer[256];
            sscanf(line, "%s", buffer); 
            if ( !strcmp(buffer, "[FONT_ID]"))
            {
                line = LoadLine(file);
                sscanf(line, "%d", &aValues[0]);
                id = aValues[0];
            }
            else if ( !strcmp(buffer, "[REPLACEMENT_SPACE_CHAR]") )
            {
                line = LoadLine(file);
                sscanf(line, "%d", &aValues[0]);
                CFont__Size->aFonts[id].nReplacementSpaceChar = aValues[0];
            }
            else if ( !strcmp(buffer, "[PROP]") )
            {
                for ( int i = 0; i < ARRLEN(CFont__Size->aFonts[id].aProportionalValues); i+=8 )
                {
                    line = LoadLine(file);
                    sscanf(line, "%d  %d  %d  %d  %d  %d  %d  %d", &aValues[0], &aValues[1], &aValues[2], &aValues[3], &aValues[4], &aValues[5], &aValues[6], &aValues[7]);
                    unsigned short *pProportionalValues = &CFont__Size->aFonts[id].aProportionalValues[i];
                    for ( int j = 0; j < 8; j++ )
                    {
                        pProportionalValues[j] = aValues[j];
                    }
                }
            }
            else if ( !strcmp(buffer, "[UNPROP]") )
            {
                line = LoadLine(file);
                sscanf(line, "%d", &aValues[0]);
                CFont__Size->aFonts[id].nUnproportionalValue = aValues[0];
            }
        }
    }
    CloseFile(file);
}

DECL_HOOKb(GameInit, const char* s)
{
    if(!GameInit(s)) return false;
    LoadFontValues();
    return true;
}

extern "C" void OnAllModsLoaded()
{
    void* hGTAVC = aml->GetLibHandle("libGTAVC.so");
    if(!hGTAVC) return;

    HOOK(GameInit, aml->GetSym(hGTAVC, "_ZN5CGame10InitialiseEPKc"));

    SET_TO(SetDir, aml->GetSym(hGTAVC, "_ZN8CFileMgr6SetDirEPKc"));
    SET_TO(OpenFile, aml->GetSym(hGTAVC, "_ZN8CFileMgr8OpenFileEPKcS1_"));
    SET_TO(LoadLine, aml->GetSym(hGTAVC, BYBIT("_ZN11CFileLoader8LoadLineEj", "_ZN11CFileLoader8LoadLineEy")));
    SET_TO(CloseFile, aml->GetSym(hGTAVC, BYBIT("_ZN8CFileMgr9CloseFileEj", "_ZN8CFileMgr9CloseFileEy")));
    SET_TO(CFont__Size, aml->GetSym(hGTAVC, "_ZN5CFont4SizeE"));
}