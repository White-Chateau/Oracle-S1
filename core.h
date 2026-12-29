#ifndef ORACLE_S1_CORE_H
#define ORACLE_S1_CORE_H

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Minimal hardware/UI stubs for Oracle S1 (no FM-1 hardware or synth engines) */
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
