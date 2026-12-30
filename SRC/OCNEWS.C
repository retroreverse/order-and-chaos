/* OCNEWS.C: new game, news, rumors and the hourly growth */

#include "gcomm.h"
#include "majorbbs.h"
#include "dos.h"
#include "nthorder.h"
#include "ocdefs.h"
#include "worldvar.h"
#include "mainvar.h"
#include "license.h"
#include "octables.h"

/* the news module has its own, mostly unused copies of the editor variables */
char *rgstr;
struct alliance rgally;
struct castle rgcast;
struct player rgplay;
struct army rgarmy;
struct village rgvill;
char rgtown[50];
struct terr rgterr;
struct critter rgcrit;
int rglines;
int rgcount;
char rgfile[40];
int rgtype;
int rgcol;
int rgrow;
int rgmin;
int rgmax;
int *rgint;
char *rgchar;
long *rglong;
char *rgptr;
char *rgscr2;
char *rgscr1;
int rgboxc;
int rgboxr;

void newgame(void)
{

     config.nterrs=nterrs;
     config.nplays=nplays;
     config.nvills=nvills;
     config.nalls=nalls;
     config.narmys=narmys;
     config.ncrits=ncrits;
     config.ncasts=ncasts;
     makterrs();
     makexits();
     config.yakterr=random(nterrs+1);
     terr=ptrblok(terrblk,config.yakterr);
     for (i=0 ; i < 8 ; i++) {
          config.yaks[i]=terr->exits[i];
          terr->exits[i]=random(nterrs)+1;
     }
     terr->troops=0L;
     opntown();
     makvills();
     clstown();
     for (i=0 ; i < (nplays+1) ; i++) {
          play=ptrblok(playblk,i);
          strcpy(play->userid,"");
          for (j=0 ; j < 5 ; j++) {
               play->userid[j]=0;
          }
          sprintf(play->name,"Dead Soul");
          play->name[0]=0;
          play->online=-1;
          play->terr=2;
          play->gold=500L;
          play->army=0;
          play->castle=-1;
          play->exper=0L;
          play->channel=1;
          play->align=0L;
          play->moves=1000;
          play->rank=0;
          play->spare2=0;
          play->id=i;
          play->flags=-1;
     }
     for (i=0 ; i < (nalls+1) ; i++) {
          ally=ptrblok(allyblk,i);
          ally->id=i;
          ally->exper=0L;
          ally->align=0L;
          strcpy(ally->name,"TEST");
          ally->name[0]=0;
          strcpy(ally->passwd,"TEST");
     }
     for (i=0 ; i < (ncasts+1) ; i++) {
          cast=ptrblok(castblk,i);
          cast->terr=0;
          cast->id=i;
          strcpy(cast->name,"NADA");
          cast->owner=0;
          for (j=0 ; j < 6 ; j++) {
               cast->stores[j]=0L;
               cast->workers[j]=0L;
          }
          cast->troops=0L;
          cast->archers=0L;
          cast->plating=0L;
          cast->level=0;
          cast->building=0;
          cast->gold=0L;
          cast->gravwell=0;
          cast->invis=0;
          cast->moat=0;
          cast->arms=0;
          cast->saveday=0;
          cast->savehour=0;
     }
     makcasts();
     for (i=0 ; i < (narmys+1) ; i++) {
          army=ptrblok(armyblk,i);
          army->id=i;
          army->terr=0;
          strcpy(army->name,"");
          army->name[0]=0;
          army->carts=10;
          army->armor=0;
          army->scouts=0;
          army->spies=0;
          army->troops=200L;
          army->kills=0;
          army->owner=0;
          for (j=0 ; j < 6 ; j++) {
               army->load[j]=0;
          }
     }
     for (i=0 ; i < (ncrits+1) ; i++) {
          crit=ptrblok(critblk,i);
          crit->id=i;
          crit->terr=random(nterrs+1);
          crit->dest=0;
          crit->mode=0;
          crit->mood=random(10);
          crit->troops=random(100)+20;
          crit->gold=0L;
          randname();
          strcpy(crit->name,tmp);
          crit->kills=0;
     }
}

