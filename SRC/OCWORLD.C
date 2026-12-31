/* OCWORLD.C: trading, editors, castles, armies, critters and the making of the world */

#include "gcomm.h"
#include "majorbbs.h"
#include "dos.h"
#include "nthorder.h"
#include "ocdefs.h"
#include "mainvar.h"
#include "license.h"
#include "octables.h"

char *scrptr;  /* screen buffer cursor */
char *strptr;  /* string field address */
struct alliance edally;  /* working alliance record */
struct castle edcast;  /* working castle record */
struct player edplay;  /* working player record */
struct army edarmy;  /* working army record */
struct village edvill;  /* working village record */
char numtown[50];  /* numtown text */
struct terr edterr;  /* territory under edit */
struct critter edcrit;  /* creature under edit */
int hidlins;  /* hidden lines */
int hidcnt;  /* hidden line count */
char hidfile[40];  /* hidfile text */
int fldtyp;  /* field data type */
int fldcol;  /* field column */
int fldrow;  /* field row */
int fldmin;  /* field lower bound */
int fldmax;  /* field upper bound */
char townlin[1000];  /* townlin text */
int *iptr;  /* integer field address */
char *cptr;  /* character pointer */
long *lptr;  /* long integer field address */
char *chrptr;  /* character field address */
int pthdepth;  /* current route depth */
int pthterr[25];  /* pthterr table */
int pthmax;  /* route search limit */
int pthexit[25];  /* pthexit table */
int pthlen;  /* route length */
char *scr2;  /* second screen buffer */
char *scr1;  /* first screen buffer */
int boxcol;  /* box column */
int boxrow;  /* box row */
FILE *townfp;  /* open town file */
int townopen;  /* town file open flag */
int townpfx;  /* town name prefix */
int nms1=0;  /* line count for dialogue file 1 */
int nms2=0;  /* line count for dialogue file 2 */
int nms3=0;  /* line count for dialogue file 3 */
int nms4=0;  /* line count for dialogue file 4 */
int nms5=0;  /* line count for dialogue file 5 */
int notok=0;  /* validation failure */
struct field confld[13]={  /* confld table */
     {2,60,&config.rotrate,0,0,99},
     {3,60,&config.day,0,0,9999},
     {4,60,&config.refill,0,0,9999},
     {5,60,&config.moonday,0,1,28},
     {6,60,&config.season,0,1,4},
     {7,60,&config.handles,0,0,1},
     {8,60,&config.crdrate,0,0,9999},
     {9,60,&config.peasants,1,1,999999L},
     {10,60,&config.daymoves,0,1,32000},
     {11,60,&config.maxdeath,0,1,1000},
     {12,60,&config.ntrail,0,1,5000},
     {13,60,&config.spare[2],5,0,0},
     {1,60,&config.spare[2],99,0,0}
};
struct field allyfld[8]={  /* allyfld table */
     {2,35,edally.name,2,3,30},
     {3,35,edally.passwd,2,3,30},
     {4,60,&edally.exper,1,0,2000000000L},
     {5,60,&edally.align,1,-2000000000L,2000000000L},
     {6,60,&edally.kills,0,0,9999},
     {7,60,&edally.claimed,0,1,28},
     {8,60,&config.spare[2],5,0,0},
     {1,60,&config.spare[2],99,0,0}
};
struct field castfld[21]={  /* castfld table */
     {2,50,&edcast.terr,0,0,5000},
     {3,36,edcast.name,2,3,30},
     {4,12,edcast.stores,1,0,9999999L},
     {4,30,&edcast.stores[1],1,0,9999999L},
     {4,48,&edcast.stores[2],1,0,9999999L},
     {4,66,&edcast.stores[3],1,0,9999999L},
     {5,12,&edcast.owner,0,0,32000},
     {5,30,&edcast.level,0,0,8},
     {5,66,&edcast.building,0,0,99},
     {6,26,edcast.workers,1,0,9999999L},
     {6,60,&edcast.workers[1],1,0,9999999L},
     {7,26,&edcast.workers[2],1,0,9999999L},
     {7,60,&edcast.workers[3],1,0,9999999L},
     {8,26,&edcast.troops,1,0,9999999L},
     {8,60,&edcast.arms,0,0,100},
     {9,26,&edcast.gravwell,3,0,1},
     {9,60,&edcast.invis,3,0,1},
     {10,26,&edcast.gold,1,0,2000000000L},
     {10,60,&edcast.plating,1,0,9999999L},
     {11,60,&config.spare[2],5,0,0},
     {1,60,edcast.spare2,99,0,0}
};
struct field playfld[18]={  /* playfld table */
     {2,36,edplay.userid,2,3,30},
     {3,36,edplay.name,2,3,30},
     {4,20,&edplay.terr,0,1,5000},
     {4,55,&edplay.gold,1,0,999999999L},
     {5,20,&edplay.army,0,0,9999},
     {5,45,&edplay.castle,0,0,9999},
     {5,65,&edplay.kills,0,0,9999},
     {6,27,&edplay.exper,1,0,2000000000L},
     {6,55,&edplay.align,1,-2000000000L,2000000000L},
     {7,27,&edplay.alliance,0,0,9999},
     {7,61,&edplay.channel,0,0,32000},
     {8,27,&edplay.claimed,0,0,32000},
     {8,61,&edplay.moves,0,0,32000},
     {9,27,&edplay.prevterr,0,0,32000},
     {9,61,&edplay.totdeath,0,0,32000},
     {10,27,&edplay.deaths,0,0,32000},
     {11,60,&config.spare[2],5,0,0},
     {1,1,&edplay.deaths,99,0,0}
};
struct field armyfld[17]={  /* armyfld table */
     {2,60,&edarmy.terr,0,1,32000},
     {3,36,edarmy.name,2,3,30},
     {4,15,&edarmy.carts,0,0,32000},
     {4,30,&edarmy.armor,0,0,32000},
     {4,46,&edarmy.scouts,0,0,999},
     {4,58,&edarmy.spies,0,0,999},
     {4,73,&edarmy.griffin,0,0,1},
     {5,15,edarmy.load,0,0,32000},
     {5,30,&edarmy.load[1],0,0,32000},
     {5,46,&edarmy.load[2],0,0,32000},
     {5,65,&edarmy.load[3],0,0,32000},
     {6,15,&edarmy.potions,0,0,999},
     {6,33,&edarmy.troops,1,0,9999999L},
     {6,53,&edarmy.kills,0,0,9999},
     {7,15,&edarmy.owner,0,0,999999L},
     {8,60,&config.spare[2],5,0,0},
     {1,1,&edarmy.owner,99,0,0}
};
struct field villfld[23]={  /* villfld table */
     {2,36,edvill.name,2,3,30},
     {3,17,&edvill.terr,0,1,5000},
     {3,41,&edvill.gold,1,1,99999999L},
     {3,64,&edvill.guards,1,1,99999999L},
     {4,36,edvill.visitor,2,3,30},
     {5,22,edvill.stock,1,1,99999999L},
     {5,50,&edvill.stock[1],1,1,99999999L},
     {6,22,&edvill.stock[2],1,1,99999999L},
     {6,50,&edvill.stock[3],1,1,99999999L},
     {7,22,edvill.maxstk,1,1,99999999L},
     {7,50,&edvill.maxstk[1],1,1,99999999L},
     {8,22,&edvill.maxstk[2],1,1,99999999L},
     {8,50,&edvill.maxstk[3],1,1,99999999L},
     {9,22,edvill.price,1,1,99999999L},
     {9,50,&edvill.price[1],1,1,99999999L},
     {10,22,&edvill.price[2],1,1,99999999L},
     {10,50,&edvill.price[3],1,1,99999999L},
     {11,29,&edvill.building,0,1,999},
     {11,61,&edvill.lastvis,0,1,999},
     {12,29,&edvill.guest,0,1,99999L},
     {12,61,&edvill.peasants,1,1,9999999L},
     {13,60,&config.spare[2],5,0,0},
     {1,1,&edvill.peasants,99,0,0}
};
struct field terrfld[21]={  /* terrfld table */
     {2,56,&edterr.side,0,0,2},
     {3,36,edterr.name,2,3,30},
     {4,15,edterr.exits,0,0,5000},
     {4,23,&edterr.exits[1],0,0,5000},
     {4,31,&edterr.exits[2],0,0,5000},
     {4,39,&edterr.exits[3],0,0,5000},
     {4,47,&edterr.exits[4],0,0,5000},
     {4,55,&edterr.exits[5],0,0,5000},
     {4,63,&edterr.exits[6],0,0,5000},
     {5,31,&edterr.troops,1,0,999999999L},
     {5,56,&edterr.owner,0,0,32000},
     {6,36,&edterr.stance,0,0,3},
     {6,56,&edterr.bodies,0,0,32000},
     {7,36,&edterr.traps,0,0,32000},
     {7,56,&edterr.trapper,0,0,32000},
     {8,36,&edterr.claimant,0,0,32000},
     {9,36,&edterr.village,0,0,32000},
     {9,56,&edterr.castle,0,0,32000},
     {10,36,&edterr.lastvis,0,0,32000},
     {11,60,&config.spare[2],5,0,0},
     {1,1,&edterr.lastvis,99,0,0}
};
struct field critfld[9]={  /* critfld table */
     {2,31,edcrit.name,2,3,30},
     {3,19,&edcrit.terr,0,1,32000},
     {3,44,&edcrit.dest,0,1,32000},
     {3,66,&edcrit.mode,0,1,32000},
     {4,19,&edcrit.kills,0,1,32000},
     {4,41,&edcrit.troops,1,1,999999999L},
     {4,66,&edcrit.gold,1,1,999999999L},
     {5,60,&config.spare[2],5,0,0},
     {1,1,&edcrit.gold,99,0,0}
};
char syllab[50]="algaznofrdigwartomolablerchimxarewpnovola";  /* syllab text */
int scrsiz=4000;  /* screen size in bytes */
int boxpos[9][2]={  /* boxpos table */
     {0,0},
     {0,24},
     {0,50},
     {7,0},
     {7,25},
     {7,52},
     {14,0},
     {14,26},
     {14,52}
};

/* Resolve the upper bound for the editor field. */
void ckfmax(void)
{
     if (fldmax=-1) {
          fldmax=nterrs;
     }
     if (fldmax=-2) {
          fldmax=nplays;
     }
     if (fldmax=-3) {
          fldmax=nvills;
     }
     if (fldmax=-4) {
          fldmax=nalls;
     }
     if (fldmax=-5) {
          fldmax=ncasts;
     }
}

/* Load the selected configuration record. */
void getconf(void)
{
     iptr=confld[vdaptr->sel].ptr;
     strptr=confld[vdaptr->sel].ptr;
     cptr=confld[vdaptr->sel].ptr;
     lptr=confld[vdaptr->sel].ptr;
     fldcol=confld[vdaptr->sel].col;
     fldrow=confld[vdaptr->sel].row;
     fldtyp=confld[vdaptr->sel].type;
     fldmin=confld[vdaptr->sel].min;
     fldmax=confld[vdaptr->sel].max;
}

/* Load the selected alliance record. */
void getally(void)
{
     iptr=allyfld[vdaptr->sel].ptr;
     strptr=allyfld[vdaptr->sel].ptr;
     cptr=allyfld[vdaptr->sel].ptr;
     lptr=allyfld[vdaptr->sel].ptr;
     fldcol=allyfld[vdaptr->sel].col;
     fldrow=allyfld[vdaptr->sel].row;
     fldtyp=allyfld[vdaptr->sel].type;
     fldmin=allyfld[vdaptr->sel].min;
     fldmax=allyfld[vdaptr->sel].max;
}

/* Load the selected castle record. */
void getcast(void)
{
     iptr=castfld[vdaptr->sel].ptr;
     strptr=castfld[vdaptr->sel].ptr;
     cptr=castfld[vdaptr->sel].ptr;
     lptr=castfld[vdaptr->sel].ptr;
     chrptr=castfld[vdaptr->sel].ptr;
     fldcol=castfld[vdaptr->sel].col;
     fldrow=castfld[vdaptr->sel].row;
     fldtyp=castfld[vdaptr->sel].type;
     fldmin=castfld[vdaptr->sel].min;
     fldmax=castfld[vdaptr->sel].max;
}

/* Load the selected player record. */
void getplay(void)
{
     iptr=playfld[vdaptr->sel].ptr;
     strptr=playfld[vdaptr->sel].ptr;
     cptr=playfld[vdaptr->sel].ptr;
     lptr=playfld[vdaptr->sel].ptr;
     chrptr=playfld[vdaptr->sel].ptr;
     fldcol=playfld[vdaptr->sel].col;
     fldrow=playfld[vdaptr->sel].row;
     fldtyp=playfld[vdaptr->sel].type;
     fldmin=playfld[vdaptr->sel].min;
     fldmax=playfld[vdaptr->sel].max;
}

/* Load the selected army record. */
void getarmy(void)
{
     iptr=armyfld[vdaptr->sel].ptr;
     strptr=armyfld[vdaptr->sel].ptr;
     cptr=armyfld[vdaptr->sel].ptr;
     lptr=armyfld[vdaptr->sel].ptr;
     chrptr=armyfld[vdaptr->sel].ptr;
     fldcol=armyfld[vdaptr->sel].col;
     fldrow=armyfld[vdaptr->sel].row;
     fldtyp=armyfld[vdaptr->sel].type;
     fldmin=armyfld[vdaptr->sel].min;
     fldmax=armyfld[vdaptr->sel].max;
}

/* Format the DMA host confirmation. */
void dmaok(void)
{
     char host[20];  /* host text */

     strcpy(host,tmp);
     sprintf(tmp,"  %s DMA host OK'd.",host);
}

/* Load the selected village record. */
void getvill(void)
{
     iptr=villfld[vdaptr->sel].ptr;
     strptr=villfld[vdaptr->sel].ptr;
     cptr=villfld[vdaptr->sel].ptr;
     lptr=villfld[vdaptr->sel].ptr;
     chrptr=villfld[vdaptr->sel].ptr;
     fldcol=villfld[vdaptr->sel].col;
     fldrow=villfld[vdaptr->sel].row;
     fldtyp=villfld[vdaptr->sel].type;
     fldmin=villfld[vdaptr->sel].min;
     fldmax=villfld[vdaptr->sel].max;
}

/* Load the selected territory record. */
void getterr(void)
{
     iptr=terrfld[vdaptr->sel].ptr;
     strptr=terrfld[vdaptr->sel].ptr;
     cptr=terrfld[vdaptr->sel].ptr;
     lptr=terrfld[vdaptr->sel].ptr;
     chrptr=terrfld[vdaptr->sel].ptr;
     fldcol=terrfld[vdaptr->sel].col;
     fldrow=terrfld[vdaptr->sel].row;
     fldtyp=terrfld[vdaptr->sel].type;
     fldmin=terrfld[vdaptr->sel].min;
     fldmax=terrfld[vdaptr->sel].max;
}

/* Load the selected creature record. */
void getcrit(void)
{
     iptr=critfld[vdaptr->sel].ptr;
     strptr=critfld[vdaptr->sel].ptr;
     cptr=critfld[vdaptr->sel].ptr;
     lptr=critfld[vdaptr->sel].ptr;
     chrptr=critfld[vdaptr->sel].ptr;
     fldcol=critfld[vdaptr->sel].col;
     fldrow=critfld[vdaptr->sel].row;
     fldtyp=critfld[vdaptr->sel].type;
     fldmin=critfld[vdaptr->sel].min;
     fldmax=critfld[vdaptr->sel].max;
}

/* Open the trading dialogue. */
void begtrade(void)
{
     vdaptr->item=0;
     asktrade();
}

/* Prompt for the next trade selection. */
void asktrade(void)
{
     int num;  /* entry number */

     num=0;
     cntempty();
     while (!num) {
          if (vdaptr->army->load[vdaptr->item] > 0 && vdaptr->village->price[vdaptr->item] > 0) {
               num=vdaptr->army->load[vdaptr->item];
               if (num > vdaptr->village->stock[vdaptr->item]) {
                    num=vdaptr->village->stock[vdaptr->item];
               }
               prf("\nHow many %s will you sell \33[0;37m<\33[0;37m%d\33[0;33m> \33[1;37m",goods[vdaptr->item],num);
               outprf(usrnum);
               usrptr->substt=505;
               vdaptr->cost=0L;
          }
          else {
               if (vdaptr->empties > 0) {
                    num=vdaptr->empties;
                    if (num > vdaptr->village->stock[vdaptr->item]) {
                         num=vdaptr->village->stock[vdaptr->item];
                    }
                    prf("\nHow many %s will you buy \33[0;33m<\33[0;37m%d\33[0;33m> \33[1;37m",goods[vdaptr->item],num);
                    outprf(usrnum);
                    usrptr->substt=506;
                    vdaptr->cost=0L;
                    num=1;
                    continue;
               }
               vdaptr->item++;
               if (vdaptr->item <= 3) {
                    continue;
               }
          }
          num=1;
     }
}

/* Continue the trade dialogue. */
void nxtrade(void)
{
     vdaptr->item++;
     if (vdaptr->item > 3) {
          usrptr->substt=500;
          prompt();
     }
     else {
          asktrade();
     }
}

/* Start a purchase. */
void begbuy(void)
{
     setsell();
}

/* Start a sale. */
void begsell(void)
{
     setbuy();
}

