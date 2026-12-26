static Save progress;
static Unlocks unlock;
static int slot=-1,usable,dirty,missingCareer;
/* The extra notice belongs to the qualifying win. Do not change the
   save format or announce old victories when switching profiles. */
static BYTE pendingExpert[3];
static int fullAwardRow(const BYTE *row,int size){
    for(int id=1;id<size;id++)if(row[id]!=1)return 0;
    return 1;
}
static int originalComplete(int pilot){
    return pilot>=0 && pilot<3 &&
        fullAwardRow(baseTrophies[pilot],sizeof baseTrophies[pilot]) &&
        fullAwardRow(baseShields[pilot],sizeof baseShields[pilot]) &&
        fullAwardRow(baseCups[pilot],sizeof baseCups[pilot]);
}
static HANDLE lockFile=INVALID_HANDLE_VALUE;
static wchar_t storeDir[MAX_PATH],statusLine[188];
/* Keep the expansion's cup file in the game's save tree. When the game
   lives under Program Files, never depend on UAC file virtualization for
   the career lock, atomic replacement or log. Each installation has its
   own directory, and each pilot keeps its own lock and save. */
static wchar_t gameStore[MAX_PATH];
static int localCareer;
static int childPath(wchar_t *out,const wchar_t *base,const wchar_t *name){
    return _snwprintf_s(out,MAX_PATH,_TRUNCATE,L"%ls\\%ls",base,name)>0;
}
static int ensureDir(const wchar_t *path){
    if(CreateDirectoryW(path,NULL))return 1;
    DWORD attr=GetFileAttributesW(path);
    return attr!=INVALID_FILE_ATTRIBUTES&&(attr&FILE_ATTRIBUTE_DIRECTORY);
}
static int inPrograms(const wchar_t *dir){
    const wchar_t *vars[]={L"ProgramFiles",L"ProgramFiles(x86)",L"ProgramW6432"};
    for(int i=0;i<ARRAYSIZE(vars);i++){
        wchar_t base[MAX_PATH];
        DWORD n=GetEnvironmentVariableW(vars[i],base,MAX_PATH);
        if(n&&n<MAX_PATH&&!_wcsnicmp(dir,base,n)&&(dir[n]=='\\'||!dir[n]))return 1;
    }
    return 0;
}
static int localPath(wchar_t *root,wchar_t *path,const wchar_t *game){
    wchar_t user[MAX_PATH],key[MAX_PATH];
    DWORD n=GetEnvironmentVariableW(L"LOCALAPPDATA",user,MAX_PATH);
    if(!n||n>=MAX_PATH||!childPath(root,user,L"FordChallenge02")||
       !LCMapStringW(LOCALE_INVARIANT,LCMAP_UPPERCASE,game,-1,key,MAX_PATH))return 0;
    unsigned __int64 hash=14695981039346656037ULL;
    for(int i=0;key[i];i++)hash=(hash^key[i])*1099511628211ULL;
    return _snwprintf_s(path,MAX_PATH,_TRUNCATE,L"%ls\\%016llX",root,hash)>0;
}
static int writableStore(const wchar_t *dir){
    wchar_t file[MAX_PATH];
    if(_snwprintf_s(file,MAX_PATH,_TRUNCATE,L"%ls\\fc-%lu-%lu.tmp",dir,
        GetCurrentProcessId(),GetTickCount())<0)return 0;
    HANDLE h=CreateFileW(file,GENERIC_WRITE|DELETE,0,NULL,CREATE_NEW,
        FILE_ATTRIBUTE_TEMPORARY|FILE_FLAG_DELETE_ON_CLOSE,NULL);
    if(h==INVALID_HANDLE_VALUE)return 0;
    CloseHandle(h);return 1;
}
static wchar_t directionStore40[MAX_PATH];
static int virtualDirections40(const wchar_t *local,const wchar_t *game){
    return _snwprintf_s(directionStore40,MAX_PATH,_TRUNCATE,
           L"%ls\\VirtualStore%ls\\SAVEDATA\\FR2Collection311",local,game+2)>=0;
}
static int initCareerStorage(const wchar_t *game){
    wchar_t parent[MAX_PATH],root[MAX_PATH],path[MAX_PATH];
    if(!childPath(parent,game,L"SAVEDATA")||!childPath(gameStore,parent,L"FordChallenge02")
        ||wcslen(gameStore)>MAX_PATH-24)return 0;
    /* Mirror the expansion's per-installation VirtualStore path, even
       when the career itself lives under LocalAppData\FordChallenge02. */
    directionStore40[0]=0;
    if(inPrograms(game)&&game[1]==L':'){
        wchar_t local[MAX_PATH];
        DWORD n=GetEnvironmentVariableW(L"LOCALAPPDATA",local,MAX_PATH);
        if(n&&n<MAX_PATH&&!virtualDirections40(local,game))directionStore40[0]=0;
    }
    int alt=localPath(root,path,game)&&wcslen(path)<=MAX_PATH-24;
    localCareer=0;
    if(alt&&(inPrograms(game)||GetFileAttributesW(path)!=INVALID_FILE_ATTRIBUTES||
        !ensureDir(parent)||!ensureDir(gameStore)||!writableStore(gameStore))){
        if(!ensureDir(root)||!ensureDir(path))return 0;
        wcscpy_s(storeDir,MAX_PATH,path);localCareer=1;
    }else{
        if(!alt&&(!ensureDir(parent)||!ensureDir(gameStore)))return 0;
        wcscpy_s(storeDir,MAX_PATH,gameStore);
    }
    return 1;
}
static void logLine(const char *s){
    wchar_t path[MAX_PATH];
    if(!*storeDir||!childPath(path,storeDir,L"Sessione.log"))return;
    FILE *f=_wfopen(path,L"a");
    if(f){fprintf(f,"%s\n",s);fclose(f);}
}
static void status(const wchar_t *s){wcsncpy_s(statusLine,188,s,_TRUNCATE);}
static void pathFor(wchar_t *p,const wchar_t *suffix){swprintf_s(p,MAX_PATH,L"%ls\\Pilota%d.%ls",storeDir,slot+1,suffix);}
static int saveNow(void){
    if(!dirty)return 1;
    if(!usable)return 0;
    wchar_t file[MAX_PATH],tmp[MAX_PATH];pathFor(file,L"dat");pathFor(tmp,L"tmp");
    HANDLE f=CreateFileW(tmp,GENERIC_WRITE,0,NULL,CREATE_ALWAYS,FILE_ATTRIBUTE_NORMAL,NULL);
    DWORD wrote=0;BOOL ok=FALSE;
    if(f!=INVALID_HANDLE_VALUE){ok=WriteFile(f,&progress,sizeof progress,&wrote,NULL)&&wrote==sizeof progress&&FlushFileBuffers(f);CloseHandle(f);}
    if(ok&&MoveFileExW(tmp,file,MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH)){dirty=0;missingCareer=0;return 1;}
    status(fcText(L"Salvataggio non riuscito. Controlla lo spazio e i permessi della cartella dei progressi."));return 0;
}
#include "Migrazione.h"
/* The standalone expansion is the sole writer. Read completed sets for
   the final career reward only. No imports into its files or native flags. */
