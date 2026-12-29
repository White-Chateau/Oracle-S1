#ifndef ORACLE_S1_CORE_H
#define ORACLE_S1_CORE_H

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <string.h>

#ifdef __cplusplus
extern "C" {
#endif

#ifndef FS
#define FS 48000u
#endif

#ifndef NTRK
#define NTRK 16u
#endif

#ifndef NLANE
#define NLANE 8u
#endif

/* Do NOT #define MO_ALL — seq.c declares MO_KEYS, MO_CLOCK, MO_ALL, MO_OFF in an enum */

#ifndef P_MUTE
#define P_MUTE 0u
#endif

#ifndef P_CSTR
#define P_CSTR 1u
#endif

#ifndef P_AMODE
#define P_AMODE 2u
#endif

#ifndef P_SCALE
#define P_SCALE 3u
#endif

#ifndef P_ROOT
#define P_ROOT 4u
#endif

#ifndef P_QUANT
#define P_QUANT 5u
#endif

#ifndef P_CHRD
#define P_CHRD 6u
#endif

#ifndef P_CVOI
#define P_CVOI 7u
#endif

#ifndef P_VOICE
#define P_VOICE 8u
#endif

#ifndef P_AHOLD
#define P_AHOLD 9u
#endif

#ifndef P_COUNT
#define P_COUNT 64u
#endif

#ifndef G_CLOCK
#define G_CLOCK 0u
#endif

#ifndef G_STRN
#define G_STRN 1u
#endif

#ifndef G_DJF
#define G_DJF 2u
#endif

#ifndef MOT_DJF
#define MOT_DJF 0u
#endif

enum {
    QN_OFF = 0,
    QN_SNAP = 1,
    QN_SEQ = 2
};

enum {
    CD_OFF = 0,
    CD_POW = 1
};

enum {
    V_MONO = 0,
    V_POLY = 1
};

typedef struct oracle_track_stub track_t;

typedef struct oracle_engine_stub {
    const char *name;
    uint8_t oneshot;
    int (*keys)(const track_t *t, int k);
} engine_t;

struct oracle_track_stub {
    uint8_t eng_req;
    uint8_t engine;
    uint8_t note;
    uint8_t velocity;
    uint8_t channel;
    int32_t p[256];
    int32_t pfx_pit;
    int32_t pfx_rpit;
    uint32_t arp_phys;
    uint32_t nheld;
    uint8_t held[16];
    uint32_t arp_pos;
    uint32_t arp_idx;
};

typedef struct oracle_song_stub {
    int32_t g[32];
    uint32_t rec;
    int playing;
    int octave;
} oracle_song_stub_t;

typedef struct oracle_chain_stub {
    uint8_t running;
} oracle_chain_stub_t;

typedef struct oracle_param_desc_stub {
    const char *name;
} oracle_param_desc_stub_t;

/* Globals expected by seq.c / motion.c */
extern track_t trk[NTRK];
extern const engine_t ENG_DRUM;
extern const engine_t *const ENGINES[];
extern oracle_song_stub_t song;
extern uint32_t trk_live;
extern uint32_t trk_hush;
extern uint8_t perf_m[8];
extern oracle_chain_stub_t chain;
extern oracle_param_desc_stub_t GP[32];

static const uint16_t SCALE_MASK[] = {
    0x0FFFu, /* Chromatic */
    0x0AB5u, /* Major */
    0x05ADu  /* Minor */
};

static const int32_t PM_TRN[8] = { 0 };

static inline uint32_t eng_idx(uint8_t eng_req) {
    (void)eng_req;
    return 0u;
}

static inline int32_t clamp(int32_t v, int32_t lo, int32_t hi) {
    if (v < lo) return lo;
    if (v > hi) return hi;
    return v;
}

static inline void midi_out_event(uint32_t msg) { (void)msg; }
static inline int drum_muted(uint8_t note) { (void)note; return 0; }
static inline int pfx_holds(const track_t *t) { (void)t; return 0; }
static inline void trk_note_on(track_t *t, uint8_t note, uint8_t vel) { (void)t; (void)note; (void)vel; }
static inline void trk_note_off(track_t *t, uint8_t note) { (void)t; (void)note; }
static inline uint32_t beat_samples(void) { return 24000u; }

static inline const oracle_param_desc_stub_t *param_desc_of(uint32_t eng, uint32_t id) {
    (void)eng;
    (void)id;
    return &GP[0];
}

typedef struct {
    uint8_t note;
    uint8_t velocity;
    uint8_t channel;
} oracle_midi_event_t;

void seq_init(void);
void seq_tick(uint32_t frame_pos, double bpm);
void gen_roll_pattern(uint8_t genre, uint32_t seed, uint8_t density);
void drum_smp_trigger(uint8_t lane, uint8_t velocity, int8_t pitch_semi);

#ifdef __cplusplus
}
#endif

#endif /* ORACLE_S1_CORE_H */
