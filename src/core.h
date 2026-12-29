
#ifndef ORACLE_S1_CORE_H
#define ORACLE_S1_CORE_H

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

#ifndef NTRK
#define NTRK 16u
#endif

typedef struct {
    uint8_t eng_req;
    uint8_t note;
    uint8_t velocity;
    uint8_t channel;
} track_t;

typedef struct {
    const char *name;
} engine_t;

/* Minimal stubs so seq.c compiles without FM-1 synth engines */
extern track_t trk[NTRK];
extern const engine_t ENG_DRUM;
extern const engine_t *const ENGINES[];

static inline uint32_t eng_idx(uint8_t eng_req) {
    (void)eng_req;
    return 0u;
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