typedef struct {DWORD magic;BYTE earned[3][30];} CollectionSnapshot;
typedef struct {DWORD magic;BYTE earned[NT];DWORD best[NT][2][5];} DriftSnapshot;
static unsigned driftCredit(int pilot){
    wchar_t file[MAX_PATH];
    if(_snwprintf_s(file,MAX_PATH,_TRUNCATE,L"%ls\\..\\FR2Collection311\\Drift%d.dat",*gameStore?gameStore:storeDir,pilot+1)<0)return 0;
    HANDLE f=CreateFileW(file,GENERIC_READ,FILE_SHARE_READ|FILE_SHARE_DELETE,NULL,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,NULL);
    if(f==INVALID_HANDLE_VALUE)return 0;
    DriftSnapshot s;DWORD n=0;
    int valid=GetFileSize(f,NULL)==sizeof s&&ReadFile(f,&s,sizeof s,&n,NULL)&&n==sizeof s&&s.magic==0x35315244;
    CloseHandle(f);
    if(!valid)return 0;
    for(int t=0;t<NT;t++)if(s.earned[t]!=3)return 0;
    return 1u<<DriftMode;
}
/* Racing and Time Attack are available by default in the stock game.
   A flag alone cannot establish that the driver won the Collection cup. */
enum { Racing40=4, TimeAttack40=6, Checked40=(1<<Racing40)|(1<<TimeAttack40) };
typedef struct {DWORD magic;BYTE masks[8][NT];} Directions40;
C_ASSERT(sizeof(Directions40)==244);
static int directionPath40(wchar_t *file,int pilot){
    if(*directionStore40)
        return _snwprintf_s(file,MAX_PATH,_TRUNCATE,L"%ls\\Directions%d.dat",directionStore40,pilot+1)>=0;
    return _snwprintf_s(file,MAX_PATH,_TRUNCATE,L"%ls\\..\\FR2Collection311\\Directions%d.dat",*gameStore?gameStore:storeDir,pilot+1)>=0;
}
static int nativeSet40(const BYTE *badges,int count,int mode){
    if(!badges||count!=16)return 0;
    for(int t=0;t<count;t++)if(badges[t*10+mode+2]!=1)return 0;
    return 1;
}
static unsigned verifiedSets40(int pilot){
    wchar_t file[MAX_PATH];
    if(!directionPath40(file,pilot))return 0;
    Directions40 d={0x34314344};
    int missing=0;
    HANDLE f=CreateFileW(file,GENERIC_READ,FILE_SHARE_READ|FILE_SHARE_DELETE,NULL,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,NULL);
    if(f!=INVALID_HANDLE_VALUE){
        DWORD n=0;
        int valid=GetFileSize(f,NULL)==sizeof d&&ReadFile(f,&d,sizeof d,&n,NULL)&&n==sizeof d&&d.magic==0x34314344;
        CloseHandle(f);
        if(!valid)return 0;
        for(int i=0;i<8;i++)for(int t=0;t<NT;t++)if(d.masks[i][t]>3)return 0;
    }else{
        DWORD e=GetLastError();
        if(e!=ERROR_FILE_NOT_FOUND&&e!=ERROR_PATH_NOT_FOUND)return 0;
        missing=1;
    }
    unsigned earned=0;
    for(int m=Racing40;m<=TimeAttack40;m+=2){
        int complete=1;
        for(int t=0;t<NT;t++)if(d.masks[m][t]!=3){complete=0;break;}
#ifdef FC_RUNTIME
        /* Preserve stock cups backed by a complete native set predating
           the expansion. A single flag or a partial row is insufficient. */
        if(missing&&baseCups[pilot][m+1]==1)
            complete=nativeSet40((const BYTE*)U(0x79b9f4+4*pilot),U(0x79b9bc),m);
#endif
        if(complete)earned|=1u<<m;
    }
    return earned;
}
static unsigned readCupCredits(int pilot){
    if(pilot<0||pilot>=3)return 0;
    unsigned mask=driftCredit(pilot)|verifiedSets40(pilot);
    for(int i=1;i<=8;i++)if(!(Checked40&(1u<<(i-1)))&&baseCups[pilot][i]==1)mask|=1u<<(i-1);
    wchar_t file[MAX_PATH];
    if(_snwprintf_s(file,MAX_PATH,_TRUNCATE,L"%ls\\..\\FR2Collection311\\Pilot%d.dat",*gameStore?gameStore:storeDir,pilot+1)<0)return mask;
    HANDLE f=CreateFileW(file,GENERIC_READ,FILE_SHARE_READ|FILE_SHARE_DELETE,NULL,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,NULL);
    if(f==INVALID_HANDLE_VALUE)return mask;
    CollectionSnapshot s;DWORD n=0;
    int valid=GetFileSize(f,NULL)==sizeof s&&ReadFile(f,&s,sizeof s,&n,NULL)&&n==sizeof s&&s.magic==0x31314346;
    CloseHandle(f);
    if(!valid)return mask;
    unsigned extra=0;
    for(int i=0;i<3;i++){
        int full=1;
        for(int j=0;j<30;j++){
            if(s.earned[i][j]>3)return mask;
            if(s.earned[i][j]!=3)full=0;
        }
        if(full)extra|=1u<<(8+i);
    }
    return mask|extra;
}
static void refreshCareer(void){
    compute(&progress,&unlock);
    if(!unlock.complete)return;
    /* Preserve the legacy fully completed native career without manufacturing
       a single circuit result in either save. Explicit resets clear notices. */
    if(unlock.challengeTrophy&&(progress.noticesShown&FinalAward)&&originalComplete(slot))
        creditCups(&unlock,(1u<<NM)-1);
    else creditCups(&unlock,readCupCredits(slot));
}
static int selectSlot(int next,int reset){
    if(next<0||next>=3){status(fcText(L"Seleziona un profilo pilota nel menu Giocatore singolo."));return 0;}
    if(next!=slot||!usable){
        if(!saveNow())return 0;
        if(lockFile!=INVALID_HANDLE_VALUE){CloseHandle(lockFile);lockFile=INVALID_HANDLE_VALUE;}
        slot=next;usable=0;missingCareer=0;
        memset(&unlock,0,sizeof unlock);
        memset(&progress,0,sizeof progress);progress.format=SaveFormat;
        wchar_t file[MAX_PATH];pathFor(file,L"lock");
        lockFile=CreateFileW(file,GENERIC_READ|GENERIC_WRITE,FILE_SHARE_READ,NULL,OPEN_ALWAYS,FILE_ATTRIBUTE_NORMAL,NULL);
        if(lockFile==INVALID_HANDLE_VALUE){status(fcText(L"Profilo occupato o cartella dei salvataggi non scrivibile."));return 0;}
        pathFor(file,L"dat");
        if(!reset){
            HANDLE f=CreateFileW(file,GENERIC_READ,FILE_SHARE_READ,NULL,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,NULL);
            /* A saved local reset is a real save. Only consult the legacy
               location if the requested local pilot has no file yet. */
            if(f==INVALID_HANDLE_VALUE&&localCareer&&GetLastError()==ERROR_FILE_NOT_FOUND){
                swprintf_s(file,MAX_PATH,L"%ls\\Pilota%d.dat",gameStore,slot+1);
                f=CreateFileW(file,GENERIC_READ,FILE_SHARE_READ,NULL,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,NULL);
                if(f==INVALID_HANDLE_VALUE&&GetLastError()==ERROR_PATH_NOT_FOUND)SetLastError(ERROR_FILE_NOT_FOUND);
            }
            if(f!=INVALID_HANDLE_VALUE){
                BOOL ok=readCareer(f,&progress);
                CloseHandle(f);if(!ok){status(fcText(L"Salvataggio Ford Challenge non leggibile."));return 0;}
            }else if(GetLastError()!=ERROR_FILE_NOT_FOUND){status(fcText(L"Impossibile leggere i progressi del pilota."));return 0;}
            else missingCareer=1;
        }
        usable=1;statusLine[0]=0;
    }
    if(reset){
        pendingExpert[next]=0;
        missingCareer=0;
        memset(&progress,0,sizeof progress);progress.format=SaveFormat;dirty=1;
        status(fcText(L"Nuova carriera. Le prime tre sfide sono disponibili."));
    }else if(missingCareer&&!dirty&&originalComplete(slot)){
        /* The native awards can finish loading after the first slot lookup.
           Never merge into a saved career, including an explicit reset.
           Do not write a file just because the user viewed this pilot. */
        memset(progress.won,3,sizeof progress.won);progress.driftGrade=3;
        progress.noticesShown=ChallengeAward|CollectionAward|FinalAward;
        missingCareer=0;
    }
    refreshCareer();
    return saveNow();
}
static int currentPilot(void){
    int selected=(int)U(0x77c960);DWORD ctx=U(0x52c5d0);
    /* FR2 lends slot zero to the moving demo and restores the real driver
       when the demo has been unloaded. The LAN menu can open during it. */
    if(ctx&&(U(ctx+0xc48)==3||U(ctx+0xc48)==5))selected=(int)U(0x52c554);
    return selectSlot(selected,0);
}
static void __cdecl resetPilot(int selected){selectSlot(selected,1);}
/* Only user-confirmed create/replace actions, never the game's startup
   loop which initialises all three empty slot structures on every boot. */
static DWORD expReset;
__declspec(naked) static void resetHook(void){
    __asm {pushad}
    __asm {push eax}
    __asm {call resetPilot}
    __asm {add esp,4}
    __asm {popad}
    __asm {jmp dword ptr [expReset]}
}
