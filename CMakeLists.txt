
White-Chateau
Oracle-S1
Repository navigation
Code
Issues
Pull requests
Actions
Test Build Oracle S1
Test Build Oracle S1 #8
Annotations
1 error and 1 warning
build
failed 6 minutes ago in 43s
1s
0s
18s
17s
5s
1s
Run cmake --build build -j2
[  4%] Building CXX object CMakeFiles/oracle_s1.dir/src/oracle_s1.cpp.o
[  8%] Building C object CMakeFiles/oracle_s1.dir/src/seq.c.o
/home/runner/work/Oracle-S1/Oracle-S1/src/seq.c: In function ‘drum_track’:
/home/runner/work/Oracle-S1/Oracle-S1/src/seq.c:53:50: error: ‘ENGINES’ undeclared (first use in this function); did you mean ‘NENGINES’?
   53 | static int drum_track(const track_t *t) { return ENGINES[eng_idx(t->eng_req)] == &ENG_DRUM; }
      |                                                  ^~~~~~~
      |                                                  NENGINES
/home/runner/work/Oracle-S1/Oracle-S1/src/seq.c:53:50: note: each undeclared identifier is reported only once for each function it appears in
/home/runner/work/Oracle-S1/Oracle-S1/src/seq.c:53:58: error: implicit declaration of function ‘eng_idx’ [-Wimplicit-function-declaration]
   53 | static int drum_track(const track_t *t) { return ENGINES[eng_idx(t->eng_req)] == &ENG_DRUM; }
      |                                                          ^~~~~~~
/home/runner/work/Oracle-S1/Oracle-S1/src/seq.c:53:83: error: ‘ENG_DRUM’ undeclared (first use in this function); did you mean ‘ENGI_DRUM’?
   53 | static int drum_track(const track_t *t) { return ENGINES[eng_idx(t->eng_req)] == &ENG_DRUM; }
      |                                                                                   ^~~~~~~~
      |                                                                                   ENGI_DRUM
/home/runner/work/Oracle-S1/Oracle-S1/src/seq.c: In function ‘mo_send’:
/home/runner/work/Oracle-S1/Oracle-S1/src/seq.c:67:5: error: implicit declaration of function ‘midi_out_event’ [-Wimplicit-function-declaration]
   67 |     midi_out_event((st >> 4) | st << 8 | d1 << 16 | d2 << 24);
      |     ^~~~~~~~~~~~~~
/home/runner/work/Oracle-S1/Oracle-S1/src/seq.c: In function ‘mo_plays’:
/home/runner/work/Oracle-S1/Oracle-S1/src/seq.c:71:27: error: ‘trk_live’ undeclared (first use in this function)
   71 |     return trk_index(t) < trk_live && !t->p[P_MUTE] && !((trk_hush >> trk_index(t)) & 1u) &&
      |                           ^~~~~~~~
/home/runner/work/Oracle-S1/Oracle-S1/src/seq.c:71:59: error: ‘trk_hush’ undeclared (first use in this function)
   71 |     return trk_index(t) < trk_live && !t->p[P_MUTE] && !((trk_hush >> trk_index(t)) & 1u) &&
      |                                                           ^~~~~~~~
/home/runner/work/Oracle-S1/Oracle-S1/src/seq.c:72:40: error: implicit declaration of function ‘drum_muted’ [-Wimplicit-function-declaration]
   72 |            !(t->engine == ENGI_DRUM && drum_muted(note));
      |                                        ^~~~~~~~~~
/home/runner/work/Oracle-S1/Oracle-S1/src/seq.c: In function ‘seq_note_on’:
/home/runner/work/Oracle-S1/Oracle-S1/src/seq.c:78:103: error: implicit declaration of function ‘pfx_holds’ [-Wimplicit-function-declaration]
   78 |     uint32_t i = trk_index(t) % NTRK, send = mo_lvl == MO_ALL && note < 128u && mo_plays(t, note) && !pfx_holds(t);
      |                                                                                                       ^~~~~~~~~