void shoinfo(void)
{

     prf("\33[1;37m\n");
     if (vdaptr->player->align > 0L) {
          strcpy(tmp,"Order");
     }
     else if (vdaptr->player->align < 0L) {
          strcpy(tmp,"Chaos");
     }
     else {
          strcpy(tmp,"Nothing");
     }
     prfmsg(INF1,aligns[vdaptr->player->alignlv],ranks[vdaptr->player->rank],vdaptr->player->name,vdaptr->army->name,tmp);
     if (vdaptr->player->alliance > 0) {
          ally=ptrblok(allyblk,vdaptr->player->alliance);
          prfmsg(INF2,ally->name,ally->id);
     }
     prfmsg(INF3,vdaptr->player->moves);
     prfmsg(INF4,(vdaptr->army->carts/12)+1);
     prfmsg(INF5,vdaptr->player->kills);
     prfmsg(INF55,vdaptr->player->deaths);
     bignum(vdaptr->player->exper);
     prfmsg(INF6,who);
     bignum(vdaptr->player->align);
     prfmsg(INF7,who);
     bignum(vdaptr->player->gold);
     prfmsg(INF8,who);
     bignum(vdaptr->army->troops);
     prfmsg(INF9,who);
     if (vdaptr->army->scouts > 0) {
          prfmsg(INF10,vdaptr->army->scouts);
     }
     if (vdaptr->army->spies > 0) {
          prfmsg(INF11,vdaptr->army->spies);
     }
     if (vdaptr->army->armor > 0) {
          prfmsg(INF12,vdaptr->army->armor);
     }
     if (vdaptr->army->potions > 0) {
          prfmsg(INF13,vdaptr->army->potions);
     }
     if (vdaptr->army->griffin > 0) {
          prfmsg(INF14);
     }
     prfmsg(INF15,vdaptr->army->carts);
     for (i=0 ; i < 5 ; i++) {
          if (vdaptr->army->load[i] > 0) {
               prfmsg(INF16,vdaptr->army->load[i],goods[i]);
          }
     }
     prfmsg(INFEN);
}

void telplays(char *text)
{
     for (i=0 ; i < nplays ; i++) {
          play=ptrblok(playblk,i);
          if (play->online > -1) {
               outprf(usrnum);
               prf(text);
               prfmsg(PROMPT,play->moves,play->terr,vdaptr->prompt);
               outprf(play->online);
          }
     }
}

void cntempty(void)
{
     int used;
     int ware;

     vdaptr->empties=0;
     used=0;
     for (ware=0 ; ware < 5 ; ware++) {
          used+=vdaptr->army->load[ware];
     }
     vdaptr->empties=vdaptr->army->carts-used;
}

void chkreg2(void)
{
     char code[4];
     char digit[4];
     char buf[66];
     char out[46];
     int n;
     int prev;

     rgfile[6]=NEWSACT1;
     strcpy(buf,regno);
     rgfile[0]=NEWSACT2;
     for (i=0 ; i < 20 ; i++) {
          regno[i]=0;
          rgfile[3]=NEWSACT3;
          out[i]=0;
     }
     rgfile[5]=NEWSACT4;
     regno[0]=11;
     regno[1]=buf[0];
     regno[2]=buf[1];
     regno[3]=buf[2];
     regno[4]=buf[3];
     rgfile[4]=NEWSACT5;
     regno[5]=buf[5];
     regno[6]=buf[4];
     regno[7]=buf[6];
     rgfile[8]=NEWSACT6;
     regno[8]=buf[7];
     regno[9]=buf[0];
     regno[10]=buf[2];
     rgfile[7]=NEWSACT7;
     regno[11]=buf[5];
     strcpy(buf,NEWSACT8);
     rgfile[12]=0;
     for (i=1 ; i < 12 ; i++) {
          code[0]=regno[i];
          rgfile[2]=NEWSACT9;
          code[1]=0;
          digit[0]=regno[i-1];
          digit[1]=0;
          n=code[0];
          prev=digit[0];
          rgfile[1]=NEWSACT10;
          n=(prev*n)*6;
          if (n > NEWSACT11) {
               while (n > NEWSACT12) {
                    n=n-35;
               }
          }
          out[i-1]=buf[n];
     }
     rgfile[9]=NEWSACT13;
     for (i=0 ; i < NEWSACT14 ; i++) {
          rgfile[11]=NEWSACT15;
          for (j=0 ; j < 20 ; j++) {
               rgfile[10]=NEWSACT16;
               townlin[i*20+j]=0;
          }
     }
     rglines=1;
     rgcount=1;
     regbad=strcmp(out,regkey);
     shohost();
     strcpy(regno,out);
}