/* Prompt for the goods to sell. */
void asksell(void)
{
     register int done;  /* completion flag */
     int total;  /* running total */
     int num;  /* entry number */
     int k;

     done=0;
     vdaptr->empties=0;
     vdaptr->line++;
     total=0;
     for (k=0 ; k < 5 ; k++) {
          total+=vdaptr->army->load[k];
     }
     vdaptr->empties=vdaptr->army->carts-total;
     vdaptr->cost=0L;
     vdaptr->amount=0L;
     while (!done) {
          if (vdaptr->army->load[vdaptr->item] > 0 && vdaptr->village->price[vdaptr->item] > 0) {
               num=vdaptr->army->load[vdaptr->item];
               if (num > vdaptr->village->stock[vdaptr->item]) {
                    num=vdaptr->village->stock[vdaptr->item];
               }
               prf("\33[0;36mHow many %s will you sell \33[0;35m<\33[1;37m%d\33[0;35m> \33[1;37m",goods[vdaptr->item],num);
               vdaptr->retst=num;
               outprf(usrnum);
               usrptr->substt=505;
               vdaptr->cost=0L;
          }
          else {
               vdaptr->item++;
               if (vdaptr->item <= 3) {
                    continue;
               }
               vdaptr->item=0;
               askbuy();
          }
          done=1;
     }
}

/* Prompt for the goods to buy. */
void askbuy(void)
{
     int num;  /* entry number */

     num=0;
     while (!num) {
          if (vdaptr->empties > 0 && vdaptr->village->price[vdaptr->item] < 0) {
               num=vdaptr->empties;
               if (num > vdaptr->village->stock[vdaptr->item]) {
                    num=vdaptr->village->stock[vdaptr->item];
               }
               prf("\n\33[0;36mHow many %s will you buy \33[0;35m<\33[1;37m%d\33[0;35m> \33[1;37m",goods[vdaptr->item],num);
               vdaptr->retst=num;
               outprf(usrnum);
               usrptr->substt=506;
               vdaptr->cost=0L;
               num=1;
          }
          else {
               vdaptr->item++;
               if (vdaptr->item > 3) {
                    num=1;
                    usrptr->substt=500;
                    prfmsg(NOBART);
                    prompt();
               }
          }
     }
}

/* Continue the pending sale. */
void nxtsell(void)
{
     vdaptr->item++;
     if (vdaptr->item < 4) {
          asksell();
     }
     else {
          usrptr->substt=500;
          prfmsg(NOBART);
          prompt();
     }
}

/* Calculate the price for the selected goods. */
void calcost(void)
{
     int unit;  /* unit quantity */
     int ratio;  /* relative strength */

     ratio=(vdaptr->village->stock[vdaptr->item]/100L)/(vdaptr->village->maxstk[vdaptr->item]/100L);
     unit=vdaptr->village->price[vdaptr->item];
     if (unit < 0) {
          unit*=-1;
     }
     unit=(unit+ratio)/alignfac[vdaptr->config->econ];
     vdaptr->cost=vdaptr->qty*goodval[vdaptr->item]/unit;
}

/* Begin choosing a route across territories. */
void begpath(void)
{
     for (j=0 ; j < 30 ; j++) {
          vdaptr->path[j]=0;
          vdaptr->path2[j]=0;
          vdaptr->path3[j]=0;
     }
     vdaptr->i=i;
     vdaptr->depth=999;
     vdaptr->j=0;
     vdaptr->item=0;
     vdaptr->sel=0;
     vdaptr->retst=30;
     vdaptr->path[0]=vdaptr->player->terr;
     vdaptr->path3[0]=0;
     usrptr->substt=314;
     prf("Studying maps.");
     outprf(usrnum);
     btuinj(usrnum,240);
}

/* Start listing castles. */
void begcasls(void)
{
     prfmsg(CASLIST);
     outprf(usrnum);
     vdaptr->lstcnt=0;
     vdaptr->lstmax=1;
     vdaptr->recno=0;
     btuinj(usrnum,240);
     vdaptr->listing=103;
}

/* Check ownership against the active player. */
int isowner(int who)
{
     if (who > 1000) {
          newterr=who-1000;
          if (vdaptr->player->alliance == newterr) {
               return(1);
          }
          else {
               return(0);
          }
     }
     else {
          if (vdaptr->find == who) {
               return(1);
          }
     }
     return(0);
}

/* Print one castle listing. */
void casline(void)
{
     cast=ptrblok(castblk,ncasts-1);
     while (!(vdaptr->recno >= ncasts) && !isowner(cast->owner)) {
          vdaptr->recno++;
          cast=ptrblok(castblk,vdaptr->recno);
          if (isowner(cast->owner)) {
               k=vdaptr->recno;
               bignum(cast->troops);
               prf("%4d) %30s %4d %10s  %2d\n",k,cast->name,cast->terr,who,cast->level);
          }
     }
     if (vdaptr->recno < ncasts) {
          vdaptr->lstcnt--;
     }
     else {
          prfmsg(LISTEND);
     }
}

/* Start listing armies. */
void begarmls(void)
{
     prfmsg(ARMLIST);
     outprf(usrnum);
     vdaptr->lstcnt=0;
     vdaptr->lstmax=1;
     vdaptr->recno=0;
     btuinj(usrnum,240);
     vdaptr->listing=102;
}

/* Print one army listing. */
void armline(void)
{
     army=ptrblok(armyblk,narmys);
     while (!(vdaptr->recno >= narmys) && !isowner(army->owner)) {
          vdaptr->recno++;
          army=ptrblok(armyblk,vdaptr->recno);
          if (isowner(army->owner)) {
               k=vdaptr->recno;
               bignum(army->troops);
               prf("%3d)  %30s %4d %10s %4d\n",k,army->name,army->terr,who,army->carts);
          }
     }
     if (vdaptr->recno < narmys) {
          vdaptr->lstcnt--;
     }
     else {
          prfmsg(TELTAL);
          usrptr->substt=316;
     }
}

/* Begin the forces report. */
void begforls(void)
{
     prfmsg(FORLIST);
     outprf(usrnum);
     vdaptr->lstcnt=0;
     vdaptr->lstmax=1;
     vdaptr->recno=0;
     btuinj(usrnum,240);
     vdaptr->listing=100;
     vdaptr->line=0;
}

/* Print a line of the forces report. */
void forline(void)
{
     terr=ptrblok(terrblk,nterrs);
     while (!(vdaptr->recno >= nterrs) && terr->owner != vdaptr->find) {
          vdaptr->recno++;
          terr=ptrblok(terrblk,vdaptr->recno);
          if (terr->troops > 0L && terr->owner == vdaptr->find) {
               vdaptr->line++;
               strcpy(stance,"toll    ");
               if (terr->stance == 1) {
                    strcpy(stance,"defensive");
               }
               if (terr->stance == 4) {
                    strcpy(stance,"offensive");
               }
               bignum(terr->troops);
               prf("%d)    %d   %s   %s troops.\n",vdaptr->line,vdaptr->recno,who,stance);
          }
     }
     if (vdaptr->recno < nterrs) {
          vdaptr->lstcnt--;
     }
}

/* Pick a random saying from the old man. */
void oldsay(void)
{
     int len;  /* length in bytes */
     FILE *fp;  /* open stream */

     fp=fopen("NTH\\NTHORDER\\OLD.YAK","rt");
     for (j=random(nms4)+1 ; j > 0 ; j--) {
          for (i=0 ; i < 300 ; i++) {
               tmp[i]=0;
          }
          line=mdfgets(tmp,300,fp);
     }
     fclose(fp);
     prf("\nThe Old man says '%s'\n",tmp);
     prompt();
}

/* Choose a random line for the baby. */
void babysay(void)
{
     int len;  /* length in bytes */
     FILE *fp;  /* open stream */

     fp=fopen("NTH\\NTHORDER\\BABY.YAK","rt");
     for (j=random(nms5)+1 ; j > 0 ; j--) {
          for (i=0 ; i < 300 ; i++) {
               tmp[i]=0;
          }
          line=mdfgets(tmp,300,fp);
     }
     fclose(fp);
     prfmsg(YAKS,tmp);
}

/* Choose a random chat line. */
void chatsay(void)
{
     int len;  /* length in bytes */
     FILE *fp;  /* open stream */

     fp=fopen("NTH\\NTHORDER\\CHATTER.YAK","rt");
     for (j=random(nms1)+1 ; j > 0 ; j--) {
          for (i=0 ; i < 300 ; i++) {
               tmp[i]=0;
          }
          line=mdfgets(tmp,300,fp);
     }
     fclose(fp);
     prfmsg(YAKS,tmp);
}

/* Choose a random line from BUFFALO.YAK. */
void buffsay(void)
{
     int len;  /* length in bytes */
     FILE *fp;  /* open stream */

     fp=fopen("NTH\\NTHORDER\\BUFFALO.YAK","rt");
     for (j=random(nms2)+1 ; j > 0 ; j--) {
          for (i=0 ; i < 300 ; i++) {
               tmp[i]=0;
          }
          line=mdfgets(tmp,300,fp);
     }
     fclose(fp);
     prfmsg(YAKS,tmp);
}

/* Choose a random line from BIGHAIRY.YAK. */
void hairsay(void)
{
     int len;  /* length in bytes */
     FILE *fp;  /* open stream */

     fp=fopen("NTH\\NTHORDER\\BIGHAIRY.YAK","rt");
     for (j=random(nms3)+1 ; j > 0 ; j--) {
          for (i=0 ; i < 300 ; i++) {
               tmp[i]=0;
          }
          line=mdfgets(tmp,300,fp);
     }
     fclose(fp);
     prfmsg(YAKS,tmp);
}

/* Format the high and low digits into the player number buffer. */
void bignum(long num)
{
     int high;  /* upper search bound */
     int low;  /* lower search bound */
     char front[40];  /* front text */
     char back[40];  /* back text */

     high=(num/10000L);
     low=(num%10000L);
     strcpy(back,"");
     strcpy(front,"");
     if (high > 0) {
          sprintf(front,"%d",high);
     }
     sprintf(back,"%d",low);
     if (strlen(back) < 4 && high > 0) {
          while (strlen(back) < 4) {
               strcpy(who,back);
               sprintf(back,"0%s",who);
          }
     }
     sprintf(who,"%s%s",front,back);
     sprintf(vdaptr->numtxt,"%s%s",front,back);
}

/* Show moves remaining and the current territory. */
void prompt(void)
{
     prfmsg(PROMPT,vdaptr->player->moves,vdaptr->player->terr,vdaptr->prompt);
     outprf(usrnum);
}

/* Redisplay the prompt on another channel. */
void othprompt(int chan)
{
     othvda=vdaoff(chan);
     prfmsg(PROMPT,othvda->player->moves,othvda->player->terr,othvda->prompt);
     outprf(othvda->player->online);
}

/* Validate numeric input. */
int cknum(int kind,char *str)
{
     int k;
     long num;  /* entry number */

     k=0;
     if (str[0] != 0) {
          while (str[k] != 0) {
               if (str[k] == '-') {
                    return(1);
               }
          }
     }
     if (kind == 1) {
          num=atol(str);
          if (num < 0L) {
               return(1);
          }
     }
     if (kind == 0) {
          k=atoi(str);
          if (k < 0) {
               return(1);
          }
     }
     return(0);
}

/* Sort the ranking indices for display. */
void sortall(void)
{
     struct alliance *nxtally;  /* working alliance record */
     struct player *hi;  /* working player record */
     struct player *lo;  /* working player record */
     int done;  /* completion flag */

     done=0;
     for (i=0 ; i < nplays-1 ; i++) {
          plysort[i]=i+1;
     }
     for (i=0 ; i < nalls-1 ; i++) {
          allsort[i]=i+1;
     }
     while (done == 0) {
          j=1;
          done=1;
          while (j < nplays-1) {
               hi=(struct player *)ptrblok(playblk,plysort[j-1]);
               lo=(struct player *)ptrblok(playblk,plysort[j]);
               if (hi->exper > 0L && lo->exper > 0L) {
               }
               if (lo->exper-hi->exper > 0L) {
                    done=0;
                    k=plysort[j];
                    plysort[j]=plysort[j-1];
                    plysort[j-1]=k;
               }
               j++;
          }
     }
     done=0;
     while (done == 0) {
          j=1;
          done=1;
          while (j < nalls) {
               ally=ptrblok(allyblk,allsort[j-1]);
               nxtally=ptrblok(allyblk,allsort[j]);
               if (nxtally->exper > ally->exper) {
                    done=0;
                    k=allsort[j];
                    allsort[j]=allsort[j-1];
                    allsort[j-1]=k;
               }
               j++;
          }
     }
}

/* Begin the standings report. */
void begscore(void)
{
     vdaptr->sel=0;
     vdaptr->retst=usrptr->substt;
     usrptr->substt=997;
     btuinj(usrnum,240);
}

/* Emit one line of the listing. */
void dumpline(void)
{
     struct terr *ter;  /* territory number */
     struct village *vil;  /* working village record */

     vdaptr->newsno=1;
     vdaptr->sel++;
     switch (vdaptr->key) {
     case '1':
          if (vdaptr->sel > nterrs) {
               prf("<END>\n");
               outprf(usrnum);
               break;
          }
          if (!isseen(vdaptr->sel)) {
               return;
          }
          ter=ptrblok(terrblk,vdaptr->sel);
          prf("(%d)",vdaptr->sel);
          if (ter->side == 1) {
               prf("O");
          }
          else if (ter->side == 2) {
               prf("C");
          }
          else {
               prf("V");
          }
          for (i=0 ; i < 8 ; i++) {
               if (ter->exits[i] > 0 && ter->exits[i] < nterrs+1) {
                    prf(">%d",ter->exits[i]);
               }
          }
          prf("<\n");
          outprf(usrnum);
          return;
     case '2':
          if (vdaptr->sel < nvills) {
               vil=ptrblok(villblk,vdaptr->sel);
               if (vil->terr > 0 && isseen(vil->terr)) {
                    prf("(%d)",vil->id);
                    prf("%d",vil->terr);
                    for (i=0 ; i < 4 ; i++) {
                         if (vil->price[i] > 0) {
                              prf(">B");
                         }
                         else {
                              prf(">S");
                         }
                         bignum(vil->stock[i]);
                         prf(">%s",who);
                         bignum(vil->maxstk[i]);
                         prf(">%s",who);
                    }
                    prf("<\n");
                    outprf(usrnum);
                    return;
               }
          }
          else {
               prf("<END>\n");
               vdaptr->newsno=0;
               outprf(usrnum);
               return;
          }
          outprf(usrnum);
          return;
     }
     vdaptr->newsno=0;
}

/* Handle entry into a village. */
void entvill(void)
{
     char nowtxt[40];  /* nowtxt text */
     char maxtxt[40];  /* maxtxt text */

     vdaptr->player->moves--;
     if (vdaptr->village->building > 0) {
          prfmsg(VLNTDN,vdaptr->village->building);
          usrptr->substt=300;
          strcpy(vdaptr->prompt,"Command");
     }
     else {
          sprintf(tmp,"%s enters %s.\n",vdaptr->player->name,vdaptr->village->name);
          telterr(vdaptr->player->terr,tmp);
          vdaptr->player->castle=-vdaptr->village->id;
          prf("\33[1;33mLast visited by %s ",vdaptr->village->visitor);
          if (!vdaptr->village->lastvis) {
               prf("today.\n\n");
          }
          else {
               prf("%d days ago.\n\n",vdaptr->village->lastvis);
          }
          strcpy(vdaptr->village->visitor,vdaptr->player->name);
          vdaptr->village->lastvis=0;
          prf("\33[1;36m     The Market In Village %s.\n",vdaptr->village->name);
          prf("     Commodity    %6s %6s  %3s  \33[1;37m\n","Now","Max","   ");
          for (i=0 ; i < 4 ; i++) {
               bignum(vdaptr->village->stock[i]);
               strcpy(&nowtxt[i*10],who);
               bignum(vdaptr->village->maxstk[i]);
               strcpy(&maxtxt[i*10],who);
               if (vdaptr->village->price[i] > 0) {
                    prf("     Buy :%7s %6s %6s\n",goods[i],&nowtxt[i*10],&maxtxt[i*10]);
               }
               else {
                    prf("     Sell:%7s %6s %6s\n",goods[i],&nowtxt[i*10],&maxtxt[i*10]);
               }
          }
          outprf(usrnum);
     }
}

/* Set the terms for a sale. */
void setsell(void)
{
     int pct;  /* percentage complete */
     int ratio;  /* relative strength */

     vdaptr->i=0;
     vdaptr->price=goodval[vdaptr->item];
     ratio=(((vdaptr->village->stock[vdaptr->item]/100L)/(vdaptr->village->maxstk[vdaptr->item]/100L))/10L);
     pct=vdaptr->village->lastvis;
     pct=pct-ratio;
     pct+=(vdaptr->village->price[vdaptr->item]/100);
     pct+=random(3);
     vdaptr->cost=(long)vdaptr->qty*vdaptr->price+vdaptr->qty*pct/1000;
     upoffer();
}

/* Set the terms for a purchase. */
void setbuy(void)
{
     int pct;  /* percentage complete */
     int ratio;  /* relative strength */

     vdaptr->i=0;
     vdaptr->price=goodval[vdaptr->item];
     ratio=(((vdaptr->village->stock[vdaptr->item]/100L)/(vdaptr->village->maxstk[vdaptr->item]/100L))/100L);
     pct=vdaptr->village->lastvis;
     pct=pct-ratio;
     pct+=(vdaptr->village->price[vdaptr->item]/100);
     pct+=random(3);
     vdaptr->cost=(long)vdaptr->qty*vdaptr->price-vdaptr->qty*pct/1000;
     dnoffer();
}

/* Raise the current offer. */
void upoffer(void)
{
     int step;  /* progress increment */

     step=random(vdaptr->config->econ+15)+1;
     vdaptr->i+=step;
     vdaptr->cost=(long)vdaptr->qty*vdaptr->price+vdaptr->i*vdaptr->qty/10;
}

/* Lower the current offer. */
void dnoffer(void)
{
     int step;  /* progress increment */

     step=random(vdaptr->config->econ+15)+1;
     vdaptr->i+=step;
     vdaptr->cost=(long)vdaptr->qty*vdaptr->price-vdaptr->i*vdaptr->qty/10;
}

