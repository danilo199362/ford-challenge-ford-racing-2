/* Shared with the campaign browser. These are MATRIX images, not CARS. */
static const char *const matrixArt[]={
 "49COUPED","49MOVIED","TORINOD","MACH1AD","MACH1SD","MUST68D","MUST68BD","TBIRDD",
 "COBRAD","CROWNVD","FOCSVTD","FORTYD","LIGHTD","POWERD","TBIRD22D","TBIRDMD",
 "EXD","EXPLORED","F10056D","F10065D","F150D","F15004D","F350D","FOCWRCD",
 "FR200D","FR500D","FORDGTD","GT90D","INDIGOD","MACH3D","MUSTCOND","TSDD1","TSCD1","TSBD1","TSAD1",
 "X00D","X01D","X02D","X03D","X04D","X05D","X06D","X07D","X08D","X09D","X10D","X11D","X12D","X13D","X14D","X15D","X16D","X17D","X18D","X19D","X20D","X21D","X22D","X23D"
};
C_ASSERT(ARRAYSIZE(matrixArt)==NC);

/* The reward is independent of the MATRIX thumbnails and the expansion's CARS files. */
static const char *vehiclePrize(int id,const char *original){
    static const char *const art[]={"F16X00","F16X01","F16X02","F16X03","F16X04","F16X05","F16X06","F16X07","F16X08","F16X09","F16X10","F16X11","F16X12","F16X13","F16X14","F16X15","F16X16","F16X17","F16X18","F16X19","F16X20","F16X21","F16X22","F16X23"};
    C_ASSERT(ARRAYSIZE(art)+35==NC);
    return id>=35&&id<NC?art[id-35]:original;
}

/* FR2 stores ten 36-byte pages, each with room for two options.
   A type 2 page with one option is the game's new challenge announcement.
   Its unused second option carries the private caption and signature.
   The ordinary ID fields are zero: no virtual ID enters the native profile. */
enum { NoticeLimit=10, ChallengeTag=0x46434e31 };
typedef struct {
    DWORD kind,choice;
    const char *picture[2];
    DWORD label[2],items,value[2];
} RewardPage;
C_ASSERT(sizeof(RewardPage)==36);

/* Higher vehicle grades have their own notice even when FR2 has already
   unlocked the model. Compare the car's best across all events, not just
   this card. Super Hard does not add a fourth vehicle grade. */
static int upgradedCar39(RaceReward r,int current){
    return r.car>=0&&r.car<NC&&r.oldCar>0&&r.oldCar<r.level&&
           r.level<=3&&current==r.level;
}
static void carArt39(RewardPage *q,int car,const char *picture,DWORD label,DWORD value){
    q->picture[0]=vehiclePrize(car,picture);
    q->label[0]=label;
    q->value[0]=value;
}
/* Prepend a missing stock type 1 page. Keep all other rewards in order
   and leave the last slot free for the post-race shield. */
static int addUpgrade39(RewardPage *q,DWORD *used,DWORD *shown,const RewardPage *page){
    if(*used!=*shown||*used>=NoticeLimit-1||page->kind!=1||page->items!=1)return 0;
    for(DWORD i=0;i<*used;i++)if(q[i].kind==1)return 0;
    memmove(q+1,q,*used*sizeof *q);
    q[0]=*page;
    ++*used;++*shown;
    return 1;
}
/* Some results skip native reward construction entirely. Start a new
   queue only if the previous one is empty or fully acknowledged. */
static int startUpgrade39(RewardPage *q,DWORD *used,DWORD *shown,DWORD *cursor,const RewardPage *page){
    if(*cursor!=*shown||*shown!=*used||*used>NoticeLimit||page->kind!=1||page->items!=1)return 0;
    *cursor=*used=*shown=0;
    return addUpgrade39(q,used,shown,page);
}

/* Keep the stock type-7 unlock page even if the native Racing reward
   was already earned. Never emit it twice on a replay or grade upgrade. */
static void bindDriftNotice(RewardPage *queue,DWORD *used,DWORD *shown,int oldMode){
    if(*used!=*shown||*used>NoticeLimit)return;
    DWORD pos=0;
    for(DWORD i=0;i<*used;i++){
        if(queue[i].kind==1||queue[i].kind==9)pos=i+1;
        if(queue[i].kind!=7||queue[i].items!=1)continue;
        if(!oldMode){queue[i].picture[0]=extraRewardIcon(DriftMode);return;}
        memmove(queue+i,queue+i+1,(*used-i-1)*sizeof *queue);
        --*used;--*shown;
        memset(queue+*used,0,sizeof *queue);
        return;
    }
    if(oldMode||*used>=NoticeLimit-1)return;
    memmove(queue+pos+1,queue+pos,(*used-pos)*sizeof *queue);
    ++*used;++*shown;
    RewardPage *q=queue+pos;
    memset(q,0,sizeof *q);
    q->kind=7;q->items=1;q->picture[0]=extraRewardIcon(DriftMode);
}

