/* Worldgroup 3.x NT compatibility wrappers for MajorBBS 6.2 / WG2 DOS modules. */
#include "gcomm.h"
#include "majorbbs.h"
#include "ocdefs.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Compile-time verification of packed on-disk Btrieve & config record sizes. */
typedef char check_player_size[sizeof(struct player) == 740 ? 1 : -1];
typedef char check_terr_size[sizeof(struct terr) == 80 ? 1 : -1];
typedef char check_village_size[sizeof(struct village) == 180 ? 1 : -1];
typedef char check_castle_size[sizeof(struct castle) == 140 ? 1 : -1];
typedef char check_army_size[sizeof(struct army) == 80 ? 1 : -1];
typedef char check_alliance_size[sizeof(struct alliance) == 80 ? 1 : -1];
typedef char check_critter_size[sizeof(struct critter) == 60 ? 1 : -1];
typedef char check_msgrec_size[sizeof(struct msgrec) == 160 ? 1 : -1];
typedef char check_config_size[sizeof(struct config) == 110 ? 1 : -1];

static char gcr_scratch[4096];
static char nt_vga_buf[4000];

/* Safe 80x25 text-mode screen buffer stub for DOS VGA splash/progress code. */
char *frzseg(void) { return nt_vga_buf; }

/* Btrieve -> DFA wrappers for DOS modules compiled without LAYER.H */
DFAFILE *opnbtv(char *fn, int sz) { return dfaOpen(fn, (USHORT)sz, NULL); }
/* Open a mirrored Btrieve database through the NT DFA layer. */
DFAFILE *omdbtv(char *fn, int sz, int mode) { (void)mode; return dfaOpen(fn, (USHORT)sz, NULL); }
/* Select the DFA block for subsequent Btrieve operations. */
void setbtv(DFAFILE *fp) { dfaSetBlk(fp); }
/* Restore the previously selected DFA block. */
void rstbtv(void) { dfaRstBlk(); }
/* Return the absolute position of the currently selected record. */
long absbtv(void) { return dfaAbs(); }
/* Try to fetch the record at an absolute position using the given key. */
int aabbtv(void *buf, long pos, int key) { return dfaAcqAbs(buf != NULL ? buf : (void *)gcr_scratch, pos, (SHORT)key); }
/* Update the current DFA record from the supplied buffer. */
void updbtv(void *buf) { dfaUpdate(buf); }
/* Insert a new fixed-length record through DFA. */
void insbtv(void *buf) { dfaInsert(buf); }
/* Delete the current record through DFA. */
void delbtv(void) { dfaDelete(); }
/* Close the DFA block that backs an open Btrieve file (NULL-safe). */
void clsbtv(DFAFILE *fp) { if (fp != NULL) dfaClose(fp); }
/* Execute a raw Btrieve step opcode (33=StepLO, 24=StepNX, 35=StepPR, 34=StepHI). */
int stpbtv(void *buf, int op) { return dfaStepLock(buf != NULL ? buf : (void *)gcr_scratch, (USHORT)op, 0); }
/* Position the DFA cursor equal to the key without copying a record. */
int qeqbtv(void *key, int knum) { return dfaQueryEQ(key, (SHORT)knum); }
/* Move to the next indexed record without copying it. */
int qnxbtv(void) { return dfaQueryNX(); }
/* Move to the previous indexed record without copying it. */
int qprbtv(void) { return dfaQueryPR(); }
/* Position the DFA cursor at the low end of the index without copying a record. */
int qlobtv(int knum) { return dfaQueryLO((SHORT)knum); }
/* Position the DFA cursor at the high end of the index without copying a record. */
int qhibtv(int knum) { return dfaQueryHI((SHORT)knum); }
/* Read the current record into the supplied buffer (or scratch buffer if NULL). */
void gcrbtv(void *buf, int knum) { dfaAbsRec(buf != NULL ? buf : (void *)gcr_scratch, (SHORT)knum); }
/* Try to fetch an exact key match into the caller's buffer. */
int acqbtv(void *buf, void *key, int knum) { return dfaAcqEQ(buf != NULL ? buf : (void *)gcr_scratch, key, (SHORT)knum); }
/* Read the record equal to the key into the caller's buffer. */
void geqbtv(void *buf, void *key, int knum) { dfaGetEQ(buf != NULL ? buf : (void *)gcr_scratch, key, (SHORT)knum); }
/* Read the next indexed record into the caller's buffer. */
void gnxbtv(void *buf) { dfaGetNX(buf != NULL ? buf : (void *)gcr_scratch); }
/* Read the previous indexed record into the caller's buffer. */
void gprbtv(void *buf) { dfaGetPR(buf != NULL ? buf : (void *)gcr_scratch); }
/* Read the record at the low end of the index into the caller's buffer. */
void globtv(void *buf, int knum) { dfaGetLO(buf != NULL ? buf : (void *)gcr_scratch, (SHORT)knum); }
/* Read the record at the high end of the index into the caller's buffer. */
void ghibtv(void *buf, int knum) { dfaGetHI(buf != NULL ? buf : (void *)gcr_scratch, (SHORT)knum); }
/* Read the record at or above the key into the caller's buffer. */
void ggebtv(void *buf, void *key, int knum) { dfaGetGE(buf != NULL ? buf : (void *)gcr_scratch, key, (SHORT)knum); }
/* Read the record above the key into the caller's buffer. */
void ggtbtv(void *buf, void *key, int knum) { dfaGetGT(buf != NULL ? buf : (void *)gcr_scratch, key, (SHORT)knum); }
/* Read the record at or below the key into the caller's buffer. */
void glebtv(void *buf, void *key, int knum) { dfaGetLE(buf != NULL ? buf : (void *)gcr_scratch, key, (SHORT)knum); }
/* Read the record below the key into the caller's buffer. */
void gltbtv(void *buf, void *key, int knum) { dfaGetLT(buf != NULL ? buf : (void *)gcr_scratch, key, (SHORT)knum); }
/* Position the DFA cursor at or above the key without copying a record. */
int qgebtv(void *key, int knum) { return dfaQueryGE(key, (SHORT)knum); }
/* Position the DFA cursor above the key without copying a record. */
int qgtbtv(void *key, int knum) { return dfaQueryGT(key, (SHORT)knum); }
/* Position the DFA cursor at or below the key without copying a record. */
int qlebtv(void *key, int knum) { return dfaQueryLE(key, (SHORT)knum); }
/* Position the DFA cursor below the key without copying a record. */
int qltbtv(void *key, int knum) { return dfaQueryLT(key, (SHORT)knum); }
/* Try to read the next indexed record through DFA. */
int anxbtv(void *buf) { return dfaAcqNX(buf != NULL ? buf : (void *)gcr_scratch); }
/* Try to read the previous indexed record through DFA. */
int aprbtv(void *buf) { return dfaAcqPR(buf != NULL ? buf : (void *)gcr_scratch); }
/* Try to read the record at the low end of the index through DFA. */
int alobtv(void *buf, int knum) { return dfaAcqLO(buf != NULL ? buf : (void *)gcr_scratch, (SHORT)knum); }
/* Try to read the record at the high end of the index through DFA. */
int ahibtv(void *buf, int knum) { return dfaAcqHI(buf != NULL ? buf : (void *)gcr_scratch, (SHORT)knum); }
/* Try to read the record at or above the key through DFA. */
int agebtv(void *buf, void *key, int knum) { return dfaAcqGE(buf != NULL ? buf : (void *)gcr_scratch, key, (SHORT)knum); }
/* Try to read the record above the key through DFA. */
int agtbtv(void *buf, void *key, int knum) { return dfaAcqGT(buf != NULL ? buf : (void *)gcr_scratch, key, (SHORT)knum); }
/* Try to read the record at or below the key through DFA. */
int alebtv(void *buf, void *key, int knum) { return dfaAcqLE(buf != NULL ? buf : (void *)gcr_scratch, key, (SHORT)knum); }
/* Try to read the record below the key through DFA. */
int altbtv(void *buf, void *key, int knum) { return dfaAcqLT(buf != NULL ? buf : (void *)gcr_scratch, key, (SHORT)knum); }
/* Update the current record with a variable-length buffer. */
void upvbtv(void *buf, int len) { dfaUpdateV(buf, (USHORT)len); }
/* Insert a variable-length record from the supplied buffer. */
void invbtv(void *buf, int len) { dfaInsertV(buf, (USHORT)len); }
/* Fetch the record at an absolute position through DFA. */
void gabbtv(void *buf, long pos, int key) { dfaGetAbs(buf != NULL ? buf : (void *)gcr_scratch, pos, (SHORT)key); }
/* Read the first physical record in the data file. */
int slobtv(void *buf) { return dfaStepLO(buf != NULL ? buf : (void *)gcr_scratch); }
/* Read the last physical record in the data file. */
int shibtv(void *buf) { return dfaStepHI(buf != NULL ? buf : (void *)gcr_scratch); }
/* Read the next physical record in the data file. */
int snxbtv(void *buf) { return dfaStepNX(buf != NULL ? buf : (void *)gcr_scratch); }
/* Read the previous physical record in the data file. */
int sprbtv(void *buf) { return dfaStepPR(buf != NULL ? buf : (void *)gcr_scratch); }
/* Insert a record for callers using the DOS direct-write entry point. */
void dinsbtv(void *buf) { dfaInsert(buf); }
/* Update a record for callers using the DOS direct-write entry point. */
void dupdbtv(void *buf) { dfaUpdate(buf); }
/* Delete a record for callers using the DOS direct-write entry point. */
void ddelbtv(void) { dfaDelete(); }

#ifdef __cplusplus
}
#endif