/* Build a village in the selected territory. */
void bldvill(void)
{

     keyin=toupper(keyin);
     vdaptr->sel=keyin-65;
     if (keyin < 65 || keyin > 75) {
          usrptr->substt=300;
          prfmsg(HELPYA);
     }
     else {
          if (vdaptr->sel < 12) {
               j=10;
               if ((10L*villcost[vdaptr->sel][4]) < vdaptr->player->gold) {
                    for (i=0 ; i < 4 ; i++) {
                         if (vdaptr->army->load[i] < villcost[vdaptr->sel][i]) {
                              j=i;
                         }
                    }
                    if (j != 10) {
                         prf("You need at least %d carts of %s to start building!\n",villcost[vdaptr->sel][j],goods[j]);
                    }
                    else {
                         j=1;
                         vill=ptrblok(villblk,1);
                         while (!(j >= nvills) && vill->terr > 0) {
                              j++;
                              vill=ptrblok(villblk,j);
                         }
                         if (j < nvills) {
                              vdaptr->village=ptrblok(villblk,j);
                              for (j=0 ; j < 4 ; j++) {
                                   vdaptr->army->load[j]-=villcost[vdaptr->sel][j];
                                   vdaptr->village->price[j]=(villprod[vdaptr->sel][j]*(random(50)+50));
                              }
                              vdaptr->player->gold-=(10L*villcost[vdaptr->sel][5]);
                              usrptr->substt=304;
                              vdaptr->village->terr=vdaptr->player->terr;
                              vdaptr->terr->village=j;
                              vdaptr->village->building=villcost[vdaptr->sel+1][0];
                              for (i=0 ; i < 4 ; i++) {
                                   vdaptr->village->maxstk[i]=100L;
                                   vdaptr->village->stock[i]=0L;
                                   vdaptr->village->price[i]=random(40)+50;
                              }
                              prfmsg(VLBEG);
                              outprf(usrnum);
                              config.villages;    /* sic: no effect    */
                              return;
                         }
                         prf("we've reached the limit for villages in the realm.\n");
                    }
               }
               else {
                    long price;  /* unit price */

                    price=10L*villcost[vdaptr->sel][4];
                    bignum(price);
                    prf("You need at least %s gold coins to pay for this!\n",who);
               }
          }
          usrptr->substt=300;
     }
     prompt();
}

/* Dispatch a system operator menu choice. */
void sysmenu(char opt)
{
     switch (opt) {
     case 'X':
          usrptr->substt=700;
          strcpy(vdaptr->prompt,"Settings");
          prompt();
          return;
     case 'S':
          begconf();
          return;
     case 'I':
          usrptr->substt=3001;
          prf("Edit Alliance #? ");
          outprf(usrnum);
          return;
     case 'C':
          usrptr->substt=3003;
          prf("Edit Castle #? ");
          outprf(usrnum);
          return;
     case 'P':
          usrptr->substt=3009;
          prf("Edit Player #? ");
          outprf(usrnum);
          return;
     case 'A':
          usrptr->substt=3010;
          prf("Edit Army #? ");
          outprf(usrnum);
          return;
     case 'V':
          usrptr->substt=3013;
          prf("Edit Village #? ");
          outprf(usrnum);
          return;
     case 'L':
          usrptr->substt=3016;
          prf("Edit Location #? ");
          outprf(usrnum);
          return;
     case 'K':
          usrptr->substt=3019;
          prf("Edit Critter #? ");
          outprf(usrnum);
          return;
     case 'N':
          askreset();
          return;
     case '?':
          prfmsg(SYSMENU,nterrs,nplays,ncasts,nvills,narmys,nalls,ncrits);
          prompt();
          return;
     default:
          prfmsg(HELPYA);
     }
     prompt();
}

/* Supply a no-op callback for an unused editor slot. */
void begnone(int num)
{

}

/* Supply a no-op callback for an unused editor slot. */
void savnone(int num)
{

}

/* Open the editor for the selected configuration record. */
void begconf(void)
{
     prf("\33[2J");
     prfmsg(SETSCR);
     outprf(usrnum);
     usrptr->substt=3000;
     vdaptr->newsno=0;
     vdaptr->sel=0;
     btuinj(usrnum,240);
     vdaptr->text[0]=0;
}

/* Draw the editor fields for the configuration record. */
void drwconf(void)
{
     getconf();
     if (!confld[vdaptr->sel].type) {
          sprintf(tmp,"%d",iptr[0]);
     }
     if (confld[vdaptr->sel].type == 1) {
          bignum(lptr[0]);
          sprintf(tmp,"%s",who);
     }
     if (confld[vdaptr->sel].type == 2) {
          strcpy(tmp,strptr);
     }
     if (confld[vdaptr->sel].type == 5) {
          strcpy(tmp," ");
     }
     gotorc(confld[vdaptr->sel].row,confld[vdaptr->sel].col);
     prf("\33[30;47m%s",tmp);
     outprf(usrnum);
     vdaptr->sel++;
     if (confld[vdaptr->sel].type == 99) {
          usrptr->substt=3000;
          vdaptr->sel=0;
          getconf();
          drwfld(1,confld[vdaptr->sel].col,confld[vdaptr->sel].row,confld[vdaptr->sel].type);
     }
     else {
          btuinj(usrnum,240);
     }
}

/* Apply field input to the configuration record. */
void inpconf(void)
{
     fldcol=confld[vdaptr->sel].col;
     fldrow=confld[vdaptr->sel].row;
     fldtyp=confld[vdaptr->sel].type;
     prf("\33[23;1H\33[1;37;40m\33[K");
     getconf();
     if (inrange(confld[vdaptr->sel].min,confld[vdaptr->sel].max)) {
          drwfld(0,fldcol,fldrow,fldtyp);
          vdaptr->sel++;
          if (confld[vdaptr->sel].type == 99) {
               vdaptr->sel=0;
          }
          getconf();
     }
     else {
          prf("\33[23;1H\33[1;31;40mILLEGAL VALUE");
     }
     drwfld(1,fldcol,fldrow,fldtyp);
}

/* Open the editor for the selected alliance record. */
void begally(void)
{
     ally=ptrblok(allyblk,vdaptr->i);
     memcpy(&edally,ally,allysiz);
     prf("\33[2J");
     prfmsg(ALISCR,vdaptr->i);
     outprf(usrnum);
     usrptr->substt=3002;
     vdaptr->newsno=0;
     vdaptr->sel=0;
     btuinj(usrnum,240);
     vdaptr->text[0]=0;
}

/* Draw the editor fields for the alliance record. */
void drwally(void)
{
     getally();
     strcpy(tmp," ");
     if (!fldtyp) {
          sprintf(tmp,"%d",iptr[0]);
     }
     if (fldtyp == 1) {
          bignum(lptr[0]);
          sprintf(tmp,"%s",who);
     }
     if (fldtyp == 2) {
          strcpy(tmp,strptr);
          if (tmp[0] == 0) {
               strcpy(tmp," ");
          }
     }
     if (fldtyp == 5) {
          strcpy(tmp," ");
     }
     gotorc(fldrow,fldcol);
     prf("\33[30;47m%s",tmp);
     outprf(usrnum);
     vdaptr->sel++;
     if (allyfld[vdaptr->sel].type == 99) {
          usrptr->substt=3002;
          vdaptr->sel=0;
          getally();
          drwfld(1,fldcol,fldrow,fldtyp);
     }
     else {
          btuinj(usrnum,240);
     }
}

/* Apply field input to the alliance record. */
void inpally(void)
{
     fldcol=allyfld[vdaptr->sel].col;
     fldrow=allyfld[vdaptr->sel].row;
     fldtyp=allyfld[vdaptr->sel].type;
     fldmin=allyfld[vdaptr->sel].min;
     fldmax=allyfld[vdaptr->sel].max;
     prf("\33[23;1H\33[1;37;40m\33[K");
     getally();
     if (inrange((long)fldmin,(long)fldmax)) {
          drwfld(0,fldcol,fldrow,fldtyp);
          vdaptr->sel++;
          if (allyfld[vdaptr->sel].type == 99) {
               vdaptr->sel=0;
          }
          getally();
     }
     else {
          prf("\33[23;1H\33[1;31;40mILLEGAL VALUE");
     }
     drwfld(1,fldcol,fldrow,fldtyp);
}

/* Save the edited alliance record. */
void savally(void)
{
     ally=ptrblok(allyblk,vdaptr->i);
     memcpy(ally,&edally,allysiz);
     updally(vdaptr->i);
}

/* Open the editor for the selected castle record. */
void begcast(void)
{
     cast=ptrblok(castblk,vdaptr->i);
     memcpy(&edcast,cast,castsiz);
     prf("\33[2J");
     prfmsg(CASSCR,vdaptr->i);
     outprf(usrnum);
     usrptr->substt=3004;
     vdaptr->newsno=0;
     vdaptr->sel=0;
     btuinj(usrnum,240);
     vdaptr->text[0]=0;
}

/* Draw the editor fields for the castle record. */
void drwcast(void)
{
     getcast();
     if (!fldtyp) {
          sprintf(tmp,"%d",iptr[0]);
     }
     if (fldtyp == 1) {
          bignum(lptr[0]);
          sprintf(tmp,"%s",who);
     }
     if (fldtyp == 2) {
          strcpy(tmp,strptr);
          if (tmp[0] == 0) {
               strcpy(tmp," ");
          }
     }
     if (fldtyp == 5) {
          strcpy(tmp," ");
     }
     gotorc(fldrow,fldcol);
     prf("\33[30;47m%s",tmp);
     outprf(usrnum);
     vdaptr->sel++;
     if (castfld[vdaptr->sel].type == 99) {
          usrptr->substt=3004;
          vdaptr->sel=0;
          getcast();
          drwfld(1,fldcol,fldrow,fldtyp);
     }
     else {
          btuinj(usrnum,240);
     }
}

/* Apply field input to the castle record. */
void inpcast(void)
{
     fldcol=castfld[vdaptr->sel].col;
     fldrow=castfld[vdaptr->sel].row;
     fldtyp=castfld[vdaptr->sel].type;
     fldmin=castfld[vdaptr->sel].min;
     fldmax=castfld[vdaptr->sel].max;
     prf("\33[23;1H\33[1;37;40m\33[K");
     getcast();
     if (inrange((long)fldmin,(long)fldmax)) {
          drwfld(0,fldcol,fldrow,fldtyp);
          vdaptr->sel++;
          if (castfld[vdaptr->sel].type == 99) {
               vdaptr->sel=0;
          }
          getcast();
     }
     else {
          prf("\33[23;1H\33[1;31;40mILLEGAL VALUE");
     }
     drwfld(1,fldcol,fldrow,fldtyp);
}

/* Save the edited castle record. */
void savcast(void)
{
     cast=ptrblok(castblk,vdaptr->i);
     memcpy(cast,&edcast,castsiz);
     updcast(vdaptr->i);
}

/* Open the editor for the selected player record. */
void begplay(void)
{
     play=ptrblok(playblk,vdaptr->i);
     memcpy(&edplay,play,playsiz);
     prf("\33[2J");
     prfmsg(PLASCR,vdaptr->i);
     outprf(usrnum);
     usrptr->substt=3007;
     vdaptr->newsno=0;
     vdaptr->sel=0;
     btuinj(usrnum,240);
     vdaptr->text[0]=0;
}

/* Draw the editor fields for the player record. */
void drwplay(void)
{
     getplay();
     if (!fldtyp) {
          sprintf(tmp,"%d",iptr[0]);
     }
     if (fldtyp == 1) {
          bignum(lptr[0]);
          sprintf(tmp,"%s",who);
     }
     if (fldtyp == 2) {
          strcpy(tmp,strptr);
          if (tmp[0] == 0) {
               strcpy(tmp," ");
          }
     }
     if (fldtyp == 5) {
          strcpy(tmp," ");
     }
     gotorc(fldrow,fldcol);
     prf("\33[30;47m%s",tmp);
     outprf(usrnum);
     vdaptr->sel++;
     if (playfld[vdaptr->sel].type == 99) {
          vdaptr->sel=0;
          getplay();
          drwfld(1,fldcol,fldrow,fldtyp);
     }
     else {
          btuinj(usrnum,240);
     }
}

/* Apply field input to the player record. */
void inpplay(void)
{
     prf("\33[23;1H\33[1;37;40m\33[K");
     getplay();
     if (inrange((long)fldmin,(long)fldmax)) {
          drwfld(0,fldcol,fldrow,fldtyp);
          vdaptr->sel++;
          if (playfld[vdaptr->sel].type == 99) {
               vdaptr->sel=0;
          }
          getplay();
     }
     else {
          prf("\33[23;1H\33[1;31;40mILLEGAL VALUE");
     }
     drwfld(1,fldcol,fldrow,fldtyp);
}

/* Save the edited player record. */
void savplay(void)
{
     play=ptrblok(playblk,vdaptr->i);
     memcpy(play,&edplay,playsiz);
     updplay(vdaptr->i);
}

/* Open the editor for the selected army record. */
void begarmy(void)
{
     army=ptrblok(armyblk,vdaptr->i);
     memcpy(&edarmy,army,armysiz);
     prf("\33[2J");
     prfmsg(ARMSCR,vdaptr->i);
     outprf(usrnum);
     usrptr->substt=3011;
     vdaptr->newsno=0;
     vdaptr->sel=0;
     btuinj(usrnum,240);
     vdaptr->text[0]=0;
}

/* Draw the editor fields for the army record. */
void drwarmy(void)
{
     getarmy();
     if (!fldtyp) {
          sprintf(tmp,"%d",iptr[0]);
     }
     if (fldtyp == 1) {
          bignum(lptr[0]);
          sprintf(tmp,"%s",who);
     }
     if (fldtyp == 2) {
          strcpy(tmp,strptr);
          if (tmp[0] == 0) {
               strcpy(tmp," ");
          }
     }
     if (fldtyp == 5) {
          strcpy(tmp," ");
     }
     gotorc(fldrow,fldcol);
     prf("\33[30;47m%s",tmp);
     outprf(usrnum);
     vdaptr->sel++;
     if (armyfld[vdaptr->sel].type == 99) {
          vdaptr->sel=0;
          getarmy();
          drwfld(1,fldcol,fldrow,fldtyp);
     }
     else {
          btuinj(usrnum,240);
     }
}

/* Apply field input to the army record. */
void inparmy(void)
{
     prf("\33[23;1H\33[1;37;40m\33[K");
     getarmy();
     if (inrange((long)fldmin,(long)fldmax)) {
          drwfld(0,fldcol,fldrow,fldtyp);
          vdaptr->sel++;
          if (armyfld[vdaptr->sel].type == 99) {
               vdaptr->sel=0;
          }
          getarmy();
     }
     else {
          prf("\33[23;1H\33[1;31;40mILLEGAL VALUE");
     }
     drwfld(1,fldcol,fldrow,fldtyp);
}

/* Save the edited army record. */
void savarmy(void)
{
     army=ptrblok(armyblk,vdaptr->i);
     memcpy(army,&edarmy,armysiz);
     updarmy(vdaptr->i);
}

/* Open the editor for the selected village record. */
void begvill(void)
{
     vill=ptrblok(villblk,vdaptr->i);
     memcpy(&edvill,vill,villsiz);
     prf("\33[2J");
     prfmsg(VILSCR,vdaptr->i);
     outprf(usrnum);
     usrptr->substt=3014;
     vdaptr->newsno=0;
     vdaptr->sel=0;
     btuinj(usrnum,240);
     vdaptr->text[0]=0;
}

/* Draw the editor fields for the village record. */
void drwvill(void)
{
     getvill();
     if (!fldtyp) {
          sprintf(tmp,"%d",iptr[0]);
     }
     if (fldtyp == 1) {
          bignum(lptr[0]);
          sprintf(tmp,"%s",who);
     }
     if (fldtyp == 2) {
          strcpy(tmp,strptr);
          if (tmp[0] == 0) {
               strcpy(tmp," ");
          }
     }
     if (fldtyp == 5) {
          strcpy(tmp," ");
     }
     gotorc(fldrow,fldcol);
     prf("\33[30;47m%s",tmp);
     outprf(usrnum);
     vdaptr->sel++;
     if (villfld[vdaptr->sel].type == 99) {
          vdaptr->sel=0;
          getvill();
          drwfld(1,fldcol,fldrow,fldtyp);
     }
     else {
          btuinj(usrnum,240);
     }
}

/* Apply field input to the village record. */
void inpvill(void)
{
     prf("\33[23;1H\33[1;37;40m\33[K");
     getvill();
     if (inrange((long)fldmin,(long)fldmax)) {
          drwfld(0,fldcol,fldrow,fldtyp);
          vdaptr->sel++;
          if (villfld[vdaptr->sel].type == 99) {
               vdaptr->sel=0;
          }
          getvill();
     }
     else {
          prf("\33[23;1H\33[1;31;40mILLEGAL VALUE");
     }
     drwfld(1,fldcol,fldrow,fldtyp);
}

/* Save the edited village record. */
void savvill(void)
{
     vill=ptrblok(villblk,vdaptr->i);
     memcpy(vill,&edvill,villsiz);
     updvill(vdaptr->i);
}

/* Open the editor for the selected territory record. */
void begterr(void)
{
     terr=ptrblok(terrblk,vdaptr->i);
     memcpy(&edterr,terr,terrsiz);
     prf("\33[2J");
     prfmsg(TERSCR,vdaptr->i);
     outprf(usrnum);
     usrptr->substt=3017;
     vdaptr->newsno=0;
     vdaptr->sel=0;
     btuinj(usrnum,240);
     vdaptr->text[0]=0;
}

