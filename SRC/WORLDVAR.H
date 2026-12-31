/* WORLDVAR.H: variables of OCWORLD.C */

extern char *scrptr;  /* screen buffer cursor */
extern char *strptr;  /* string field address */
extern struct alliance edally;  /* working alliance record */
extern struct castle edcast;  /* working castle record */
extern struct player edplay;  /* working player record */
extern struct army edarmy;  /* working army record */
extern struct village edvill;  /* working village record */
extern char numtown[50];  /* numtown text */
extern struct terr edterr;  /* territory under edit */
extern struct critter edcrit;  /* creature under edit */
extern int fldtyp;  /* field data type */
extern int fldcol;  /* field column */
extern int fldrow;  /* field row */
extern int fldmin;  /* field lower bound */
extern int fldmax;  /* field upper bound */
extern char townlin[1000];  /* townlin text */
extern BTVINT *iptr;  /* integer field address */
extern char *cptr;  /* character pointer */
extern long *lptr;  /* long integer field address */
extern char *chrptr;  /* character field address */
extern int pthdepth;  /* current route depth */
extern int pthterr[25];  /* pthterr table */
extern int pthmax;  /* route search limit */
extern int pthexit[25];  /* pthexit table */
extern int pthlen;  /* route length */
extern char *scr2;  /* second screen buffer */
extern char *scr1;  /* first screen buffer */
extern int boxcol;  /* box column */
extern int boxrow;  /* box row */
extern FILE *townfp;  /* open town file */
extern int townopen;  /* town file open flag */
extern int townpfx;  /* town name prefix */
extern int boxpos[9][2];  /* boxpos table */
extern int scrsiz;  /* screen size in bytes */
extern char syllab[50];  /* syllab text */
extern struct field critfld[9];  /* critfld table */
extern struct field terrfld[21];  /* terrfld table */
extern struct field villfld[23];  /* villfld table */
extern struct field armyfld[17];  /* armyfld table */
extern struct field playfld[18];  /* playfld table */
extern struct field castfld[21];  /* castfld table */
extern struct field allyfld[8];  /* allyfld table */
extern struct field confld[13];  /* confld table */
extern int notok;  /* validation failure */
extern int nms5;  /* line count for dialogue file 5 */
extern int nms4;  /* line count for dialogue file 4 */
extern int nms3;  /* line count for dialogue file 3 */
extern int nms2;  /* line count for dialogue file 2 */
extern int nms1;  /* line count for dialogue file 1 */