int isseen(int terno)
{
     int word;
     int bit;
     int hit;

     if (terno >= 1 && terno <= nterrs) {
          word=terno/16;
          bit=bits[terno%16];
          hit=vdaptr->player->seen[word]&bit;
          if (hit) {
               return(1);
          }
     }
     return(0);
}

void addnews(char *text)
{
     int pos;

     news1->count++;
     if (news1->count > 500) {
          news1->count=0;
     }
     for (pos=0 ; pos < 80 ; pos++) {
          news1->lines[news1->count][pos]=0;
     }
     sprintf(news1->lines[news1->count],"%s\n",text);
}

void rdnews(void)
{
     int len;
     FILE *fp;

     news1=alcmem(newssz1);
     news1->count=0;
     news1->first=0;
     fp=fopen("nth\\nthorder\\NTHORDER.LOG","rt");
     if (fp) {
          tmp[0]=1;
          while (tmp[0] != 0) {
               for (i=0 ; i < 300 ; i++) {
                    tmp[i]=0;
               }
               line=mdfgets(tmp,300,fp);
               if (tmp[0] != 0) {
                    strcpy(news1->lines[news1->count],tmp);
                    news1->count++;
                    if (news1->count > 500) {
                         news1->count=0;
                    }
                    if (news1->count == news1->first) {
                         news1->first++;
                         if (news1->first > 500) {
                              news1->first=0;
                         }
                    }
               }
          }
          fclose(fp);
     }
     else {
          mkdir("nth");
          mkdir("nth\\nthorder");
          i=(config.day/30)+1000;
          j=(config.day%30);
          k=((config.day/30)%12);
          sprintf(tmp,"News Of The Territories: %d day of %s",j,months[k]);
          addnews(tmp);
     }
     config.day++;
     if (news1->count > config.newscnt) {
          config.newscnt=news1->count;
     }
}

void wrnews(void)
{
     FILE *fp;

     fp=fopen("nth\\nthorder\\NTHORDER.LOG","wt");
     if (fp) {
          i=news1->first;
          while (news1->count != i) {
               i++;
               if (news1->lines[i][0] != 0) {
                    fprintf(fp,"%s\n",news1->lines[i]);
               }
               if (i > 500) {
                    i=0;
               }
          }
          fclose(fp);
     }
     else {
          mkdir("nth");
          mkdir("nth\\nthorder");
     }
     free(news1);
}

void newsline(void)
{
     prf(news1->lines[vdaptr->newsno]);
}

void addrumor(char *text)
{
     news2->count++;
     if (news2->count > 500) {
          news2->count=0;
     }
     sprintf(news2->lines[news2->count],"%s\n",text);
}