/* Draw the editor fields for the territory record. */
void drwterr(void)
{
     getterr();
     if (!fldtyp) {
          sprintf(tmp,"%d",iptr[0]);
     }
     if (fldtyp == 1) {
          bignum(lptr[0]);
          sprintf(tmp,"%s",who);
     }
     if (fldtyp == 2) {
          strcpy(tmp,strptr);
          if (tmp[0] == 0) {
               strcpy(tmp," ");
          }
     }
     if (fldtyp == 5) {
          strcpy(tmp," ");
     }
     gotorc(fldrow,fldcol);
     prf("\33[30;47m%s",tmp);
     outprf(usrnum);
     vdaptr->sel++;
     if (terrfld[vdaptr->sel].type == 99) {
          vdaptr->sel=0;
          getterr();
          drwfld(1,fldcol,fldrow,fldtyp);
     }
     else {
          btuinj(usrnum,240);
     }
}

/* Apply field input to the territory record. */
void inpterr(void)
{
     prf("\33[23;1H\33[1;37;40m\33[K");
     getterr();
     if (inrange((long)fldmin,(long)fldmax)) {
          drwfld(0,fldcol,fldrow,fldtyp);
          vdaptr->sel++;
          if (terrfld[vdaptr->sel].type == 99) {
               vdaptr->sel=0;
          }
          getterr();
     }
     else {
          prf("\33[23;1H\33[1;31;40mILLEGAL VALUE");
     }
     drwfld(1,fldcol,fldrow,fldtyp);
}

/* Save the edited territory record. */
void savterr(void)
{
     terr=ptrblok(terrblk,vdaptr->i);
     memcpy(terr,&edterr,terrsiz);
     updterr(vdaptr->i);
}

/* Open the editor for the selected creature record. */
void begcrit(void)
{
     crit=ptrblok(critblk,vdaptr->i);
     memcpy(&edcrit,crit,critsiz);
     prf("\33[2J");
     prfmsg(CRISCR,vdaptr->i);
     outprf(usrnum);
     usrptr->substt=3020;
     vdaptr->newsno=0;
     vdaptr->sel=0;
     btuinj(usrnum,240);
     vdaptr->text[0]=0;
}

/* Draw the editor fields for the creature record. */
void drwcrit(void)
{
     getcrit();
     if (!fldtyp) {
          sprintf(tmp,"%d",iptr[0]);
     }
     if (fldtyp == 1) {
          bignum(lptr[0]);
          sprintf(tmp,"%s",who);
     }
     if (fldtyp == 2) {
          strcpy(tmp,strptr);
          if (tmp[0] == 0) {
               strcpy(tmp," ");
          }
     }
     if (fldtyp == 5) {
          strcpy(tmp," ");
     }
     gotorc(fldrow,fldcol);
     prf("\33[30;47m%s",tmp);
     outprf(usrnum);
     vdaptr->sel++;
     if (critfld[vdaptr->sel].type == 99) {
          vdaptr->sel=0;
          getcrit();
          drwfld(1,fldcol,fldrow,fldtyp);
     }
     else {
          btuinj(usrnum,240);
     }
}

/* Apply field input to the creature record. */
void inpcrit(void)
{
     prf("\33[23;1H\33[1;37;40m\33[K");
     getcrit();
     if (inrange((long)fldmin,(long)fldmax)) {
          drwfld(0,fldcol,fldrow,fldtyp);
          vdaptr->sel++;
          if (critfld[vdaptr->sel].type == 99) {
               vdaptr->sel=0;
          }
          getcrit();
     }
     else {
          prf("\33[23;1H\33[1;31;40mILLEGAL VALUE");
     }
     drwfld(1,fldcol,fldrow,fldtyp);
}

/* Save the edited creature record. */
void savcrit(void)
{
     crit=ptrblok(critblk,vdaptr->i);
     memcpy(crit,&edcrit,critsiz);
     updterr(vdaptr->i);
}

/* Check the value against the field limits. */
int inrange(long lo,long hi)
{
     int num;  /* entry number */
     char byt;  /* selected byte */
     long big;  /* larger value */

     vdaptr->page=0;
     if (vdaptr->numbuf[0] != 0) {
          if (fldtyp == 0) {
               num=atol(vdaptr->numbuf);
               if ((int)lo-1 < num && (int)hi+1 > num) {
                    *iptr=num;
               }
               else {
                    return(0);
               }
          }
          if (fldtyp == 1) {
               big=atol(vdaptr->numbuf);
               if (big > lo && big < hi) {
                    *lptr=big;
               }
               else {
                    *lptr=big;
                    return(1);
               }
          }
          if (fldtyp == 2) {
               memset(tmp,0,310);
               strcpy(tmp,vdaptr->numbuf);
               memcpy(strptr,tmp,hi);
          }
          if (fldtyp == 3) {
               num=atol(vdaptr->numbuf);
               if (num > lo && num < hi) {
                    byt=num;
                    *iptr=byt;
               }
               else {
                    return(0);
               }
          }
          vdaptr->page=0;
          if (fldtyp == 5) {
               if (toupper(vdaptr->numbuf[0]) == 'X') {
                    vdaptr->page=-1;
               }
               if (toupper(vdaptr->numbuf[0]) == 'S') {
                    vdaptr->page=1;
               }
          }
     }
     return(1);
}

/* Redraw one editor field. */
void drwfld(int plain,int col,int row,int type)
{
     int num;  /* entry number */

     strcpy(tmp," ");
     gotorc(row,col);
     if (type == 0) {
          sprintf(tmp,"%d",*iptr);
     }
     if (type == 1) {
          bignum(*lptr);
          sprintf(tmp,"%s",who);
     }
     if (type == 2) {
          strcpy(tmp,strptr);
          if (tmp[0] == 0) {
               strcpy(tmp," ");
          }
     }
     if (type == 3) {
          num=*chrptr;
          sprintf(tmp,"%d",num);
     }
     if (plain) {
          prf("\33[37;40m%s\33[37;40m",tmp);
     }
     else {
          prf("\33[30;47m%s",tmp);
     }
     gotorc(row,col);
     outprf(usrnum);
}

/* Position the cursor at a row and column. */
void gotorc(int row,int col)
{
     prf("\33[%d;%dH",row,col);
}

/* Write back the modified territory record. */
void updterr(int recno)
{
     int num;  /* entry number */
     struct terr *tptr;  /* territory record */
     struct terr dbrec;  /* database record */

     num=recno;
     setbtv(terrbb);
     dbrec.id=recno;
     tptr=ptrblok(terrblk,num);
     if (acqbtv(&dbrec,&dbrec,0)) {
          updbtv(tptr);
     }
     rstbtv();
}

/* Write back the modified player record. */
void updplay(int recno)
{
     int recnum;  /* record number */
     int wason;  /* previous connection state */
     int online;  /* connected flag */
     struct player *pptr;  /* working player record */
     struct player dbrec;  /* working player record */

     recnum=recno;
     setbtv(playbb);
     pptr=ptrblok(playblk,recnum);
     wason=online=pptr->online;
     pptr->online=-1;
     dbrec.id=recnum;
     if (acqbtv(&dbrec,&dbrec,0)) {
          updbtv(pptr);
     }
     rstbtv();
     pptr->online=online;
}

/* Write back the modified village record. */
void updvill(int recno)
{
     struct village *vptr;  /* working village record */
     int day;  /* game day */
     register int hour;  /* hour of day */
     struct village dbrec;  /* working village record */

     day=config.day;
     hour=now();
     setbtv(villbb);
     vptr=ptrblok(villblk,recno);
     dbrec.id=recno;
     if (acqbtv(&dbrec,&dbrec,0)) {
          vptr->saveday=day;
          vptr->savehour=hour;
          updbtv(vptr);
     }
     rstbtv();
}

/* Write back the modified alliance record. */
void updally(int recno)
{
     int recnum;  /* record number */
     struct alliance *aptr;  /* working alliance record */
     struct alliance dbrec;  /* working alliance record */

     recnum=recno;
     setbtv(allybb);
     aptr=ptrblok(allyblk,recnum);
     aptr->id=recnum;
     dbrec.id=recnum;
     if (acqbtv(&dbrec,&dbrec,0)) {
          updbtv(aptr);
     }
     rstbtv();
}

/* Write back the modified castle record. */
void updcast(int recno)
{
     struct castle *cptr;  /* working castle record */
     int day;  /* game day */
     register int hour;  /* hour of day */
     struct castle dbrec;  /* working castle record */

     day=config.day;
     hour=now();
     setbtv(castbb);
     cptr=ptrblok(castblk,recno);
     dbrec.id=recno;
     if (acqbtv(&dbrec,&dbrec,0)) {
          cptr->saveday=day;
          cptr->savehour=hour;
          updbtv(cptr);
     }
     rstbtv();
}

/* Write back the modified army record. */
void updarmy(int recno)
{
     int recnum;  /* record number */
     struct army *aptr;  /* working army record */
     struct army dbrec;  /* working army record */

     recnum=recno;
     setbtv(armybb);
     aptr=ptrblok(armyblk,recnum);
     dbrec.id=recnum;
     if (acqbtv(&dbrec,&dbrec,0)) {
          updbtv(aptr);
     }
     rstbtv();
}

/* Write back the modified creature record. */
void updcrit(int recno)
{
     int recnum;  /* record number */
     struct critter *cptr;  /* character pointer */
     struct critter dbrec;  /* database record */

     recnum=recno;
     setbtv(critbb);
     cptr=ptrblok(critblk,recnum);
     dbrec.id=recnum;
     if (acqbtv(&dbrec,&dbrec,0)) {
          updbtv(cptr);
     }
     rstbtv();
}

/* Supply a no-op callback for an unused editor slot. */
void updnone(int num)
{

}

/* Send a notice to the owner. */
void telowner(int who,char *text)
{
     int kind;  /* entry type */
     int whom;  /* recipient index */

     whom=who;
     outprf(usrnum);
     if (whom >= 1000) {
          for (i=1 ; i < nplays ; i++) {
               kind=0;
               play=ptrblok(playblk,i);
               if (play->alliance != vdaptr->player->alliance && play->alliance > 0) {
                    newterr=whom-1000;
                    if (play->alliance == newterr) {
                         if (play->online > -1) {
                              kind=2;
                         }
                         else {
                              kind=1;
                         }
                    }
                    if (kind == 1) {
                         sendmsg(play->name,"The Realm",text);
                    }
                    if (kind == 2) {
                         othptr=&user[play->online];
                         if (othptr->state == nthstt) {
                              prf(text);
                              othprompt(play->online);
                         }
                    }
               }
          }
     }
     else {
          play=ptrblok(playblk,whom);
          if (play->online != usrnum) {
               if (play->online > -1) {
                    othptr=&user[play->online];
                    if (othptr->state == nthstt) {
                         prf(text);
                         othprompt(play->online);
                                        return;
                                   }
                              }
                              sendmsg(play->name,"The Realm",text);
                         }
     }
}

/* Notify players in the territory. */
void telterr(int terno,char *text)
{
     outprf(usrnum);
     for (i=1 ; i < nplays ; i++) {
          play=ptrblok(playblk,i);
          if (play->online > -1 && play->online != usrnum && play->terr == terno) {
               othptr=&user[play->online];
               if (othptr->state == nthstt && othptr->substt > 299 && othptr->substt < 400) {
                    prf(text);
                    othprompt(play->online);
               }
          }
     }
}

/* Report the allowed range for an entry. */
int badrange(int num,int lo,int hi)
{
     if (num < lo || num > hi) {
          sprintf(tmp,"\33[0;32mShould be from %d to %d!\n",lo,hi);
          return(1);
     }
     return(0);
}

/* Credit experience to the character. */
void addexper(long amt)
{
     int place;  /* position in the list */
     int nxt;  /* next entry */
     int held;  /* amount held */
     int moved;  /* movement flag */

     if (amt) {
          vdaptr->player->exper+=amt;
          if (vdaptr->player->exper < 0L) {
               vdaptr->player->exper=0L;
          }
          place=getrank(vdaptr->player->exper);
          bignum(amt);
          if (amt > 0L) {
               prf("\n\33[1;33mYou've earned %s experience points.\n",who);
          }
          else {
               prf("\n\33[1;33mYou've lost %s experience points.\n",who);
          }
          if (vdaptr->player->rank != place) {
               prf("\n\33[1;5;33mYour rank has changed to %s my liege!\n\33[0;33m\n",ranks[place]);
               outprf(usrnum);
               vdaptr->player->rank+=place;
          }
          for (place=0 ; (nplays-1) > place ; place++) {
               if (plysort[place] == vdaptr->player->id) {
                    for (nxt=place ; (nplays-1) > nxt ; nxt++) {
                         plysort[nxt]=plysort[nxt+1];
                    }
               }
          }
          place=0;
          i=0;
          while ((nplays-1) > place) {
               if (!i) {
                    play=ptrblok(playblk,plysort[place]);
                    if (vdaptr->player->id == play->id) {
                         return;
                    }
                    if (vdaptr->player->exper > play->exper) {
                         moved=plysort[place];
                         plysort[place]=vdaptr->player->id;
                         i=1;
                    }
               }
               place++;
               if (i == 1) {
                    nxt=plysort[place];
                    plysort[place]=moved;
                    held=moved;
                    moved=nxt;
               }
          }
     }
}

/* Adjust the character alignment. */
void addalign(long amt)
{
     if (amt) {
          bignum(amt);
          strcpy(tmp,who);
          vdaptr->player->align+=amt;
          bignum(vdaptr->player->align);
          prfmsg(ALIGN1,tmp,who);
          vdaptr->player->alignlv=getalin(vdaptr->player->align);
     }
}

/* Process entry into a castle. */
void entcast(void)
{
     eatinp();
     if (!isowner(vdaptr->castle->owner)) {
          if (vdaptr->castle->level > 2 && vdaptr->castle->moat > 0) {
               price=(vdaptr->castle->archers*(100-(vdaptr->castle->moat/100)));
               i=0;
               if (vdaptr->castle->stores[1] < price) {
                    price=vdaptr->castle->stores[1];
               }
               if (vdaptr->castle->stores[3] < price) {
                    price=vdaptr->castle->stores[3];
               }
               if (price > 0L) {
                    vdaptr->army->troops-=price;
                    vdaptr->castle->stores[3]-=price;
                    vdaptr->castle->stores[1]-=price;
                    vdaptr->terr->bodies+=price;
                    updarmy(vdaptr->army->id);
                    updterr(vdaptr->terr->id);
                    prf("Your army is hit with a volley of arrows! %s soldiers fall to the ground.",price);
               }
          }
          if (vdaptr->castle->plating > 0L) {
               usrptr->substt=313;
               bignum(vdaptr->castle->plating);
               prf("Sire, this castle is covered in %s armoured plates!\n",who);
               prf("Shall we attack or retreat (A/R) ? ");
               outprf(usrnum);
          }
          else {
               chgcast();
          }
     }
     else {
          sprintf(tmp,"%s enters castle %s.\n",vdaptr->player->name,vdaptr->castle->name);
          telterr(vdaptr->player->terr,tmp);
          vdaptr->player->castle=vdaptr->castle->id;
          strcpy(vdaptr->prompt,"Castle");
          usrptr->substt=600;
          prf("You enter castle %s.\n",vdaptr->castle->name);
          prompt();
     }
}

/* Apply changes to the selected castle. */
void chgcast(void)
{
     sprintf(tmp,"%s charges castle %s.\n",vdaptr->player->name,vdaptr->castle->name);
     telterr(vdaptr->player->terr,tmp);
     vdaptr->player->castle=vdaptr->castle->id;
     if (vdaptr->castle->level > 1 && !vdaptr->castle->plating) {
          if (vdaptr->castle->arms > 0) {
               price=(vdaptr->castle->troops*(vdaptr->castle->arms/100));
               if (price > 0L) {
                    fight(vdaptr->army->troops,price);
                    if (vdaptr->castle->troops > 1000L) {
                         vdaptr->amount=(vdaptr->castle->troops-defleft);
                         addexper((vdaptr->amount/1000L));
                    }
                    i=vdaptr->castle->owner;
                    if (i > 1000) {
                         i-=1000;
                         ally=ptrblok(allyblk,i);
                         vdaptr->cost=-(ally->align/4L);
                    }
                    else {
                         play=ptrblok(playblk,vdaptr->terr->owner);
                         vdaptr->cost=-(play->align/4L);
                    }
                    addalign(vdaptr->cost);
                    vdaptr->army->troops=atkleft;
                    vdaptr->castle->troops-=price;
                    vdaptr->castle->troops+=defleft;
                    updcast(vdaptr->castle->id);
                    updarmy(vdaptr->army->id);
                    bignum(vdaptr->army->troops);
                    prf("A force charges your army as it nears the gates.\n");
                    prf("%s soldiers remain in Army %s .",who,vdaptr->army->name);
                    ckdead(vdaptr->player,0L);
                    sprintf(tmp,"%s returns from castle %s.\n",vdaptr->player->name,vdaptr->castle->name);
                    telterr(vdaptr->player->terr,tmp);
                    vdaptr->player->castle=-1;
               }
          }
               if (vdaptr->castle->troops < 1L) {
                    strcpy(vdaptr->prompt,"Castle");
                    usrptr->substt=600;
                    prf("You storm castle %s successfully.\n",vdaptr->castle->name);
               }
               else {
                    bignum(vdaptr->castle->troops);
                    prf("Your Army is confronted by %s soldiers at the gates.\n",who);
                    prf("Shall we Attack or Retreat (A/R) ? ");
                    usrptr->substt=315;
                    outprf(usrnum);
               }
               return;
          }
     strcpy(vdaptr->prompt,"Castle");
     usrptr->substt=600;
     prf("You storm castle %s successfully.\n",vdaptr->castle->name);
}

/* Gather resources for the player. */
int gather(void)
{
     if (isowner(vdaptr->terr->owner) || vdaptr->terr->owner < 1) {
          vdaptr->army->troops+=vdaptr->terr->troops;
          vdaptr->terr->troops=0L;
          updterr(vdaptr->terr->id);
          return(1);
     }
     else {
          prf("You do not control this force.\n");
          return(0);
     }
}

