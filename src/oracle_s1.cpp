// oracle_s1.cpp - Glue wrapper connecting JIANT sequencer logic to MPC Plugin SDK
// License: GPL-3.0

#include <cstdint>
#include <cstring>
#include <string>
#include <vector>
#include <alsa/asoundlib.h>
extern "C" {
#include "core.h"
    track_t trk[NTRK] = {};
    const engine_t ENG_DRUM = { "DRUM" };
    const engine_t *const ENGINES[] = { &ENG_DRUM };
}

// JIANT C headers (kept modules only; no FM/synth engines)
extern "C" {
    #include "core.h"
    void seq_init(void);
    void seq_tick(uint32_t frame_pos, double bpm);
    void gen_roll_pattern(uint8_t genre, uint32_t seed, uint8_t density);
    void drum_smp_trigger(uint8_t lane, uint8_t velocity, int8_t pitch_semi);
}


class OracleS1Plugin {
public:
    OracleS1Plugin() : rawmidi_out_(nullptr), current_track_(1), midi_channel_(1), bpm_(120.0), playing_(false) {
        seq_init();
        open_alsa_midi();
    }

    ~OracleS1Plugin() {
        if (rawmidi_out_) {
            snd_rawmidi_close(rawmidi_out_);
            rawmidi_out_ = nullptr;
        }
    }

    // Called when a Q-Link or touchscreen control in ui.json changes
    void set_parameter(const std::string& id, float value) {
        if (id == "track_select")      current_track_ = static_cast<uint8_t>(value);
        else if (id == "midi_channel") midi_channel_  = static_cast<uint8_t>(value);
        else if (id == "gene_genre")   genre_         = static_cast<uint8_t>(value);
        else if (id == "gene_seed")    seed_          = static_cast<uint32_t>(value);
        else if (id == "gene_density") density_       = static_cast<uint8_t>(value);
        else if (id == "gene_trigger" && value > 0.5f) {
            gen_roll_pattern(genre_, seed_, density_);
        }
        else if (id == "gene_dice" && value > 0.5f) {
            seed_ = (seed_ * 1664525u + 1013904223u) % 10000u;
            gen_roll_pattern(genre_, seed_, density_);
        }
        // TODO: Map remaining SEQ, EUCLID, and DRUMS parameters to JIANT structs
    }

    // Forward a melodic note from JIANT directly to ALSA MIDI Out (channels 1-16)
    void send_midi_note_on(uint8_t channel_1_16, uint8_t note, uint8_t velocity) {
        if (!rawmidi_out_) return;
        uint8_t ch = (channel_1_16 > 0 ? channel_1_16 - 1 : 0) & 0x0F;
        uint8_t msg[3] = { static_cast<uint8_t>(0x90 | ch), note, velocity };
        snd_rawmidi_write(rawmidi_out_, msg, 3);
    }

    void send_midi_note_off(uint8_t channel_1_16, uint8_t note) {
        if (!rawmidi_out_) return;
        uint8_t ch = (channel_1_16 > 0 ? channel_1_16 - 1 : 0) & 0x0F;
        uint8_t msg[3] = { static_cast<uint8_t>(0x80 | ch), note, 0 };
        snd_rawmidi_write(rawmidi_out_, msg, 3);
    }

    // Called by MPC host every audio block
    void process(float** out_stereo, uint32_t num_frames, double host_bpm, bool is_playing) {
        bpm_ = host_bpm;
        playing_ = is_playing;

        // Clear stereo drum output buffer
        std::memset(out_stereo[0], 0, num_frames * sizeof(float));
        std::memset(out_stereo[1], 0, num_frames * sizeof(float));

        if (playing_) {
            seq_tick(frame_counter_, bpm_);
            frame_counter_ += num_frames;
        }
    }

private:
    void open_alsa_midi() {
        // Default virtual/hardware MIDI out port on MPC OS (configurable later)
        snd_rawmidi_open(nullptr, &rawmidi_out_, "virtual", SND_RAWMIDI_NONBLOCK);
    }

    snd_rawmidi_t* rawmidi_out_;
    uint8_t  current_track_;
    uint8_t  midi_channel_;
    uint8_t  genre_   = 1;
    uint32_t seed_    = 1;
    uint8_t  density_ = 50;
    double   bpm_;
    bool     playing_;
    uint32_t frame_counter_ = 0;
};