static const char *const trackArt[]={"Bay_A","Bay_B","Bay_C","Desert_A","Desert_B","Desert_C","Flor_A","Flor_B","Flor_C","Jungle_A","Jungle_B","Jungle_C","Oval_A","Oval_B","Spring_A","Spring_B","ZALASAF","ZALASBF","ZALASCF","ZENGAF","ZENGBF","ZENGCF","ZJAPAF","ZJAPBF","ZJAPCF","ZOVAL1F","ZOVAL2F","ZPACAF","ZPACBF","ZPACCF"};
C_ASSERT(ARRAYSIZE(trackArt)==NT);

/* FR2 checks the shared base circuit. Replace that decision with the
   actual course AND direction captured before the victory. Reuse type 9
   for the native page, sound and localized track heading. No donor ID. */
enum {TrackTag=0x46435439};
typedef struct {char picture[16];wchar_t title[64];} TrackNotice;
static int bindTrackNotice(TrackNotice *art,RewardPage *queue,DWORD *used,DWORD *shown,
                           Race r,int oldLayout){
    int course=tracks[r.track].course;
    if(*used!=*shown||*used>NoticeLimit)return 0;
    DWORD pos=0,existing=*used;
    for(DWORD i=0;i<*used;i++){
        if(queue[i].kind==9&&queue[i].items==1){existing=i;break;}
        if(queue[i].kind==1)pos=i+1;
    }
    /* Original tracks have one native unlock flag, even for Route 50
       which FR2 considers available from the start. Keep a real FR2 page
       when present, otherwise fill the missing first-win announcement. */
    if(!course&&existing<*used&&queue[existing].label[1]!=TrackTag)return 0;
    if(oldLayout){
        if(existing<*used){
            memmove(queue+existing,queue+existing+1,(*used-existing-1)*sizeof *queue);
            --*used;--*shown;
            memset(queue+*used,0,sizeof *queue);
        }
        return 0;
    }
    if(existing<*used)pos=existing;
    else{
        if(*used>=NoticeLimit-1)return 0;
        memmove(queue+pos+1,queue+pos,(*used-pos)*sizeof *queue);
        ++*used;++*shown;
    }
    // Both ovals have one source picture. FR2 reverses the line in place.
    if(!course)strcpy_s(art->picture,sizeof art->picture,trackArt[r.track]);
    else sprintf_s(art->picture,sizeof art->picture,"F20_%02d%c",course,
        r.rev&&course!=19&&course!=20?'R':'F');
    wcscpy_s(art->title,ARRAYSIZE(art->title),fcText(tracks[r.track].name));
    _wcsupr_s(art->title,ARRAYSIZE(art->title));
    RewardPage *q=queue+pos;
    memset(q,0,sizeof *q);
    q->kind=9;q->items=1;q->picture[0]=art->picture;
    q->label[1]=TrackTag;q->value[1]=(DWORD)art->title;
    q->picture[1]=(const char*)(r.rev?fcText(L"SENSO INVERSO"):fcText(L"SENSO NORMALE"));
    return 1;
}
typedef struct {
    BYTE wasOpen[NR],events[NR];
    int count;
    wchar_t subtitle[NoticeLimit][96];
} NewChallenges;
static void captureOpen(NewChallenges *n,const Unlocks *u){
    n->count=0;
    for(int i=0;i<NR;i++)n->wasOpen[i]=(BYTE)openRace(u,i);
}
static void findOpened(NewChallenges *n,const Unlocks *u){
    n->count=0;
    for(int i=0;i<NR;i++)
        if(!n->wasOpen[i]&&openRace(u,i))n->events[n->count++]=(BYTE)i;
}
/* At most three new credit unlocks and one successor in the same theme.
   The final challenge opens separately. Keep a slot for a later shield. */
static int insertChallenges(NewChallenges *n,RewardPage *queue,DWORD *used,DWORD *shown){
    if(!n->count||n->count>NoticeLimit-1||*used>NoticeLimit-1-n->count||*shown!=*used)return 0;
    DWORD pos=0;
    for(DWORD i=0;i<*used;i++){
        if(queue[i].kind==2)return 0;
        if(queue[i].kind==1||queue[i].kind==9||queue[i].kind==7)pos=i+1;
    }
    memmove(queue+pos+n->count,queue+pos,(*used-pos)*sizeof *queue);
    for(int i=0;i<n->count;i++){
        Race r=races[n->events[i]];
        RewardPage *q=queue+pos+i;
        memset(q,0,sizeof *q);
        q->kind=2;q->items=1;
        q->picture[0]=matrixArt[r.car];
        q->label[1]=ChallengeTag;
        q->value[1]=(DWORD)cars[r.car].name;
        swprintf_s(n->subtitle[i],ARRAYSIZE(n->subtitle[i]),L"%ls - %ls%ls",fcText(modes[r.mode]),fcText(tracks[r.track].name),r.rev?fcText(L" (INVERSO)"):L"");
        q->picture[1]=(const char*)n->subtitle[i];
    }
    *used+=n->count;*shown+=n->count;
    return n->count;
}