/* Check for defeat and process the consequences. */
int ckdead(struct player *loser,struct player *winner)
{
     int num;  /* entry number */

     num=play->id;
     army=ptrblok(armyblk,loser->army);
     vdaptr->cost=-(loser->align/4L);
     if (winner=0L) {
          vdaptr->player=ptrblok(playblk,winner->id);
          addexper(100L);
          addalign(vdaptr->cost);
          vdaptr->player=ptrblok(playblk,num);
     }
     if (army->troops < 1L) {
          loser->deaths++;
          if (winner) {
               int armyid;  /* army identifier */

               armyid=army->id;
               winner->kills++;
               army->owner=winner->id;
               vdaptr->amount=-(loser->exper/8L);
               vdaptr->player=ptrblok(playblk,winner->id);
               addexper(100L);
               addexper(vdaptr->amount);
               vdaptr->player=ptrblok(playblk,loser->id);
               addexper(-vdaptr->amount);
               addalign(-vdaptr->amount);
               vdaptr->player=ptrblok(playblk,num);
               j=0;
               while (!(j >= narmys) && army->name[0] != 0) {
                    army=ptrblok(armyblk,j);
                    j++;
               }
               if (j == narmys) {
                    army=ptrblok(armyblk,armyid);
               }
               army->owner=loser->id;
               loser->army=army->id;
          }
          for (j=0 ; j < 6 ; j++) {
               army->load[j]=0;
          }
          if (loser->align > -1L) {
               loser->terr=1;
               army->terr=1;
          }
          else {
               loser->terr=nterrs;
               army->terr=nterrs;
          }
          if (loser->deaths > config.maxdeath) {
               num=116;
               strcpy(army->name,"░Loyal Guards░");
               army->carts=5;
               army->armor=25;
               army->scouts=1;
               army->spies=0;
               army->troops=50L;
               army->kills=0;
               for (j=0 ; j < 6 ; j++) {
                    army->load[j]=0;
               }
          }
          else {
               num=114;
               strcpy(army->name,"░Personal Guard░");
               army->carts=10;
               army->armor=25;
               army->scouts=1;
               army->spies=0;
               army->troops=30L;
               army->kills=0;
               for (j=0 ; j < 6 ; j++) {
                    army->load[j]=0;
               }
               for (i=5 ; i > 0 ; i--) {
                    for (j=5 ; j > 0 ; j--) {
                         terr=ptrblok(terrblk,play->terr);
                         k=random(8);
                         if (terr->exits[k] > 0) {
                              terr=ptrblok(terrblk,terr->exits[k]);
                              if (terr->troops < 1L) {
                                   play->terr=terr->id;
                                   army->terr=terr->id;
                                   j=0;
                              }
                         }
                    }
               }
          }
          if (vdaptr->player->id == loser->id) {
               prfmsg(num);
               pause();
               outprf(usrnum);
               usrptr->substt=STATS5;
          }
          else {
               othptr=&user[play->online];
               if (othptr->state == nthstt) {
                    prfmsg(num);
                    outprf(play->online);
                    othptr->substt=STATS5;
               }
          }
          return(1);
     }
     else {
          return(0);
     }
}

/* Create the campaign data files. */
void makdata(void)
{
     FILE *datfp;  /* open data stream */
     FILE *virfp;  /* file stream */
     FILE *outfp;  /* output stream */
     char *scrsav;  /* saved screen image */
     char *scrbak;  /* backup screen image */

     if (regbad) {
          if (nterrs > 500) {
               nterrs=500;
          }
          if (nplays > 100) {
               nplays=100;
          }
          if (nterrs > 200) {
               nvills=200;
          }
          nalls=20;
          ncasts=100;
          narmys=100;
          if (ncrits > 60) {
               ncrits=60;
          }
     }
     scrbak=alcmem(4000);
     scrsav=alcmem(4000);
     movmem(frzseg(),scrsav,4000);
     scrbuf=alcmem(4000);
     scblank(scrbuf,30);
     scblank(scrbak,31);
     sstatr(27);
     setwin(NULL,0,0,70,22,0);
     locate(0,0);
     datfp=fopen("NTHORSET.BIN","rb");
     for (i=0 ; i < 2000 ; i++) {
          keyin=fgetc(datfp);
          *(scrbuf+(i/80)*160+(i%80)*2)=keyin;
          keyin=fgetc(datfp);
          *(scrbuf+(i/80)*160+(i%80)*2+1)=keyin;
     }
     fclose(datfp);
     datfp=fopen("NTHORTER.DAT","rb");
     if (!datfp) {
          virfp=fopen("NTHORTER.VIR","rb");
          outfp=fopen("NTHORTER.DAT","wb");
          while (!feof(virfp)) {
               keyin=fgetc(virfp);
               fputc(keyin,outfp);
          }
          fclose(virfp);
          fclose(outfp);
          confbb=opnbtv("NTHORTER.DAT",terrsiz);
          setbtv(confbb);
          makexits();
          for (i=0 ; i < (nterrs+2) ; i++) {
               progbar(i,nterrs,0,"▄");
               terr=ptrblok(terrblk,i);
               terr->id=i;
               insbtv(terr);
          }
          clsbtv(confbb);
     }
     progbar(400,10,0,"▒");
     fclose(datfp);
     datfp=fopen("NTHORPLA.DAT","rb");
     if (!datfp) {
          virfp=fopen("NTHORPLA.VIR","rb");
          outfp=fopen("NTHORPLA.DAT","wb");
          while (!feof(virfp)) {
               keyin=fgetc(virfp);
               fputc(keyin,outfp);
          }
          fclose(virfp);
          fclose(outfp);
          confbb=opnbtv("NTHORPLA.DAT",playsiz);
          setbtv(confbb);
          for (i=0 ; i < (nplays+2) ; i++) {
               progbar(i,nplays,1,"▄");
               play=ptrblok(playblk,i);
               play->id=i;
               insbtv(play);
          }
          clsbtv(confbb);
     }
     progbar(400,10,1,"▒");
     fclose(datfp);
     datfp=fopen("NTHORVIL.DAT","rb");
     if (!datfp) {
          virfp=fopen("NTHORVIL.VIR","rb");
          outfp=fopen("NTHORVIL.DAT","wb");
          while (!feof(virfp)) {
               keyin=fgetc(virfp);
               fputc(keyin,outfp);
          }
          fclose(virfp);
          fclose(outfp);
          confbb=opnbtv("NTHORVIL.DAT",villsiz);
          setbtv(confbb);
          for (i=0 ; i < (nvills+2) ; i++) {
               progbar(i,nvills,2,"▄");
               vill=ptrblok(villblk,i);
               vill->id=i;
               insbtv(vill);
          }
          clsbtv(confbb);
          printf("\n");
     }
     progbar(400,10,2,"▒");
     fclose(datfp);
     datfp=fopen("NTHORALL.DAT","rb");
     if (!datfp) {
          virfp=fopen("NTHORALL.VIR","rb");
          outfp=fopen("NTHORALL.DAT","wb");
          while (!feof(virfp)) {
               keyin=fgetc(virfp);
               fputc(keyin,outfp);
          }
          fclose(virfp);
          fclose(outfp);
          confbb=opnbtv("NTHORALL.DAT",allysiz);
          setbtv(confbb);
          for (i=0 ; i < (nalls+2) ; i++) {
               progbar(i,nalls,3,"▄");
               ally=ptrblok(allyblk,i);
               ally->id=i;
               insbtv(ally);
          }
          clsbtv(confbb);
     }
     progbar(400,10,3,"▒");
     fclose(datfp);
     datfp=fopen("NTHORCAS.DAT","rb");
     if (!datfp) {
          virfp=fopen("NTHORCAS.VIR","rb");
          outfp=fopen("NTHORCAS.DAT","wb");
          while (!feof(virfp)) {
               keyin=fgetc(virfp);
               fputc(keyin,outfp);
          }
          fclose(virfp);
          fclose(outfp);
          confbb=opnbtv("NTHORCAS.DAT",castsiz);
          setbtv(confbb);
          for (i=0 ; i < (ncasts+2) ; i++) {
               progbar(i,ncasts,4,"▄");
               cast=ptrblok(castblk,i);
               cast->id=i;
               insbtv(cast);
          }
          clsbtv(confbb);
     }
     progbar(400,10,4,"▒");
     fclose(datfp);
     datfp=fopen("NTHORARM.DAT","rb");
     if (!datfp) {
          virfp=fopen("NTHORARM.VIR","rb");
          outfp=fopen("NTHORARM.DAT","wb");
          while (!feof(virfp)) {
               keyin=fgetc(virfp);
               fputc(keyin,outfp);
          }
          fclose(virfp);
          fclose(outfp);
          confbb=opnbtv("NTHORARM.DAT",armysiz);
          setbtv(confbb);
          for (i=0 ; i < (narmys+2) ; i++) {
               progbar(i,narmys,5,"▄");
               army=ptrblok(armyblk,i);
               army->id=i;
               insbtv(army);
          }
          clsbtv(confbb);
     }
     progbar(400,10,5,"▒");
     fclose(datfp);
     datfp=fopen("NTHORCRI.DAT","rb");
     if (!datfp) {
          virfp=fopen("NTHORCRI.VIR","rb");
          outfp=fopen("NTHORCRI.DAT","wb");
          while (!feof(virfp)) {
               keyin=fgetc(virfp);
               fputc(keyin,outfp);
          }
          fclose(virfp);
          fclose(outfp);
          confbb=opnbtv("NTHORCRI.DAT",critsiz);
          setbtv(confbb);
          for (i=0 ; i < (ncrits+2) ; i++) {
               progbar(i,ncrits,6,"▄");
               crit=ptrblok(critblk,i);
               crit->id=i;
               insbtv(crit);
          }
          clsbtv(confbb);
     }
     progbar(400,10,6,"▒");
     fclose(datfp);
     datfp=fopen("NTHORCON.DAT","rb");
     if (!datfp) {
          virfp=fopen("NTHORCON.VIR","rb");
          outfp=fopen("NTHORCON.DAT","wb");
          while (!feof(virfp)) {
               keyin=fgetc(virfp);
               fputc(keyin,outfp);
          }
          fclose(virfp);
          fclose(outfp);
          confbb=opnbtv("NTHORCON.DAT",confsiz);
          setbtv(confbb);
          for (i=0 ; i < nconfs ; i++) {
               confptr=&config;
               insbtv(confptr);
          }
          clsbtv(confbb);
     }
     fclose(datfp);
     datfp=fopen("NTHORMSG.DAT","rb");
     if (!datfp) {
          virfp=fopen("NTHORMSG.VIR","rb");
          outfp=fopen("NTHORMSG.DAT","wb");
          while (!feof(virfp)) {
               keyin=fgetc(virfp);
               fputc(keyin,outfp);
          }
          fclose(virfp);
          fclose(outfp);
          confbb=opnbtv("NTHORMSG.DAT",msgsiz);
     }
     fclose(datfp);
     movmem(scrsav,frzseg(),4000);
     rstwin();
     free(scrbuf);
     free(scrbak);
     free(scrsav);
     rstbtv();
}

/* Discard pending input. */
void eatinp(void)
{
     cncall();
}

/* Update the progress bar. */
void progbar(int done,int total,int row,char *ch)
{
     long bar;  /* progress indicator */
     int k;

     bar=done*3/(total/10);
     if (lastbar != bar) {
          if (bar > 0L) {
               bar-=1L;
          }
          if (bar < 0L) {
               bar=1L;
          }
          if (bar > 30L) {
               bar=30L;
          }
          {
               int last;  /* previous position */

               last=bar+29;
               row+=8;
               for (k=29 ; k < last ; k++) {
                    *(scrbuf+row*160+k*2)=*ch;
                    *(scrbuf+row*160+k*2+1)=27;
               }
          }
          movmem(scrbuf,frzseg(),4000);
          lastbar=bar;
     }
}

/* Determine the player rank. */
int getrank(long exper)
{
     i=15;
     if (explvl[i] > exper && i > 0) {
          while (explvl[i] > exper) {
               i--;
          }
     }
     return(i);
}

/* Resolve the alignment description. */
int getalin(long align)
{
     i=29;
     if (alignlvl[i] > align && i > 0) {
          while (alignlvl[i] > align) {
               i--;
          }
     }
     return(i);
}

/* Store a message for another player. */
void sendmsg(char *to,char *from,char *text)
{
     struct msgrec newmsg;  /* incoming message */
     struct msgrec *msgptr;  /* message pointer */

     memset(&newmsg,0,msgsiz);
     setbtv(msgbb);
     config.msgno+=2;
     bignum(config.msgno);
     strcpy((char *)&newmsg,who);
     msgptr=&msgrec;
     msgptr->num=config.msgno;
     strcpy(newmsg.to,to);
     if (from[0] > 31) {
          strcpy(newmsg.from,from);
     }
     strcpy(newmsg.text,text);
     i=dinsbtv(&newmsg);
     rstbtv();
}

/* Retrieve a message for the current player. */
int readmsg(void)
{
     setbtv(msgbb);
     if (agtbtv(&msgrec,&msgrec,0)) {
          if (!sameas(msgrec.to,vdaptr->player->name)) {
               rstbtv();
               return(1);
          }
          if (msgrec.from[0] > 31) {
               prfmsg(MSGHDR,msgrec.from);
          }
          if (vdaptr->page > -1) {
               prf("\33[0;32m%s\n",msgrec.text);
               outprf(usrnum);
               vdaptr->page++;
          }
          else {
               delbtv();
          }
     }
     else {
          strcpy(vdaptr->prompt,"Settings");
          if (vdaptr->nextst != 700) {
               strcpy(vdaptr->prompt,"Command");
          }
          usrptr->substt=vdaptr->nextst;
          if (!vdaptr->page) {
               prfmsg(NOMSG);
          }
          else {
               prompt();
          }
          rstbtv();
          return(0);
     }
     rstbtv();
     return(1);
}

/* Handle the end of the message list. */
int lastmsg(void)
{
     memset(&msgrec,0,msgsiz);
     setbtv(msgbb);
     strcpy(msgrec.to,vdaptr->player->name);
     stpbtv(&msgrec,33);
     i=5;
     while (!(sameas(msgrec.to,vdaptr->player->name)) && i > 0) {
          i=stpbtv(&msgrec,24);
     }
     if (sameas(msgrec.to,vdaptr->player->name)) {
     }
     vdaptr->amount=absbtv();
     rstbtv();
     return(1);
}

/* Supply a no-op callback for an unused editor slot. */
void readnone(void)
{

}

/* Display a castle in the alliance listing. */
void alcasln(void)
{
     bignum(cast->gold);
     prfmsg(ALCAS2,cast->id,cast->name,cast->terr,who,cast->level);
     outprf(usrnum);
}

/* Handle travel by griffin. */
void griffin(void)
{
     terr=ptrblok(terrblk,vdaptr->i);
     sprintf(tmp,"\33[1;37m Army %s appears in the sky, powered by the griffins!",vdaptr->army->name);
     telterr(vdaptr->i,tmp);
     if (isowner(terr->owner) && terr->troops > 0L) {
          prfmsg(SAFEFLY);
          outprf(usrnum);
          moveto(vdaptr->i);
     }
     else {
          if (random(nvills) < upvillr) {
               prfmsg(SAFEFLY);
               outprf(usrnum);
               moveto(vdaptr->i);
               return;
          }
          prfmsg(CRASHED);
          outprf(usrnum);
          sprintf(tmp,"\33[4m%s with army %s were destroyed in flight.",vdaptr->player->name,vdaptr->army->name);
          vdaptr->player->deaths++;
          vdaptr->player->terr=vdaptr->i;
          vdaptr->army->terr=vdaptr->i;
          strcpy(vdaptr->army->name,"Desperation");
          vdaptr->army->carts=1;
          for (i=0 ; i < 6 ; i++) {
               vdaptr->army->load[i]=0;
          }
          vdaptr->army->armor=10;
          vdaptr->army->scouts=1;
          vdaptr->army->spies=1;
          vdaptr->army->troops=25L;
          vdaptr->army->griffin=0;
          vdaptr->army->potions=0;
          vdaptr->army->kills=0;
          usrptr->substt=STATS5;
          pause();
          outprf(usrnum);
          updplay(vdaptr->player->id);
          sprintf(tmp,"\33[1;31m The broken bodies of Army %s scatter about %s!",vdaptr->army->name,vdaptr->terr->name);
          telterr(vdaptr->i,tmp);
          addnews(tmp);
     }
}

/* Evaluate an offer to buy goods. */
void buyoffer(void)
{
     int ask;  /* asking price */

     vdaptr->onhand=vdaptr->village->stock[vdaptr->item];
     ask=vdaptr->village->price[vdaptr->item];
     ask;
     if (!vdaptr->cost) {
          vdaptr->line=0;
          begsell();
     }
     else {
          dnoffer();
     }
     vdaptr->line++;
     bignum(vdaptr->cost);
     if (vdaptr->cost > vdaptr->amount) {
          if (vdaptr->player->gold < vdaptr->amount) {
               prf("How can you spend more than you have?");
               prf("You are laughed out of the village...");
               outprf(usrnum);
               usrptr->substt=300;
          }
          else {
               if (vdaptr->line > 1) {
                    if (vdaptr->amount < vdaptr->cost/1.7) {
                         buffsay();
                         usrptr->substt=500;
                         prompt();
                         return;
                    }
               }
               if ((random(7)+4) < vdaptr->line) {
                    buffsay();
                    strcpy(vdaptr->prompt,"Command");
                    usrptr->substt=300;
                    prompt();
                    return;
               }
               bignum(vdaptr->amount);
               bignum(vdaptr->cost);
               prf("\n \33[0;34;40mI will accept %s gold. What do you offer? \33[0;33m<\33[1;37m%s\33[0;33m>\33[1;37m",vdaptr->numtxt,vdaptr->numtxt);
               outprf(usrnum);
          }
     }
     else {
          chatsay();
          vdaptr->empties-=vdaptr->qty;
          if (vdaptr->line > 9) {
               addexper(5L);
          }
          else if (vdaptr->line > 6) {
               addexper(2L);
          }
          else if (vdaptr->line > 4) {
               addexper(1L);
          }
          critwin((long)vdaptr->qty);
          vdaptr->player->gold-=vdaptr->amount;
          vdaptr->army->load[vdaptr->item]+=vdaptr->qty;
          vdaptr->village->stock[vdaptr->item]-=(long)vdaptr->qty;
          updplay(vdaptr->player->id);
          updarmy(vdaptr->army->id);
          updvill(vdaptr->village->id);
          vdaptr->item++;
          if (vdaptr->item < 4) {
               askbuy();
          }
          else {
               usrptr->substt=500;
               prfmsg(NOBART);
               prompt();
          }
     }
}