void rdrumors(void)
{
     int len;
     FILE *fp;

     news2=alcmem(newssz2);
     news2->count=0;
     news2->first=0;
     fp=fopen("nth\\nthorder\\NTHRUMOR.YAK","rt");
     if (fp) {
          tmp[0]=1;
          while (tmp[0] != 0) {
               for (i=0 ; i < 300 ; i++) {
                    tmp[i]=0;
               }
               line=mdfgets(tmp,300,fp);
               strcpy(news2->lines[news2->count],tmp);
               news2->count++;
               if (news2->count > 500) {
                    news2->count=0;
               }
               if (news2->count == news2->first) {
                    news2->first++;
                    if (news2->first > 500) {
                         news2->first=0;
                    }
               }
          }
          fclose(fp);
     }
     else {
          mkdir("nth");
          mkdir("nth\\nthorder");
          addrumor("Hmmmm.....");
     }
}

void wrrumors(void)
{
     FILE *fp;

     fp=fopen("nth\\nthorder\\NTHRUMOR.YAK","wt");
     if (fp) {
          i=news2->first;
          while (news2->count != i) {
               fprintf(fp,"%s",news2->lines[i]);
               i++;
               if (i > 500) {
                    i=0;
               }
          }
          fclose(fp);
     }
     else {
          mkdir("nth");
          mkdir("nth\\nthorder");
     }
     free(news2);
}

void rumorlin(void)
{
     prf("%s\n-=-=-\n",news2->lines[vdaptr->newsno]);
}

void hrvills(void)
{
     int ware;
     int vilno;
     int wasbusy;

     wasbusy=busy;
     busy=0;
     setmbk(nthmb);
     for (vilno=1 ; (nvills+1) > vilno ; vilno++) {
          vill=ptrblok(villblk,vilno);
          vill->guards+=(long)random(5);
          price=(((config.peasants/24L)/nvills)+1L);
          vill->peasants+=price;
          for (ware=0 ; ware < 4 ; ware++) {
               vill->stock[ware]+=((24L*(vill->maxstk[ware]/config.refill))+1L);
               if (vill->stock[ware] > vill->maxstk[ware]) {
                    vill->stock[ware]=vill->maxstk[ware];
               }
          }
     }
     rtkick(1200,hrcasts);
     rstmbk();
     busy=wasbusy;
}

void hrcasts(void)
{
     int ware;
     int casno;
     int wasbusy;

     wasbusy=busy;
     busy=0;
     for (casno=1 ; (ncasts+1) > casno ; casno++) {
          cast=ptrblok(castblk,casno);
          if (cast->name[0] != 0) {
               for (ware=0 ; ware < 6 ; ware++) {
                    if (cast->workers[ware] > 0L) {
                         cast->stores[ware]+=((cast->workers[ware]/prodrat[ware])/24L);
                         cast->troops+=((cast->workers[ware]/peasrat[ware])/24L);
                    }
               }
          }
     }
     rtkick(1200,hrplays);
     rstmbk();
     busy=wasbusy;
}

void hrplays(void)
{
     int plyno;
     int newloc;
     int turns;
     int wasbusy;

     wasbusy=busy;
     busy=0;
     turns=(config.daymoves/24)+1;
     for (plyno=1 ; (nplays+1) > plyno ; plyno++) {
          play=ptrblok(playblk,plyno);
          if (play->userid[0] != 0) {
               play->moves+=turns;
               if (play->moves > config.daymoves) {
                    play->moves=config.daymoves;
               }
          }
          if (play->online < 0 && play->name[0] != 0 && (play->terr < 11 || play->terr > (nterrs-11)) && random(100) > 75) {
               newloc=random(nterrs-50)+25;
               terr=ptrblok(terrblk,newloc);
               if (!terr->troops && terr->castle < 1) {
                    sendmsg(play->name,"Balance","You have been loitering in Haven.");
                    sendmsg(play->name,"Balance","You have been moved elsewhere.");
                    play->terr=newloc;
                    army=ptrblok(armyblk,play->army);
                    sprintf(tmp,"\33[0;31m %s has been moved from Haven.",play->name);
                    addnews(tmp);
                    army->terr=newloc;
                    updarmy(play->army);
                    updplay(play->id);
               }
          }
     }
     rtkick(1200,hrvills);
     rstmbk();
     busy=wasbusy;
}