/home/runner/work/Oracle-S1/Oracle-S1/src/seq.c:79:5: error: implicit declaration of function ‘trk_note_on’; did you mean ‘seq_note_on’? [-Wimplicit-function-declaration]
   79 |     trk_note_on(t, note, vel);
      |     ^~~~~~~~~~~
      |     seq_note_on
/home/runner/work/Oracle-S1/Oracle-S1/src/seq.c:81:32: error: implicit declaration of function ‘clamp’ [-Wimplicit-function-declaration]
   81 |         uint32_t x = (uint32_t)clamp((int32_t)note + (t->pfx_pit + t->pfx_rpit) / 16, 0, 127);
      |                                ^~~~~
/home/runner/work/Oracle-S1/Oracle-S1/src/seq.c: In function ‘seq_note_off’:
/home/runner/work/Oracle-S1/Oracle-S1/src/seq.c:95:5: error: implicit declaration of function ‘trk_note_off’; did you mean ‘seq_note_off’? [-Wimplicit-function-declaration]
   95 |     trk_note_off(t, note);
      |     ^~~~~~~~~~~~
      |     seq_note_off
/home/runner/work/Oracle-S1/Oracle-S1/src/seq.c: In function ‘mo_block’:
/home/runner/work/Oracle-S1/Oracle-S1/src/seq.c:126:24: error: implicit declaration of function ‘beat_samples’ [-Wimplicit-function-declaration]
  126 |         uint32_t len = beat_samples() / 24u;
      |                        ^~~~~~~~~~~~
/home/runner/work/Oracle-S1/Oracle-S1/src/seq.c: In function ‘pm_trn’:
/home/runner/work/Oracle-S1/Oracle-S1/src/seq.c:184:40: error: ‘perf_m’ undeclared (first use in this function)
  184 | static uint32_t pm_trn(void) { return (perf_m[1] + 2u) / 3u; }
      |                                        ^~~~~~
/home/runner/work/Oracle-S1/Oracle-S1/src/seq.c: In function ‘kb_map’:
/home/runner/work/Oracle-S1/Oracle-S1/src/seq.c:197:25: error: ‘ENGINES’ undeclared (first use in this function); did you mean ‘NENGINES’?
  197 |     const engine_t *e = ENGINES[eng_idx(t->eng_req)];   /* (the engine it switches to) */
      |                         ^~~~~~~
      |                         NENGINES
/home/runner/work/Oracle-S1/Oracle-S1/src/seq.c: In function ‘chord_build’:
/home/runner/work/Oracle-S1/Oracle-S1/src/seq.c:263:25: error: ‘ENGINES’ undeclared (first use in this function); did you mean ‘NENGINES’?
  263 |     const engine_t *e = ENGINES[eng_idx(t->eng_req)];
      |                         ^~~~~~~
      |                         NENGINES
/home/runner/work/Oracle-S1/Oracle-S1/src/seq.c: In function ‘chord_gap’:
/home/runner/work/Oracle-S1/Oracle-S1/src/seq.c:339:95: error: ‘FS’ undeclared (first use in this function); did you mean ‘FX’?
  339 | static uint32_t chord_gap(const track_t *t) { return (uint32_t)clamp(t->p[P_CSTR], 0, 127) * (FS / 2000u); }   /* (~0.5 ms a step) */
      |                                                                                               ^~
      |                                                                                               FX
/home/runner/work/Oracle-S1/Oracle-S1/src/seq.c: In function ‘rec_on’:
/home/runner/work/Oracle-S1/Oracle-S1/src/seq.c:374:100: error: ‘chain’ undeclared (first use in this function)
  374 | static int rec_on(const track_t *t) { return ((song.rec >> trk_index(t)) & 1u) && song.playing && !chain.running; }
      |                                                                                                    ^~~~~
/home/runner/work/Oracle-S1/Oracle-S1/src/seq.c: In function ‘pfx_rec_ok’:
/home/runner/work/Oracle-S1/Oracle-S1/src/seq.c:375:67: error: ‘chain’ undeclared (first use in this function)
  375 | static int pfx_rec_ok(void) { return song.rec && song.playing && !chain.running; }   /* (pfx.c: the punch-in lane) */
      |                                                                   ^~~~~