/* Evaluate an offer to sell goods. */
void seloffer(void)
{
     int ask;  /* asking price */

     vdaptr->onhand=vdaptr->village->stock[vdaptr->item];
     ask=vdaptr->village->price[vdaptr->item];
     ask;
     if (!vdaptr->cost) {
          vdaptr->line=0;
          begbuy();
     }
     else {
          upoffer();
     }
     vdaptr->line++;
     bignum(vdaptr->cost);
     if (vdaptr->cost < vdaptr->amount) {
          if (vdaptr->line > 1) {
               if (vdaptr->amount > vdaptr->cost*1.4) {
                    buffsay();
                    usrptr->substt=500;
                    prompt();
                    return;
               }
          }
               if ((random(7)+4) < vdaptr->line) {
                    buffsay();
                    strcpy(vdaptr->prompt,"Command");
                    usrptr->substt=300;
                    prompt();
                    return;
               }
               bignum(vdaptr->amount);
               bignum(vdaptr->cost);
               prf("\n \33[0;34;40mI will give you %s gold. What do you offer? \33[0;33m<\33[1;37m%s\33[0;33m>\33[1;37m ",vdaptr->numtxt,vdaptr->numtxt);
               outprf(usrnum);
          }
     else {
          vdaptr->empties+=vdaptr->qty;
          babysay();
          if (vdaptr->line > 9) {
               addexper(5L);
          }
          else if (vdaptr->line > 6) {
               addexper(2L);
          }
          else if (vdaptr->line > 4) {
               addexper(1L);
          }
          critwin((long)vdaptr->qty);
          vdaptr->player->gold+=vdaptr->amount;
          vdaptr->army->load[vdaptr->item]-=vdaptr->qty;
          vdaptr->village->stock[vdaptr->item]-=(long)vdaptr->qty;
          updplay(vdaptr->player->id);
          updvill(vdaptr->village->id);
          updarmy(vdaptr->army->id);
          vdaptr->item++;
          if (vdaptr->key == 1) {
               usrptr->substt=500;
               prompt();
               return;
          }
          if (vdaptr->item < 4) {
               asksell();
          }
          else {
               vdaptr->item=0;
               askbuy();
          }
     }
}

/* Evaluate the proposed castle deal. */
void casoffer(void)
{
     int ask;  /* asking price */

     vdaptr->onhand=vdaptr->village->stock[vdaptr->item];
     ask=vdaptr->village->price[vdaptr->item];
     ask;
     if (!vdaptr->cost) {
          vdaptr->line=0;
          begbuy();
     }
     else {
          upoffer();
     }
     vdaptr->line++;
     bignum(vdaptr->cost);
     if (vdaptr->cost < vdaptr->amount) {
          if (vdaptr->line > 1) {
               if (vdaptr->amount > vdaptr->cost*1.4) {
                    buffsay();
                    usrptr->substt=500;
                    prompt();
                    return;
               }
          }
          if ((random(7)+4) < vdaptr->line) {
               prf("\33[0;32mThe shop keeps chase you from the village...\n");
               strcpy(vdaptr->prompt,"Command");
               usrptr->substt=300;
               prompt();
               return;
          }
          bignum(vdaptr->amount);
          bignum(vdaptr->cost);
          prf("\n \33[0;34;40mI will give you %s gold. What do you offer? \33[0;33m<\33[1;37m%s\33[0;33m>\33[1;37m ",vdaptr->numtxt,vdaptr->numtxt);
          outprf(usrnum);
     }
     else {
          vdaptr->empties+=vdaptr->qty;
          babysay();
          if (vdaptr->line > 9) {
               addexper(5L);
          }
          else if (vdaptr->line > 6) {
               addexper(2L);
          }
          else if (vdaptr->line > 4) {
               addexper(1L);
          }
          critwin((long)vdaptr->qty);
          vdaptr->player->gold+=vdaptr->amount;
          vdaptr->castle->stores[vdaptr->item]-=(long)vdaptr->qty;
          vdaptr->village->stock[vdaptr->item]-=(long)vdaptr->qty;
          updplay(vdaptr->player->id);
          updvill(vdaptr->village->id);
          updarmy(vdaptr->army->id);
          vdaptr->item++;
          usrptr->substt=500;
          prompt();
     }
}

/* Apply the next castle upgrade. */
void upgcast(void)
{

     j=0;
     for (i=0 ; i < 4 ; i++) {
          if (casneed[vdaptr->castle->level][i+1] > vdaptr->castle->stores[i]) {
               j=1;
          }
     }
     if (casneed[vdaptr->castle->level][0] > vdaptr->player->gold) {
          j=1;
     }
     price=0L;
     for (i=0 ; i < 4 ; i++) {
          price+=vdaptr->castle->workers[i];
     }
     if (casneed[vdaptr->castle->level][5] > price) {
          j=1;
     }
     if (j > 0) {
          j=vdaptr->castle->level;
          prfmsg(NUPGRD);
     }
     else if (!regbad || vdaptr->castle->level < 2) {
          vdaptr->castle->newlevel=vdaptr->castle->level+1;
          vdaptr->castle->building=casdays[vdaptr->castle->newlevel];
          vdaptr->player->gold-=(long)casneed[vdaptr->castle->level][0];
          updplay(vdaptr->player->id);
          for (i=0 ; i < 4 ; i++) {
               vdaptr->castle->stores[i]-=(long)casneed[vdaptr->castle->level][i+1];
          }
          prf("\n");
          prfmsg(CASUPGR,caspart[vdaptr->castle->level],casdays[vdaptr->castle->level]);
          updcast(vdaptr->castle->id);
     }
     else {
          prfmsg(LAMEYAK);
     }
     prompt();
}

/* Choose a name for a generated record. */
void randname(void)
{
     int len;  /* length in bytes */
     int part;  /* current portion */
     int ofs;  /* byte offset */
     int start;  /* starting position */

     len=0;
     tmp[0]=0;
     for (part=0 ; part < 3 ; part++) {
          start=random(37);
          for (ofs=0 ; ofs < 3 ; ofs++) {
               tmp[len]=syllab[start+ofs];
               len++;
          }
     }
     tmp[len]=0;
     tmp[0]=toupper(tmp[0]);
}

/* Play one creature turn. */
void crittrn(void)
{
     int k;
     long gift;  /* amount offered */

     crit->mode=0;
     if (crit->troops < 1L) {
          crit->troops=1L;
     }
     if (random(10) == 5) {
          crit->gold+=1L;
     }
     if (random(100) == 5) {
          crit->troops+=1L;
     }
     if (terr->village > 0 && random(10) > 6) {
          crit->troops+=1L;
          crit->gold+=0L;
     }
     for (k=1 ; nplays > k ; k++) {
          play=ptrblok(playblk,k);
          if (play->terr == crit->terr) {
               crit->mode=1;
               army=ptrblok(armyblk,play->army);
          }
          if (play->align < 0L) {
               if ((crit->id%2) && play->online > -1) {
                    gift=crit->troops/10L;
                    if (gift > 10L) {
                         bignum(gift);
                         othptr=&user[play->online];
                         if (othptr->state == nthstt && othptr->substt > 299 && othptr->substt < 400) {
                              prf("\nSome troops for a member of Chaos, Chaos shall rule!");
                              othprompt(play->online);
                              crit->troops-=2L;
                              army->troops+=2L;
                         }
                    }
               }
               else {
                    crit->target=play->id;
                    if (army->troops < crit->troops) {
                         crit->mode=2;
                    }
               }
          }
          else if (!(crit->id%2) && play->online > -1) {
               crit->target=play->id;
               if (army->troops < crit->troops) {
                    crit->mode=2;
               }
          }
          else {
               gift=crit->troops/10L;
               if (gift > 10L) {
                    bignum(gift);
                    othptr=&user[play->online];
                    if (othptr->state == nthstt && othptr->substt > 299 && othptr->substt < 400) {
                         prf("\nSome troops for a member of Order, Order shall rule!");
                         othprompt(play->online);
                         crit->troops-=2L;
                         army->troops+=2L;
                    }
               }
          }
     }
     if (crit->mode == 2) {
          sprintf(tmp,"\33[0;31mArmy %s assembles for battle against %s.",crit->name,play->name);
          play=ptrblok(playblk,crit->target);
          army=ptrblok(armyblk,play->army);
          fight(crit->troops,army->troops);
          crit->troops=atkleft;
          army->troops=defleft;
          if (ckdead(play,0L)) {
               sprintf(tmp,"\33[0;31mArmy %s destroyed %s!",crit->name,play->name);
          }
          else {
               sprintf(tmp,"\33[0;31mArmy %s attacked %s!",crit->name,play->name);
          }
          addnews(tmp);
          telterr(crit->terr,tmp);
     }
}

/* Check whether the creature can act. */
int critok(void)
{
     register int won;  /* victory flag */

     return(0);
     won=0;
     if (terr->troops > 0L && isowner(terr->owner)) {
          return(0);
     }
     if ((crit->id%2) == 0 && ischaos) {
          fight(crit->troops,terr->troops);
          crit->troops=atkleft;
          terr->troops=defleft;
          won=1;
     }
     if (won) {
          sprintf(tmp,"%s attacked your troops in %s (%d).",crit->name,terr->name,terr->id);
          telowner(terr->owner,tmp);
          if (crit->troops < 1L) {
               sprintf(tmp,"\33[0;31m %s was destroyed by troops in %s.",crit->name,terr->name);
               addnews(tmp);
               crit->terr=-1;
          }
     }
     if (terr->troops > 0L) {
          return(0);
     }
     return(1);
}

/* Resolve combat with a creature. */
void atkcrit(void)
{
     long sent;  /* delivery status */
     long facing;  /* travel direction */

     sent=vdaptr->empties;
     facing=vdaptr->critter->troops;
     bignum(facing);
     bignum(sent);
     vdaptr->army->troops-=sent;
     fight(sent,facing);
     vdaptr->army->troops+=atkleft;
     vdaptr->critter->troops=defleft;
     bignum(vdaptr->army->troops);
     bignum(vdaptr->critter->troops);
     if (vdaptr->critter->troops > 0L) {
          prf("%s absorbs your attack.",vdaptr->critter->name);
     }
     else {
          vdaptr->player->kills++;
          bignum(vdaptr->critter->gold);
          prfmsg(CRIT1,vdaptr->critter->name,who);
          vdaptr->critter->terr=-1;
     }
     addexper((deflost/100L));
     addalign(((vdaptr->critter->id%2) ? (-1L*(deflost/50L)) : (deflost/50L)));
}

/* Distribute the winnings between village guards and gold. */
void critwin(long amt)
{
     vdaptr->village->guards+=((amt/1000L)+1L);
     vdaptr->village->gold+=((amt/200L)+1L);
}

/* Dispatch a castle menu choice. */
void casmenu(char opt)
{
     int num;  /* entry number */

     switch (opt) {
     case '?':
          prfmsg(CASMENU);
          prompt();
          return;
     case 'A':
          if (vdaptr->castle->level > 1) {
               prfmsg(DEFLEV);
               usrptr->substt=620;
               return;
          }
          prfmsg(CASNOTR);
          prompt();
          return;
     case 'O':
          prf("Stay in Castle %s and end your turns?",vdaptr->castle->name);
          outprf(usrnum);
          usrptr->substt=617;
          return;
     case 'F':
          prf("Transfer Funds To or From Treasury? :");
          usrptr->substt=606;
          outprf(usrnum);
          return;
     case 'D':
          prf("\33[1;36m >>>>> Castle %s (%d)<<<<<\n",vdaptr->castle->name,vdaptr->castle->id);
          getowner(vdaptr->castle->owner);
          prf("\33[0;36mBelongs to: %s\n",owner);
          if (vdaptr->castle->level > 0) {
               prf("Castle %s equipped with:\n",vdaptr->castle->name);
               for (i=0 ; vdaptr->castle->level > i ; i++) {
                    prf("%s ",caspart[i]);
                    if (i == 4 && vdaptr->castle->level > 5) {
                         prf("\n");
                    }
               }
               prf("\n");
          }
          if (vdaptr->castle->building > 0) {
               prf("In %d days, %s will be complete.\n",vdaptr->castle->building,caspart[vdaptr->castle->level]);
          }
          prf("      Commodity  Peasants  Production    Storage\n");
          prf("\33[0;32m      ==========================================\33[0;36m\n");
          for (i=0 ; i < 4 ; i++) {
               total=vdaptr->castle->workers[i]/prodrat[i];
               bignum(total);
               strcpy(who2,who);
               bignum(vdaptr->castle->workers[i]);
               strcpy(tmp,who);
               bignum(vdaptr->castle->stores[i]);
               prf("%10s   %10s   %10s   %10s\n",goods[i],tmp,who2,who);
          }
          bignum(vdaptr->castle->troops);
          prf("Soldiers :--------------------------:  %10s\n",who);
          if (vdaptr->castle->level > 0) {
               bignum(vdaptr->castle->gold);
               prf("Treasury : %s    ",who);
               if (vdaptr->castle->level < 3) {
                    prf("\n");
               }
          }
          if (vdaptr->castle->level > 1) {
               prf("Offensive: %d\n",vdaptr->castle->arms);
          }
          if (vdaptr->castle->level > 2) {
               bignum(vdaptr->castle->archers);
               prf("Archers  : %s : Territory Defense 0 : Perimeter Defense 0 :\n",who);
          }
          if (vdaptr->castle->level > 4) {
               bignum(vdaptr->castle->plating);
               prf("Castle Plating : %s\n",who);
          }
          if (vdaptr->castle->level > 6 && vdaptr->castle->gravwell > 0) {
               prf("\33[1;31m▄▀▄▀▄▀▄▀ The gravity well from this castle is operating ▄▀▄▀▄▀▄▀\n");
          }
          if (vdaptr->castle->level > 7 && vdaptr->castle->invis > 0) {
               prf("\33[1;31m ▄▀▄▀▄▀▄▀ This castle is invisible ▄▀▄▀▄▀▄▀\n");
               prompt();
               return;
          }
          prompt();
          return;
     case 'U':
          if (!vdaptr->castle->building) {
               prfmsg(CASL1+vdaptr->castle->level,casneed[j][0],casneed[j][1],casneed[j][2],casneed[j][3],casneed[j][4],casneed[j][5]);
               outprf(usrnum);
               usrptr->substt=616;
               return;
          }
          prfmsg(NOTDONE);
          prompt();
          return;
     case 'T':
          prf("Take products from Grain, Wood, Stone or Iron (G/W/S/I) ? :");
          outprf(usrnum);
          usrptr->substt=608;
          return;
     case 'L':
          prf("Transfer Grain, Wood, Stone or Iron to castle storage (G/W/S/I) ? :");
          outprf(usrnum);
          usrptr->substt=609;
          return;
     case 'M':
          prf("Take or Leave soldiers (T/L)?");
          outprf(usrnum);
          usrptr->substt=604;
          return;
     case 'P':
          prf("Transfer Peasants from Grain, Wood, Stone or Iron (G/W/S/I) ? :");
          outprf(usrnum);
          usrptr->substt=610;
          return;
     case 'S':
          prf("Take or leave peasants (T/L)?");
          outprf(usrnum);
          usrptr->substt=601;
          return;
     case 'C':
          if (vdaptr->castle->id > 1) {
               if (vdaptr->player->alliance < 1) {
                    vdaptr->castle->owner=vdaptr->player->id;
                    updcast(vdaptr->castle->id);
               }
               else {
                    prf("Claim as Personal or Alliance (P/A)? ");
                    outprf(usrnum);
                    usrptr->substt=618;
                    return;
               }
               }
               else {
                    prfmsg(TANEYAK);
                    prompt();
                    return;
               }
               prompt();
               return;
     case 'R':
          usrptr->substt=619;
          if (vdaptr->castle->id < 2) {
               prfmsg(TANEBOOT);
               strcpy(vdaptr->prompt,"Command");
               usrptr->substt=300;
               prompt();
               return;
          }
          if (vdaptr->castle->id == 2 || vdaptr->castle->id == 3) {
               prfmsg(NOCASAT,vdaptr->castle->name);
               strcpy(vdaptr->prompt,"Command");
               usrptr->substt=300;
               prompt();
               return;
          }
          prf("Press Return to Destroy This Castle...");
          outprf(usrnum);
          sprintf(tmp,"%s has destroyed castle %s.",vdaptr->player->name,vdaptr->castle->name);
          return;
     case 'X':
          vdaptr->player->castle=-1;
          sprintf(tmp,"%s leaves castle %s.\n",vdaptr->player->name,vdaptr->castle->name);
          telterr(vdaptr->player->terr,tmp);
          strcpy(vdaptr->prompt,"Command");
          usrptr->substt=300;
          prompt();
          return;
     default:
          prfmsg(HELPYA);
     }
     prompt();
}