/* Each token is tied to one particular event. Only the transition to
   Hard earns it. A native type-5 page uses TROPHY2 and OK has no side effects.
   The unused second option carries the literal label of the token. */
enum {TokenTag=0x46435431};
typedef struct {
    int medal,token;
    char picture[16];
    wchar_t title[64];
} NewAwards;
static void findAwards(NewAwards *a,int oldRank,int oldBest,int event,const Save *s,const Unlocks *u){
    memset(a,0,sizeof *a);
    if(event<0||event>=NR)return;
    int rank=careerRank(u);
    if(oldRank>=1&&rank>oldRank&&rank<6)a->medal=rank;
    if(oldBest>=3||s->won[event]!=3)return;
    for(int f=0;f<SeriesCount;f++)for(int k=0;k<TokensPerSeries;k++){
        if(series[f].event[k]!=event+1)continue;
        a->token=1;
        sprintf_s(a->picture,sizeof a->picture,"HD_%s%d",series[f].token,k+1);
        swprintf_s(a->title,64,fcText(L"%ls - GETTONE %d"),fcText(series[f].title),k+1);
        _wcsupr_s(a->title,64);
        return;
    }
}
typedef struct {DWORD name,description;char icon[16];} MedalArt;
C_ASSERT(sizeof(MedalArt)==24);
static int appendAwards(NewAwards *a,RewardPage *queue,DWORD *used,DWORD *shown,const MedalArt *art){
    int count=!!a->medal+!!a->token;
    if(!count||*used!=*shown||*used>NoticeLimit-1-count)return 0;
    if(a->medal){
        const MedalArt *m=&art[a->medal];
        RewardPage *q=queue+(*used)++;
        memset(q,0,sizeof *q);
        q->kind=5;q->items=1;q->picture[0]=m->icon;q->label[0]=m->name;
    }
    if(a->token){
        RewardPage *q=queue+(*used)++;
        memset(q,0,sizeof *q);
        q->kind=5;q->items=1;q->picture[0]=a->picture;
        q->label[1]=TokenTag;q->value[1]=(DWORD)a->title;
    }
    *shown=*used;
    a->token=a->medal=0;
    return count;
}

/* Only the transition matters. Keep stable text and art until the last OK.
   One event can close a series and several competitions at the same time. */
enum { Shield40=1, Competition40, Trophy40 };
typedef struct {
    int type;
    char picture[16];
    wchar_t title[64];
} Prize40;
typedef struct {
    int next,count;
    Prize40 entries[SeriesCount+CompetitionCount+1];
} Notices40;
static const wchar_t *heading40(int type){
    switch(type){
    case Shield40:return fcText(L"HAI VINTO LO SCUDETTO");
    case Competition40:return fcText(L"HAI VINTO UNA COPPA COMPETIZIONE");
    case Trophy40:return fcText(L"HAI VINTO IL TROFEO FORD CHALLENGE");
    default:return fcText(L"HAI SBLOCCATO UN NUOVO GETTONE");
    }
}
static void prize40(Notices40 *out,int type,const wchar_t *title,const char *prefix,const char *key){
    Prize40 *p=&out->entries[out->count++];
    p->type=type;
    sprintf_s(p->picture,sizeof p->picture,"%s%s",prefix,key);
    wcscpy_s(p->title,ARRAYSIZE(p->title),fcText(title));
    _wcsupr_s(p->title,ARRAYSIZE(p->title));
}
static void detect40(Notices40 *out,const Awards *before,int hadTrophy,const Unlocks *after){
    out->count=out->next=0;
    for(int i=0;i<SeriesCount;i++)
        if(before->seriesWins[i]<TokensPerSeries&&after->awards.seriesWins[i]==TokensPerSeries)
            prize40(out,Shield40,series[i].title,"HD_SHD_",series[i].shield);
    for(int i=0;i<CompetitionCount;i++)
        if(!cupComplete(before,i)&&cupComplete(&after->awards,i))
            prize40(out,Competition40,competitions[i].title,"HD_CMP_",competitions[i].image);
    if(!hadTrophy&&after->challengeTrophy)
        prize40(out,Trophy40,L"FORD CHALLENGE","","Chall");
}
/* Append only after the native queue has been built, including the stock
   shield. When full, wait for the last OK before reusing its ten slots. */
static int append40(Notices40 *a,RewardPage *queue,DWORD *used,DWORD *shown,DWORD *cursor){
    if(a->next>=a->count||*used!=*shown||*cursor>*shown||*used>NoticeLimit)return 0;
    if(*cursor==*shown)*cursor=*shown=*used=0;
    int start=a->next;
    while(a->next<a->count&&*used<NoticeLimit){
        Prize40 *p=&a->entries[a->next++];
        RewardPage *q=queue+(*used)++;
        memset(q,0,sizeof *q);
        q->kind=5;q->items=1;q->picture[0]=p->picture;
        q->label[1]=TokenTag;q->value[1]=(DWORD)p->title;
        q->value[0]=p->type;
    }
    *shown=*used;
    return a->next-start;
}
