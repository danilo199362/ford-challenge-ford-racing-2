/* Native Challenge rows are races, including separate races using the same car. */
enum Kind { EVENT, MORE };
typedef struct {int kind,id;} Entry;
typedef struct {int board,theme,page;} Browser;
static int entryAvailable(const Unlocks *u,Entry e){
    return e.kind==MORE||(e.kind==EVENT&&openRace(u,e.id));
}
static const int originalThemes[]={-1,3,4,0,1,5,6,2,7,8,9,10,11,12,13,14,15};
/* The USA group is open from the start because it contains the Crown Victoria.
   Keep the same idle grey as its neighbours without changing event access. */
enum { AmericanTheme=8, GreyDisc=154 };
static int idleDiscBrightness(int theme,int open){
    return open&&theme!=AmericanTheme?255:GreyDisc;
}
/* Keep the stock font, alignment and one line per field in CHALL.UI.
   Laps and the full car/track description remain on the pre-race page. */
typedef struct {wchar_t car[80],track[80],mode[80];} DetailLines;
static void menuCaps(wchar_t *out,size_t cap,const wchar_t *in){
    if(!LCMapStringW(LOCALE_INVARIANT,LCMAP_UPPERCASE,in,-1,out,(int)cap))
        wcscpy_s(out,cap,in);
}
static void eventLines(Race r,DetailLines *lines){
    const Car *model=&cars[r.car];
    const wchar_t *car=model->name;
    if(!strcmp(model->id,"X17"))car=L"AIR FORCE RESERVE FOCUS";
    if(!strcmp(model->id,"X22"))car=L"MUSTANG GT-R CONCEPT";
    menuCaps(lines->car,ARRAYSIZE(lines->car),car);
    menuCaps(lines->track,ARRAYSIZE(lines->track),fcText(tracks[r.track].name));
    if(r.rev)wcscat_s(lines->track,ARRAYSIZE(lines->track),wcslen(lines->track)>18?L" (R)":fcText(L" (INV.)"));
    menuCaps(lines->mode,ARRAYSIZE(lines->mode),fcText(modes[r.mode]));
}

static void themeCaption(int shown,int count,int page,wchar_t *out,size_t size){
    const wchar_t *title=fcText(themes[originalThemes[shown]]);
    wchar_t upper[80];
    if(shown>ORIGINAL_THEMES&&LCMapStringW(LOCALE_INVARIANT,LCMAP_UPPERCASE,title,-1,upper,ARRAYSIZE(upper)))
        title=upper;
    if(count>8)swprintf_s(out,size,L"%ls   %d/%d",title,page+1,(count+6)/7);
    else wcscpy_s(out,size,title);
}
static int listEntries(int theme,Entry *list){
    int n=0;
    for(int i=0;i<NR;i++)if(eventThemes[i]==originalThemes[theme])
        list[n++]=(Entry){EVENT,i};
    return n;
}
static int pageEntries(const Entry *all,int count,int page,Entry out[8]){
    if(count<=8){memcpy(out,all,count*sizeof *out);return count;}
    int pages=(count+6)/7,offset=(page%pages)*7,n=min(7,count-offset);
    memcpy(out,all+offset,n*sizeof *out);
    out[n].kind=MORE;out[n].id=(page+1)%pages;return n+1;
}