/* Process elapsed campaign time. */
void catchup(void)
{
     int hours;  /* elapsed hours */
     int hr;  /* hour of day */
     long born;  /* creation time */
     int today;  /* current day */
     int hour;  /* hour of day */

     today=config.day;
     hour=now();
     hr=hour;
     hour=hour;
     for (i=0 ; i < nvills ; i++) {
          vill=ptrblok(villblk,i);
          if (vill->saveday != -1 && vill->name[0] != 0 && (vill->saveday != today || vill->savehour != hour)) {
               born=0L;
               hours=today;
               hours=hours-vill->saveday*24;
               if (vill->savehour > hour) {
                    hours+=vill->savehour;
               }
               for (j=0 ; j < hours ; j++) {
                    born+=(((config.peasants/24L)/nvills)+1L);
               }
               vill->peasants+=born;
               updvill(i);
          }
     }
     for (i=0 ; i < ncasts ; i++) {
          cast=ptrblok(castblk,i);
          if (cast->saveday != -1 && cast->name[0] != 0 && (cast->saveday != today || cast->savehour != hour)) {
               hours=today;
               hours=hours-cast->saveday*24;
               if (cast->savehour > hour) {
                    hours+=cast->savehour;
               }
               for (j=0 ; j < hours ; j++) {
                    for (k=0 ; k < 4 ; k++) {
                         cast->stores[k]+=((cast->workers[k]/prodrat[k])/24L);
                         cast->troops+=((cast->workers[k]/peasrat[k])/24L);
                    }
               }
               updcast(i);
          }
     }
}

/* Look up the owner of the selected holding. */
void getowner(int who)
{
     int whom;  /* recipient index */
     int allyno;  /* alliance number */

     whom=who;
     ischaos=0;
     isorder=0;
     strcpy(owner,"Bandits");
     if (whom > 1000) {
          allyno=whom-1000;
          ally=ptrblok(allyblk,allyno);
          if (ally->align > 0L) {
               isorder=1;
          }
          if (ally->align < 0L) {
               ischaos=1;
          }
          strcpy(owner,ally->name);
     }
     else {
          play=ptrblok(playblk,whom);
          if (play->align > 0L) {
               isorder=1;
          }
          if (play->align < 0L) {
               ischaos=1;
          }
          strcpy(owner,play->name);
          if (vdaptr->find == whom) {
               strcpy(owner,"Yourself");
          }
     }
}

/* Resolve combat against an army. */
void atkarmy(void)
{
     long sent;  /* delivery status */
     long slain;  /* casualty count */

     sent=vdaptr->empties;
     slain=vdaptr->army->troops;
     vdaptr->army->troops-=sent;
     if (isowner(vdaptr->foe->owner)) {
          prfmsg(NOWAY1);
     }
     else {
          getowner(vdaptr->foe->owner);
          sprintf(tmp," %s is attacking your army %s, in %d!",vdaptr->player->name,vdaptr->foe->name,vdaptr->player->terr);
          telowner(vdaptr->foe->owner,tmp);
          fightarm(sent,vdaptr->foe->troops,(long)vdaptr->foe->armor);
          vdaptr->foe->armor=armleft;
          vdaptr->army->troops+=atkleft;
          slain=(vdaptr->foe->troops-defleft);
          addexper(slain);
          if (isorder) {
               addalign(2*slain);
          }
          else {
               addalign(-2*slain);
          }
          vdaptr->foe->troops=defleft;
          if (!defleft && !defgone) {
               sprintf(tmp," %s has captured your army %s, in %d!",vdaptr->player->name,vdaptr->foe->name,vdaptr->player->terr);
               telowner(vdaptr->foe->owner,tmp);
               sprintf(tmp," %s has captured army %s.",vdaptr->player->name,vdaptr->foe->name);
               addnews(tmp);
               vdaptr->foe->owner=vdaptr->player->id;
               prfmsg(CAPT1,vdaptr->foe->name);
          }
          else {
               prfmsg(KILL1,vdaptr->foe->name);
               sprintf(tmp," %s has destroyed your army %s, in %d!",vdaptr->player->name,vdaptr->foe->name,vdaptr->player->terr);
               telowner(vdaptr->foe->owner,tmp);
               sprintf(tmp," %s has destroyed army %s.",vdaptr->player->name,vdaptr->foe->name);
               addnews(tmp);
               vdaptr->foe->owner=-1;
               vdaptr->foe->terr=-1;
               vdaptr->foe->name[0]=0;
          }
     }
}

/* Advance to the next target. */
void nxtarget(void)
{
     if (vdaptr->sel < nplays) {
          play=ptrblok(playblk,vdaptr->sel);
          if (play->terr == vdaptr->player->terr && vdaptr->find != play->id && play->castle == -1 && play->name[0] != 0) {
               prfmsg(ATAKDIS,play->name);
               outprf(usrnum);
               usrptr->substt=309;
               return;
          }
          vdaptr->sel++;
          if (vdaptr->sel < nplays) {
               btuinj(usrnum,240);
               return;
          }
     }
     if (vdaptr->retst < ncrits) {
          vdaptr->critter=ptrblok(critblk,vdaptr->retst);
          if (vdaptr->critter->terr == vdaptr->player->terr) {
               prfmsg(ATAKDIS,vdaptr->critter->name);
               outprf(usrnum);
               usrptr->substt=309;
               return;
          }
          vdaptr->retst++;
          if (vdaptr->retst < ncrits) {
               btuinj(usrnum,240);
               return;
          }
     }
     if (vdaptr->line < narmys) {
          vdaptr->foe=ptrblok(armyblk,vdaptr->line);
          if (vdaptr->foe->terr == vdaptr->player->terr && vdaptr->foe->player < 0) {
               prfmsg(ATAKDIS,vdaptr->foe->name);
               outprf(usrnum);
               usrptr->substt=309;
               return;
          }
          vdaptr->line++;
          if (vdaptr->line < narmys) {
               btuinj(usrnum,240);
          }
          else {
               usrptr->substt=300;
               prompt();
          }
     }
}

/* Generate the territories for a new world. */
void makterrs(void)
{
     int terno;  /* territory number */
     int way;  /* direction of travel */
     int chk;  /* check result */
     int num;  /* entry number */

     for (terno=0 ; (nterrs+1) > terno ; terno++) {
          terr=ptrblok(terrblk,terno);
          for (way=0 ; way < 8 ; way++) {
               terr->exits[way]=0;
          }
          terr->id=terno;
     }
     for (terno=0 ; (nterrs+1) > terno ; terno++) {
          terr=ptrblok(terrblk,terno);
          terr->side=0;
          for (r=0 ; r < 30 ; r++) {
               terr->name[r]=0;
          }
          for (r=random(6)+5 ; r > -1 ; r--) {
               terr->name[r]=conson[random(20)];
               if (!(r%3)) {
                    terr->name[r]=vowels[random(6)];
               }
          }
          if (terno < 11) {
               sprintf(terr->name,"\33[0;1;36m<Haven Of Order>",terno);
          }
          else if ((nterrs-11) < terno) {
               sprintf(terr->name,"\33[0;1;35m<Haven Of Chaos>",terno);
          }
          else {
               terr->name[0]=toupper(terr->name[0]);
          }
          r=0;
          n=1;
          for (way=0 ; n > way ; way++) {
               k=0;
               while (!k) {
                    exitter=random(nterrs);
                    if (exitter != terno) {
                         k=1;
                         for (chk=0 ; chk < 8 ; chk++) {
                              if (terr->exits[chk] == exitter) {
                                   k=0;
                              }
                         }
                    }
               }
               if (terr->exits[way]) {
                    while (terr->exits[way] && way < 8) {
                         way++;
                    }
               }
               if (!terr->exits[way] && way < 8) {
                    terr->exits[way]=exitter;
                    terr=ptrblok(terrblk,exitter);
                    k=0;
                    r=0;
                    while (!(k) && r < 8) {
                         if (!terr->exits[r]) {
                              terr->exits[r]=terno;
                              k=1;
                         }
                         r++;
                    }
                    terr=ptrblok(terrblk,terno);
               }
          }
          terr->troops=0L;
          terr->owner=0;
          terr->stance=0;
          terr->traps=0;
          terr->trapper=0;
          terr->castle=0;
          if ((nterrs/2) == terno) {
               terr->castle=1;
          }
          if (terno == 1) {
               terr->castle=2;
          }
          if (nterrs == terno) {
               terr->castle=3;
          }
     }
}

/* Link territories through their exits. */
void makexits(void)
{
     int num;  /* entry number */
     struct terr *othter;  /* other territory */
     int try;  /* attempt count */
     int most;  /* upper bound */
     int least;  /* lower bound */
     int n;
     int k;
     int l;
     int ok;  /* success flag */

     for (n=0 ; nterrs+1 > n ; n++) {
          terr=ptrblok(terrblk,n);
          for (k=0 ; k < 8 ; k++) {
               terr->exits[k]=0;
          }
     }
     for (n=1 ; n < 11 ; n++) {
          k=0;
          terr=ptrblok(terrblk,n);
          terr->exits[k]=n+1;
          k++;
          if (n > 1) {
               terr->exits[k]=n-1;
               k++;
          }
          terr->exits[k]=n+2;
          k++;
          if (n > 2) {
               terr->exits[k]=n-2;
               k++;
          }
          terr->exits[k]=n+3;
          k++;
          if (n > 3) {
               terr->exits[k]=n-3;
               k++;
          }
     }
     n=nterrs;
     for (n=n-10 ; nterrs+1 > n ; n++) {
          k=0;
          terr=ptrblok(terrblk,n);
          terr->exits[k]=n-1;
          k++;
          if (nterrs > n) {
               terr->exits[k]=n+1;
               k++;
          }
          terr->exits[k]=n-2;
          k++;
          if (nterrs-1 > n) {
               terr->exits[k]=n+2;
               k++;
          }
          terr->exits[k]=n-3;
          k++;
          if (nterrs-2 > n) {
               terr->exits[k]=n+3;
               k++;
          }
     }
     for (n=1 ; nterrs+1 > n ; n++) {
          least=2;
          terr=ptrblok(terrblk,n);
          for (k=0 ; k < least ; k++) {
               num=0;
               while (!num) {
                    exitter=random(nterrs);
                    if (exitter != n) {
                         num=1;
                         for (l=0 ; l < 8 ; l++) {
                              if (terr->exits[l] == exitter) {
                                   num=0;
                              }
                         }
                    }
               }
               if (terr->exits[k] != 0) {
                    while (terr->exits[k] != 0 && k < 8) {
                         k++;
                    }
               }
               if (terr->exits[k] == 0 && k < 8) {
                    terr->exits[k]=exitter;
                    terr=ptrblok(terrblk,exitter);
                    num=0;
                    l=0;
                    while (!num && l < 8) {
                         if (terr->exits[l] == 0) {
                              terr->exits[l]=n;
                              num=1;
                         }
                         l++;
                    }
                    terr=ptrblok(terrblk,n);
               }
          }
          terr->troops=0L;
          terr->owner=0;
          terr->stance=0;
          terr->traps=0;
          terr->trapper=0;
          terr->castle=0;
          if (n == 1) {
               terr->castle=1;
          }
          most=random(3)+1;
          for (try=0 ; try < most ; try++) {
               terr=ptrblok(terrblk,n);
               k=0;
               while (terr->exits[k] != 0 && k < 8) {
                    k++;
               }
               if (k < 8) {
                    num=n;
                    while (num == n) {
                         num=random(nterrs)+1;
                         othter=ptrblok(terrblk,num);
                         ok=noexit(num,terr);
                         if (ok) {
                              ok=noexit(n,othter);
                         }
                         if (othter->exits[7] != 0 || !ok || num == n) {
                              num=n;
                         }
                         else {
                              l=0;
                              while (terr->exits[l] != 0 && l < 8) {
                                   l++;
                              }
                              terr->exits[k]=num;
                                   othter->exits[l]=n;
                              }
                    }
               }
          }
     }
     for (n=1 ; nterrs+1 > n ; n++) {
          if (!shortest(1,n,1)) {
               try=n;
               while (try == n) {
                    try=random(n)+1;
                    othter=ptrblok(terrblk,try);
                    ok=noexit(try,terr);
                    if (ok) {
                         ok=noexit(n,othter);
                    }
                    if (othter->exits[0] == 0 || (othter->exits[8] != 0 && ok)) {
                         try=n;
                    }
                    else {
                         m=0;
                         while (terr->exits[m] != 0 && m < 9) {
                              m++;
                         }
                         terr->exits[k]=try;
                              othter->exits[m]=n;
                         }
               }
          }
     }
     for (n=11 ; nterrs+1 > n ; n++) {
          if (!shortest(n,1,1)) {
               try=n;
               while (try == n) {
                    try=random(n)+1;
                    othter=ptrblok(terrblk,try);
                    ok=noexit(try,terr);
                    if (ok) {
                         ok=noexit(n,othter);
                    }
                    if (othter->exits[0] == 0 || (othter->exits[8] != 0 && ok)) {
                         try=n;
                    }
                    else {
                         m=0;
                         while (terr->exits[m] != 0 && m < 9) {
                              m++;
                         }
                         terr->exits[k]=try;
                              othter->exits[m]=n;
                         }
               }
          }
     }
     for (n=0 ; nterrs+1 > n ; n++) {
          terr=ptrblok(terrblk,n);
          num=0;
          while (!num) {
               num=1;
               for (k=0 ; k < 7 ; k++) {
                    if (terr->exits[k] > terr->exits[k+1] && terr->exits[k+1] != 0) {
                         m=terr->exits[k+1];
                         terr->exits[k+1]=terr->exits[k];
                         terr->exits[k]=m;
                         num=0;
                    }
               }
          }
          clredges();
     }
}

/* Find a short path between territories. */
int shortest(int from,int to,int mode)
{
     int seen;  /* bitmap of explored territories */
     int k;

     j=0;
     pthdepth=0;
     pthterr[0]=from;
     pthexit[0]=0;
     pthlen=999;
     pthmax=20;
     return;
     while (1) {
          terr=ptrblok(terrblk,pthterr[pthdepth]);
          if (terr->exits[pthexit[pthdepth]] == 0 || pthexit[pthdepth] > 8 || pthdepth > pthmax) {
               pthdepth--;
               if (pthdepth < 0) {
                    if (pthlen < 21) {
                         return(1);
                    }
                    return(0);
               }
          }
          terr=ptrblok(terrblk,pthterr[pthdepth]);
          if (terr->exits[pthexit[pthdepth]] != 0) {
               if (terr->exits[pthexit[pthdepth]] == to) {
                    pthlen=to;
                    if (mode) {
                         return(1);
                    }
               }
               else if (to < 20) {
                    for (k=0 ; k < pthdepth ; k++) {
                         if (pthterr[k] == terr->exits[pthexit[pthdepth]]) {
                              seen=1;
                         }
                    }
                    if (!seen) {
                         pthterr[pthdepth+1]=terr->exits[pthexit[pthdepth]];
                         pthexit[pthdepth+1]=-1;
                         pthdepth++;
                    }
               }
          }
          pthexit[pthdepth]++;
     }
}

/* Ask for confirmation before resetting the campaign. */
void askreset(void)
{
     prfmsg(CERTAIN);
     outprf(usrnum);
     usrptr->substt=4000;
}

/* Reinitialize the campaign after confirmation. */
void resetgam(void)
{
     FILE *fp;  /* open stream */

     unlink("NTHORTER.DAT");
     unlink("NTHORPLA.DAT");
     unlink("NTHORVIL.DAT");
     unlink("NTHORALL.DAT");
     unlink("NTHORARM.DAT");
     unlink("NTHORCRI.DAT");
     unlink("NTHORMSG.DAT");
     unlink("NTH\\NTHORDER\\BATTLES.NTH");
     unlink("NTH\\NTHORDER\\NTHRUMOR.YAK");
     config.rotrate=10;
     config.day=1;
     config.refill=4;
     config.moonday=0;
     config.season=0;
     config.handles=1;
     config.crdrate=60;
     config.daymoves=1200;
     config.ordgold=0L;
     config.chagold=0L;
     config.ordtroops=0L;
     config.order=0;
     config.chaos=0;
     config.econ=0;
     config.peasants=240000L;
     config.ntrail=12;
     config.chaos=0;
     config.order=0;
     config.ordtroops=0L;
     config.chagold=0L;
     config.ordgold=0L;
     config.castles=0;
     config.villages=0;
     config.nterrs=newterrs;
     config.nplays=newplays;
     config.nvills=newvills;
     config.nalls=newalls;
     config.narmys=newarmys;
     config.ncrits=newcrits;
     config.ncasts=newcasts;
     fp=fopen("nthorder.cfg","wb");
     fwrite(&config,confsiz,1,fp);
     fclose(fp);
}

/* Check the exit list for duplicate destinations. */
void dupexits(void)
{
     int n;
     int k;
     int l;

     for (n=1 ; nterrs+1 > n ; n++) {
          terr=ptrblok(terrblk,n);
          for (l=0 ; l < 7 ; l++) {
               for (k=l+1 ; k < 8 ; k++) {
                    if (terr->exits[l] == terr->exits[k]) {
                         for (m=l ; m < 7 ; m++) {
                              terr->exits[m]=terr->exits[m+1];
                         }
                         terr->exits[8]=0;
                    }
               }
          }
     }
}

/* Scroll the display upward. */
void scrlup(void)
{
     int row;  /* screen row */
     FILE *fp;  /* open stream */

     scr2=alcmem(4000);
     scrptr=alcmem(4000);
     scr1=alcmem(4000);
     movmem(frzseg(),scrptr,4000);
     scrbuf=alcmem(4000);
     scblank(scrbuf,30);
     scblank(scr2,31);
     scblank(scr1,31);
     sstatr(27);
     setwin(NULL,0,0,70,22,0);
     locate(0,0);
     fp=fopen("NTHORUP.BIN","rb");
     for (i=0 ; i < 2000 ; i++) {
          keyin=fgetc(fp);
          *(scrbuf+(i/80)*160+(i%80)*2)=keyin;
          keyin=fgetc(fp);
          *(scrbuf+(i/80)*160+(i%80)*2+1)=keyin;
     }
     fclose(fp);
     movmem(scrptr,scr1,scrsiz);
     boxcol=27;
     boxrow=0;
     for (row=0 ; row < 9 ; row++) {
          drwbox(0);
          boxrow++;
     }
     movmem(scrptr,frzseg(),4000);
     free(scr1);
     free(scrbuf);
     free(scr2);
     free(scrptr);
}

