#pragma once
/* FR3 CARDATA.DAT order within each family. FC numbers are one-based.
   For repeat vehicles, the first challenge with that model grants the token. */
typedef struct {
    const wchar_t *title;
    const char *token,*shield;
    int event[4];
} Series;
static const Series series[]={
    {L"Mustang",     "MUS","MUS", {30,38,21,26}},
    {L"Thunderbird", "TBR","TBRD",{57,34,54,51}},
    {L"SVT",         "SVT","SVT", {13,23,40,18}},
    {L"Generazione", "GEN","GEN", {12,2,20,16}},
    {L"Concept",     "CON","CON", {48,59,47,53}},
    {L"GT",          "GT", "GT",  {15,49,52,25}},
    {L"Pick-up",     "TRK","TRCK",{19,45,14,3}}
};
/* Use the displayed Challenge theme, including per-event overrides.
   Furia fuoristrada and Una sfida classica span entire vehicle classes. */
typedef struct {
    const wchar_t *title;
    const char *image;
    int theme,carGroup;
} Competition;
static const Competition competitions[]={
    {L"Inseguimenti da film", "VIN",  1,0},
    {L"Furia fuoristrada",    "OFF", -1,3},
    {L"Una sfida classica",   "SCAR",-1,1},
    {L"Gare fra camion",      "FOC",  9,0},
    {L"Veicoli speciali",     "SVT",  2,0},
    {L"Guerra tra coupé",     "49",  10,0},
    {L"Sfida globale",        "NEW", 11,0},
    {L"Focus vs GT",          "RS",  12,0},
    {L"Gare originali",       "CLAS", 7,0},
    {L"Concept Design",       "CON",  3,0},
    {L"Rally vs camion",      "EUR", 13,0},
    {L"Il circuito Stock Car","FLAG", 6,0},
    {L"Le dimensioni contano","SIZE",14,0},
    {L"Il mondo GT",          "GT",  15,0}
};
enum {
    SeriesCount=ARRAYSIZE(series),CompetitionCount=ARRAYSIZE(competitions),
    TokensPerSeries=4,ImportedCount=SeriesCount*(TokensPerSeries+1)+CompetitionCount,
    TrophyTotal=ORIGINAL_THEMES+NM+3+ImportedCount
};
typedef struct {
    BYTE seriesWins[SeriesCount],cupWins[CompetitionCount],cupSize[CompetitionCount];
    int tokens,shields,cups;
} Awards;
static int inCompetition(int event,int index){
    const Competition *cup=&competitions[index];
    if(cup->carGroup)return cars[races[event].car].group==cup->carGroup;
    return eventThemes[event]==cup->theme;
}
static int tokenWon(const Save *s,int family,int number){
    return s->won[series[family].event[number]-1]>=3;
}
static int cupComplete(const Awards *a,int i){
    return a->cupSize[i]&&a->cupSize[i]==a->cupWins[i];
}
static void computeAwards(const Save *s,Awards *a){
    memset(a,0,sizeof *a);
    for(int i=0;i<SeriesCount;i++){
        for(int k=0;k<TokensPerSeries;k++){
            a->seriesWins[i]+=s->won[series[i].event[k]-1]>0;
            a->tokens+=tokenWon(s,i,k);
        }
        a->shields+=a->seriesWins[i]==TokensPerSeries;
    }
    for(int i=0;i<CompetitionCount;i++){
        for(int event=0;event<NR;event++)if(inCompetition(event,i)){
            a->cupSize[i]++;
            a->cupWins[i]+=s->won[event]>=2;
        }
        a->cups+=cupComplete(a,i);
    }
}
static int earnedImports(const Awards *a){return a->tokens+a->cups+a->shields;}

/* The seven extra campaign pages fit the seven native shield slots.
   The expansion handles navigation between all top-level groups. */
enum { SeriesShields=1,FirstTokens=2,FirstCups=6,EndCareerPages=8 };
static int pageCount(int page){
    return page>=SeriesShields&&page<EndCareerPages?SeriesCount:0;
}
static int stepCareerPage(int *page,int group,int dir){
    if(group!=1)*page=0;
    if(dir!=2&&dir!=3)return 0;
    int next=*page+(dir==3?1:-1);
    if(group==1&&next>=0&&next<EndCareerPages){*page=next;return 1;}
    *page=0;
    return 0;
}
static int resumeCareerPage(int page,int group,int dir,int target){
    if(target!=1)return 0;
    return group!=1&&dir==2?EndCareerPages-1:page;
}
/* The order of the four tokens comes from FR3, not the order in which the
   events open. Recommend the earliest missing event without enforcing an order. */
static int missingSeriesEvent(const Save *save,int family,int *wins){
    int next=NR;
    *wins=0;
    for(int k=0;k<TokensPerSeries;k++){
        int event=series[family].event[k]-1;
        if(save&&save->won[event])(*wins)++;
        else if(event<next)next=event;
    }
    return next==NR?-1:next;
}
static void seriesCaption(const Save *save,int family,int page,wchar_t *title,size_t titleSize,
                          wchar_t *desc,size_t descSize){
    int event;
    if(page==SeriesShields){
        int wins;
        event=missingSeriesEvent(save,family,&wins);
        swprintf_s(title,titleSize,L"%ls  %d/%d",fcText(series[family].title),wins,TokensPerSeries);
        if(event<0){
            wcscpy_s(desc,descSize,fcText(L"Scudetto conquistato! Hai vinto tutte e quattro le sfide."));
            return;
        }
    }else{
        int k=page-FirstTokens;
        event=series[family].event[k]-1;
        swprintf_s(title,titleSize,fcText(L"%ls - Gettone %d"),fcText(series[family].title),k+1);
    }
    const Race r=races[event];
    if(page==SeriesShields)
        swprintf_s(desc,descSize,fcText(L"Vinci a qualsiasi difficoltà con %ls su %ls (%ls)."),
                   cars[r.car].name,fcText(tracks[r.track].name),fcText(dirs[r.rev]));
    else
        swprintf_s(desc,descSize,fcText(L"Vinci a Difficile con %ls. %ls - %ls (%ls)."),
                   cars[r.car].name,fcText(modes[r.mode]),fcText(tracks[r.track].name),fcText(dirs[r.rev]));
}
static int cupIndex(int page,int i){return (page-FirstCups)*SeriesCount+i;}
static void tokenDetail(int page,int i,char *path,size_t size){
    sprintf_s(path,size,"TROPHY2\\HD_%s%d",series[i].token,page-FirstTokens+1);
}
static void awardDetail(int page,int i,char *path,size_t size){
    if(page==SeriesShields)sprintf_s(path,size,"TROPHY2\\HD_SHD_%s",series[i].shield);
    else if(page>=FirstCups)sprintf_s(path,size,"TROPHY2\\HD_CMP_%s",competitions[cupIndex(page,i)].image);
    else tokenDetail(page,i,path,size);
}
static void awardPath(int page,int i,char *path,size_t size){
    if(page==SeriesShields)sprintf_s(path,size,"TROPHY2\\SHD_%s",series[i].shield);
    else if(page<FirstCups)sprintf_s(path,size,"TROPHY2\\TOK_%s%d",series[i].token,page-FirstTokens+1);
    else sprintf_s(path,size,"TROPHY2\\CMP_%s",competitions[cupIndex(page,i)].image);
}
