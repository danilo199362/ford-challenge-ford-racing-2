/* Build-time only. Use the same race table, grid sizes and native
   script format as the briefing and the previous runtime generator. */
#include "Carriera.h"
static void row(FILE *f,const char *id,int player){
    fputs(":PARTICIPANT\n",f);
    if(player)fprintf(f," :TYPE CAR_CONTROL_TYPE_PLAYER_ACTIVE\n :PLAYER_INDEX PLAYER_%d\n",player);
    else fputs(" :TYPE CAR_CONTROL_TYPE_AI_ACTIVE\n",f);
    fprintf(f," :CAR_TYPE %s\n :START_TYPE CALCULATED\n",id);
}
static void writeRace(FILE *f,Race r,int difficulty){
    fprintf(f,":TYPE %s\n:TRACK_TYPE %s\n:NUM_OF_LAPS %d\n:DRIVER_RATING %s\n",
        grammar[engineMode(r)-1],tracks[r.track].donor,r.laps,((const char*[]){"","ROOKIE","SEMI_PRO","EXPERT","FORD_LEGEND"})[difficulty]);
    for(int i=0;i<r.bots;i++)row(f,cars[r.car].donor,0);
    row(f,"CROWN_VICTORIA",1);
    fputs(":TRIGGER\n :TYPE ENTITY_TYPE_TIMER\n :INTERPOLANT 1.0\n :SUBTYPE LAP\n",f);
    if(r.mode==1)fputs(":GATE_SCRIPT\n",f);if(r.mode==5)fputs(":OBSTACLE_SCRIPT\n",f);
    fputs(":END\n",f);
}
int main(void){
    for(int e=0;e<NR;e++)for(int d=1;d<=3;d++){
        char id[9],file[16];
        if(!raceCard(id,e,d))return 1;
        sprintf_s(file,sizeof file,"%s.DAT",id);
        FILE *f=fopen(file,"wx");
        if(!f)return 1;
        writeRace(f,challengeRace(e,d),d);
        int failed=ferror(f);
        if(fclose(f)||failed)return 1;
    }
    return 0;
}