/* Scroll the display downward. */
void scrldn(void)
{
     int row;  /* screen row */
     FILE *fp;  /* open stream */

     scr2=alcmem(4000);
     scrptr=alcmem(4000);
     scr1=alcmem(4000);
     movmem(frzseg(),scrptr,4000);
     scrbuf=alcmem(4000);
     scblank(scrbuf,30);
     scblank(scr2,31);
     scblank(scr1,31);
     fp=fopen("NTHORUP.BIN","rb");
     for (i=0 ; i < 2000 ; i++) {
          keyin=fgetc(fp);
          *(scrbuf+(i/80)*160+(i%80)*2)=keyin;
          keyin=fgetc(fp);
          *(scrbuf+(i/80)*160+(i%80)*2+1)=keyin;
     }
     fclose(fp);
     for (row=9 ; row > 0 ; row--) {
          drwbox(0);
          boxrow--;
     }
     movmem(scrptr,frzseg(),4000);
     rstwin();
     free(scr1);
     free(scrbuf);
     free(scr2);
     free(scrptr);
}

/* Run the delay loop. */
void waste(int num)
{
     int k;

     for (k=0 ; k < num ; k++) {
          for (j=0 ; j < 32000 ; j++) {
          }
          for (j=0 ; j < 32000 ; j++) {
          }
          for (j=0 ; j < 32000 ; j++) {
          }
     }
}

/* Draw the border of the display area. */
void drwbox(int boxno)
{
     int row;  /* screen row */
     int r;
     int c;
     int from;  /* sender account */
     int to;  /* recipient account */
     int col;  /* screen column */

     to=boxrow;
     row=boxpos[boxno][0];
     movmem(scrptr,scr1,scrsiz);
     for (r=0 ; r < 8 ; r++) {
          col=boxcol;
          from=boxpos[boxno][1];
          for (c=0 ; c < 23 ; c++) {
               if (*(scrbuf+row*160+from*2) != 32) {
                    *(scr1+to*160+col*2)=*(scrbuf+row*160+from*2);
                    *(scr1+to*160+col*2+1)=*(scrbuf+row*160+from*2+1);
                    *(scr1+(to+1)*160+(col+1)*2+1)=24;
               }
               from++;
               col++;
          }
          row++;
          to++;
     }
     movmem(scr1,frzseg(),4000);
     waste(3);
}

/* Close the town file. */
void clstown(void)
{
     if (townopen) {
          fclose(townfp);
     }
}

/* Open the town file. */
void opntown(void)
{
     townfp=fopen("nth\\nthorder\\towns.dat","rt");
     if (townfp) {
          townopen=1;
     }
}

/* Retrieve a town record. */
void gettown(void)
{
     char town[100];  /* town text */
     int k;

     if (townopen) {
          for (k=0 ; k < 300 ; k++) {
               tmp[k]=0;
          }
          line=mdfgets(tmp,300,townfp);
          if (tmp[3] == 0) {
               fclose(townfp);
               townfp=fopen("nth\\nthorder\\towns.dat","rt");
               townpfx++;
               for (k=0 ; k < 300 ; k++) {
                    tmp[k]=0;
               }
               line=mdfgets(tmp,300,townfp);
          }
          strcpy(town,tmp);
          switch (townpfx) {
          case 0:
               break;
          case 1:
               sprintf(tmp,"New %s",town);
               break;
          case 2:
               sprintf(tmp,"Olde %s",town);
               break;
          case 3:
               sprintf(tmp,"West %s",town);
               break;
          case 4:
               sprintf(tmp,"East %s",town);
               break;
          default:
               townpfx=0;
          }
          k=1;
          tmp[0]=toupper(tmp[0]);
          while (tmp[k] != 0) {
               if (tmp[k-1] == ' ') {
                    tmp[k]=toupper(tmp[k]);
               }
               if (tmp[k] > 0 && tmp[k] < 32) {
                    tmp[k]=32;
               }
               k++;
          }
     }
     else {
          tmp[0]=0;
     }
}

/* Advance through the town records. */
void nxttown(void)
{

}

/* Check the account address lines for numeric entries. */
void chkaddr(void)
{
     if (numonly(usaptr->usrad1) || numonly(usaptr->usrad2) || numonly(usaptr->usrad3) || numonly(usaptr->usrad4)) {
     }
}

/* Check that the input consists of digits. */
int numonly(char *str)
{
     int ok;  /* success flag */

     ok=1;
     for (i=0 ; i < 30 ; i++) {
          tmp[i]=0;
     }
     i=0;
     strcpy(tmp,str);
     while (tmp[i] != 0) {
          if (tmp[i]='.') {
               if (tmp[i] < '0' || tmp[i] > '9') {
                    ok=0;
               }
          }
     }
     strcpy(numtown,tmp);
     return(ok);
}

/* Show the host information. */
void shohost(void)
{

     i=0;
     townfp=fopen(hidfile,"rt");
     if (townfp) {
          while (i < hidlins) {
               line=mdfgets(&townlin[i*20],50,townfp);
               strcpy(tmp,&townlin[i*20]);
               dmaok();
               shocst(tmp,"%s","");
               i++;
          }
          fclose(townfp);
     }
}

/* Check the module registration status. */
void chkreg(void)
{
     char code[4];  /* code text */
     char digit[4];  /* digit text */
     char buf[66];  /* working buffer */
     char out[46];  /* room output service */
     int n;
     int prev;  /* preceding entry */

     hidfile[6]=WORLDACT1;
     strcpy(buf,regno);
     hidfile[0]=WORLDACT2;
     for (i=0 ; i < 20 ; i++) {
          regno[i]=0;
          hidfile[3]=WORLDACT3;
          out[i]=0;
     }
     hidfile[5]=WORLDACT4;
     regno[0]=11;
     regno[1]=buf[0];
     regno[2]=buf[1];
     regno[3]=buf[2];
     regno[4]=buf[3];
     hidfile[4]=WORLDACT5;
     regno[5]=buf[5];
     regno[6]=buf[4];
     regno[7]=buf[6];
     hidfile[8]=WORLDACT6;
     regno[8]=buf[7];
     regno[9]=buf[0];
     regno[10]=buf[2];
     hidfile[7]=WORLDACT7;
     regno[11]=buf[5];
     strcpy(buf,WORLDACT8);
     hidfile[12]=0;
     for (i=1 ; i < 12 ; i++) {
          code[0]=regno[i];
          hidfile[2]=WORLDACT9;
          code[1]=0;
          digit[0]=regno[i-1];
          digit[1]=0;
          n=code[0];
          prev=digit[0];
          hidfile[1]=WORLDACT10;
          n=(prev*n)*6;
          if (n > WORLDACT11) {
               while (n > WORLDACT12) {
                    n=n-35;
               }
          }
          out[i-1]=buf[n];
     }
     hidfile[9]=WORLDACT13;
     for (i=0 ; i < WORLDACT14 ; i++) {
          hidfile[11]=WORLDACT15;
          for (j=0 ; j < 20 ; j++) {
               hidfile[10]=WORLDACT16;
               townlin[i*20+j]=0;
          }
     }
     hidlins=1;
     hidcnt=0;
     regbad=strcmp(out,regkey);
     shohost();
     strcpy(regno,out);
}

/* Count the lines available in the dialogue files. */
void cntyaks(void)
{
     townfp=fopen("NTH\\NTHORDER\\CHATTER.YAK","rt");
     if (townfp) {
          tmp[0]=5;
          while (tmp[0] != 0) {
               for (i=0 ; i < 50 ; i++) {
                    tmp[i]=0;
               }
               line=mdfgets(tmp,300,townfp);
               nms1++;
          }
          nms1--;
          fclose(townfp);
     }
     else {
          notok=1;
          return;
     }
     townfp=fopen("NTH\\NTHORDER\\BUFFALO.YAK","rt");
     if (townfp) {
          tmp[0]=5;
          while (tmp[0] != 0) {
               for (i=0 ; i < 50 ; i++) {
                    tmp[i]=0;
               }
               line=mdfgets(tmp,300,townfp);
               nms2++;
          }
          nms2--;
          fclose(townfp);
     }
     else {
          notok=1;
          return;
     }
     townfp=fopen("NTH\\NTHORDER\\BIGHAIRY.YAK","rt");
     if (townfp) {
          tmp[0]=5;
          while (tmp[0] != 0) {
               for (i=0 ; i < 50 ; i++) {
                    tmp[i]=0;
               }
               line=mdfgets(tmp,300,townfp);
               nms3++;
          }
          nms3--;
          fclose(townfp);
     }
     else {
          notok=1;
          return;
     }
     townfp=fopen("NTH\\NTHORDER\\OLD.YAK","rt");
     if (townfp) {
          tmp[0]=5;
          while (tmp[0] != 0) {
               for (i=0 ; i < 50 ; i++) {
                    tmp[i]=0;
               }
               line=mdfgets(tmp,300,townfp);
               nms4++;
          }
          nms4--;
          fclose(townfp);
     }
     else {
          notok=1;
          return;
     }
     townfp=fopen("NTH\\NTHORDER\\BABY.YAK","rt");
     if (townfp) {
          tmp[0]=5;
          while (tmp[0] != 0) {
               for (i=0 ; i < 50 ; i++) {
                    tmp[i]=0;
               }
               line=mdfgets(tmp,300,townfp);
               nms5++;
          }
          nms5--;
          fclose(townfp);
     }
     else {
          notok=1;
          return;
     }
}

/* Test that none of the eight exits leads to the given territory. */
int noexit(int terno,struct terr *tptr)
{
     int k;
     int ok;  /* success flag */

     k=0;
     ok=1;
     while (k < 8) {
          if (tptr->exits[k] == terno) {
               ok=0;
          }
          k++;
     }
     return(ok);
}

/* Place castles in the new world. */
void makcasts(void)
{
     cast=ptrblok(castblk,1);
     cast->terr=(nterrs/2);
     cast->id=1;
     strcpy(cast->name,"▄▌TaneLorn▐▄");
     cast->owner=0;
     for (j=0 ; j < 6 ; j++) {
          cast->stores[j]=random(100);
          cast->workers[j]=random(100);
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
     cast=ptrblok(castblk,2);
     cast->terr=1;
     cast->id=1;
     strcpy(cast->name,"▄▌Order▐▄");
     cast->owner=0;
     for (j=0 ; j < 6 ; j++) {
          cast->stores[j]=random(100);
          cast->workers[j]=random(100);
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
     cast=ptrblok(castblk,3);
     cast->terr=nterrs;
     cast->id=1;
     strcpy(cast->name,"▄▌Chaos▐▄");
     cast->owner=0;
     for (j=0 ; j < 6 ; j++) {
          cast->stores[j]=random(100);
          cast->workers[j]=random(100);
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

/* Place villages in the new world. */
void makvills(void)
{
     int num;  /* entry number */
     int cnt;  /* running count */

     vill=ptrblok(villblk,1);
     strcpy(vill->name,"\33[0;1;36mOrder");
     terr=ptrblok(terrblk,1);
     terr->village=1;
     vill->id=1;
     vill->terr=1;
     vill->gold=0L;
     vill->spare1=0;
     vill->peasants=0L;
     vill->saveday=0;
     vill->savehour=0;
     vill->guards=(random(5000)+100L);
     vill->lastvis=0;
     strcpy(vill->visitor,"The VOID");
     for (n=0 ; n < 6 ; n++) {
          vill->stock[n]=random(500)+1000;
          vill->maxstk[n]=vill->stock[n];
          vill->price[n]=random(40)+60;
          if (random(50) > 25) {
               vill->price[n]*=-1;
          }
     }
     vill=ptrblok(villblk,2);
     strcpy(vill->name,"\33[0;1;36mChaos");
     terr=ptrblok(terrblk,nterrs);
     terr->village=2;
     vill->id=1;
     vill->terr=nterrs;
     vill->gold=0L;
     vill->spare1=0;
     vill->peasants=0L;
     vill->saveday=0;
     vill->savehour=0;
     vill->guards=(random(5000)+100L);
     vill->lastvis=0;
     strcpy(vill->visitor,"The VOID");
     for (n=0 ; n < 6 ; n++) {
          vill->stock[n]=random(500)+1000;
          vill->maxstk[n]=vill->stock[n];
          vill->price[n]=random(40)+60;
          if (random(50) > 25) {
               vill->price[n]*=-1;
          }
     }
     vill=ptrblok(villblk,3);
     strcpy(vill->name,"\33[0;1;36mBalance");
     terr=ptrblok(terrblk,(nterrs/2));
     terr->village=3;
     vill->id=1;
     vill->terr=(nterrs/2);
     vill->gold=0L;
     vill->spare1=0;
     vill->peasants=0L;
     vill->saveday=0;
     vill->savehour=0;
     vill->guards=(random(5000)+100L);
     vill->lastvis=0;
     strcpy(vill->visitor,"The VOID");
     for (n=0 ; n < 6 ; n++) {
          vill->stock[n]=random(500)+1000;
          vill->maxstk[n]=vill->stock[n];
          vill->price[n]=random(40)+60;
          if (random(50) > 25) {
               vill->price[n]*=-1;
          }
     }
     for (i=4 ; i < (nvills+1) ; i++) {
          vill=ptrblok(villblk,i);
          if (nvills-nvills/5 > i) {
               k=0;
               while (!k) {
                    j=random(nterrs);
                    terr=ptrblok(terrblk,j);
                    if (!terr->village) {
                         terr->village=i;
                         k=1;
                    }
               }
               strcpy(vill->name,terr->name);
               gettown();
               if (tmp[0] != 0) {
                    strcpy(vill->name,tmp);
               }
               vill->id=i;
               vill->terr=j;
          }
          else {
               vill->name[0]=0;
               vill->id=i;
               vill->terr=-1;
          }
          vill->gold=0L;
          vill->spare1=0;
          vill->peasants=0L;
          vill->saveday=0;
          vill->savehour=0;
          vill->guards=(random(500)+100L);
          vill->lastvis=0;
          strcpy(vill->visitor,"The VOID");
          for (n=0 ; n < 6 ; n++) {
               vill->stock[n]=random(500)+1000;
               vill->maxstk[n]=vill->stock[n];
               vill->price[n]=random(40)+60;
               if (random(50) > 25) {
                    vill->price[n]*=-1;
               }
          }
     }
}

/* Clear boundary connections on the map. */
void clredges(void)
{
     shortest(1,nterrs,0);
     clrpath();
     shortest(1,(nterrs/2),0);
     clrpath();
     shortest((nterrs/2),1,0);
     clrpath();
     shortest(nterrs,1,0);
     clrpath();
}

/* Clear the route search state. */
void clrpath(void)
{
     if (pthlen <= 40) {
          for (i=0 ; i < pthlen ; i++) {
               if (pthterr[i] > 0 && pthterr[i] < nterrs+1) {
                    terr=ptrblok(terrblk,pthterr[i]);
                    if (pthterr[i] < nterrs-10 && pthterr[i] > 10 && pthterr[i] != nterrs/2) {
                         strcpy(terr->name,"Knifes Edge");
                    }
                    if (terr->troops) {
                         terr->troops=0L;
                         telloser(terr->owner,"There will be NO troops deployed on the `Knifes Edge'.");
                    }
                    if (terr->traps) {
                         terr->traps=0;
                         telloser(terr->trapper,"There will be NO traps deployed on the `Knifes Edge'.");
                    }
                    terr->owner=0;
                    terr->bodies=0L;
               }
          }
     }
}

/* Notify the defeated player. */
void telloser(int who,char *text)
{
     int plyno;  /* player number */
     int allyno;  /* alliance number */

     if (who >= 1000) {
          allyno=who;
          allyno=allyno-1000;
          ally=ptrblok(allyblk,allyno);
          strcpy(owner,ally->name);
          for (plyno=1 ; nplays > plyno ; plyno++) {
               play=ptrblok(playblk,plyno);
               if (play->alliance == allyno) {
                    sendmsg(play->name,"The Void",text);
               }
          }
     }
     else {
          play=ptrblok(playblk,who);
          sendmsg(play->name,"The Void",text);
     }
}

/* Print a single entry in the standings. */
void scorelin(void)
{
     int place;  /* position in the list */

     if (vdaptr->sel < (nplays-1)) {
          if (plysort[vdaptr->sel] >= nplays || plysort[vdaptr->sel] <= 0) {
               vdaptr->sel++;
               return;
          }
          play=ptrblok(playblk,plysort[vdaptr->sel]);
          bignum(play->exper);
          if (play->name[0] != 0) {
               place=vdaptr->sel;
               place++;
               sprintf(tmp,"%s %s",aligns[play->alignlv],ranks[play->rank]);
               if (play->align > -1L) {
                    prfmsg(HIFMT,place,play->name,tmp,who);
               }
               else {
                    prfmsg(HIFMT2,place,play->name,tmp,who);
               }
               outprf(usrnum);
          }
          btuinj(usrnum,240);
     }
     else {
          usrptr->substt=vdaptr->retst;
          vdaptr->sel=nplays;
          if (usrptr->substt == INF1) {
               prfmsg(HITAIL);
               prf("[Press a key]");
               usrptr->substt=STATS5;
               outprf(usrnum);
          }
          else {
               prfmsg(HITAIL);
               prompt();
          }
     }
     vdaptr->sel++;
}