In file included from /home/runner/work/Oracle-S1/Oracle-S1/src/seq.c:377:
/home/runner/work/Oracle-S1/Oracle-S1/src/motion.c: In function ‘motion_desc’:
/home/runner/work/Oracle-S1/Oracle-S1/src/motion.c:52:29: error: ‘GP’ undeclared (first use in this function)
   52 |     return id == MOT_DJF ? &GP[G_DJF] : param_desc_of(eng_idx(t->eng_req), id);
      |                             ^~
/home/runner/work/Oracle-S1/Oracle-S1/src/motion.c:52:41: error: implicit declaration of function ‘param_desc_of’ [-Wimplicit-function-declaration]
   52 |     return id == MOT_DJF ? &GP[G_DJF] : param_desc_of(eng_idx(t->eng_req), id);
      |                                         ^~~~~~~~~~~~~
/home/runner/work/Oracle-S1/Oracle-S1/src/motion.c: In function ‘motion_mask’:
/home/runner/work/Oracle-S1/Oracle-S1/src/motion.c:127:5: error: implicit declaration of function ‘memset’ [-Wimplicit-function-declaration]
  127 |     memset(m, 0, ((P_COUNT + 31u) / 32u) * sizeof m[0]);
      |     ^~~~~~
/home/runner/work/Oracle-S1/Oracle-S1/src/motion.c:1:1: note: include ‘<string.h>’ or provide a declaration of ‘memset’
  +++ |+#include <string.h>
    1 | /* SPDX-License-Identifier: GPL-3.0-only
/home/runner/work/Oracle-S1/Oracle-S1/src/motion.c:127:5: warning: incompatible implicit declaration of built-in function ‘memset’ [-Wbuiltin-declaration-mismatch]
  127 |     memset(m, 0, ((P_COUNT + 31u) / 32u) * sizeof m[0]);
      |     ^~~~~~
/home/runner/work/Oracle-S1/Oracle-S1/src/motion.c:127:5: note: include ‘<string.h>’ or provide a declaration of ‘memset’
/home/runner/work/Oracle-S1/Oracle-S1/src/motion.c: In function ‘motion_restore’:
/home/runner/work/Oracle-S1/Oracle-S1/src/motion.c:150:5: warning: incompatible implicit declaration of built-in function ‘memset’ [-Wbuiltin-declaration-mismatch]
  150 |     memset(motion_active[k], 0, sizeof motion_active[k]);
      |     ^~~~~~
/home/runner/work/Oracle-S1/Oracle-S1/src/motion.c:150:5: note: include ‘<string.h>’ or provide a declaration of ‘memset’
/home/runner/work/Oracle-S1/Oracle-S1/src/motion.c: In function ‘motion_rebase’:
/home/runner/work/Oracle-S1/Oracle-S1/src/motion.c:158:5: error: implicit declaration of function ‘memcpy’ [-Wimplicit-function-declaration]
  158 |     memcpy(motion_base[k], t->p, sizeof t->p);
      |     ^~~~~~
/home/runner/work/Oracle-S1/Oracle-S1/src/motion.c:158:5: note: include ‘<string.h>’ or provide a declaration of ‘memcpy’
/home/runner/work/Oracle-S1/Oracle-S1/src/motion.c:158:5: warning: incompatible implicit declaration of built-in function ‘memcpy’ [-Wbuiltin-declaration-mismatch]
/home/runner/work/Oracle-S1/Oracle-S1/src/motion.c:158:5: note: include ‘<string.h>’ or provide a declaration of ‘memcpy’
/home/runner/work/Oracle-S1/Oracle-S1/src/motion.c: In function ‘motion_begin’:
/home/runner/work/Oracle-S1/Oracle-S1/src/motion.c:167:9: warning: incompatible implicit declaration of built-in function ‘memcpy’ [-Wbuiltin-declaration-mismatch]
  167 |         memcpy(motion_base[k], trk[k].p, sizeof trk[k].p);
      |         ^~~~~~
