#include "DaisyDuino.h"

DaisyHardware hw;

static Tone diode_cap_lpf;
static ATone pre_bass_cut;
static ATone pre_diode_couple;
static Tone alias_cut;

// Controls (normalized 0.0 to 1.0)
float drive_param = 0.5f;  // Knob: Drive
float level_param = 0.7f;  // Knob: Level (Volume)

const float maxGain = 200.0f;
const float minGain = 10.0f;
//const float ampPosClip = 2.5f;
//const float ampNegClip = -2.5f;

const float ampPosClip = 4.0f;
const float ampNegClip = -0.5f;

const float fVoltPos = 1.5f; 
const float fVoltNeg = -1.0f; 

inline float hard_clip_diode(float x, float v_pos, float v_neg) {
    if (x > 0.0f) {
        float v = x / v_pos;
        float v4 = v * v * v * v;
        return v_pos * (v / sqrtf(sqrtf(1.0f + v4)));
    } else {
        float v = -x / v_neg;
        float v4 = v * v * v * v;
        return -v_neg * (v / sqrtf(sqrtf(1.0f + v4)));
    }
}

void AudioCallback(float **in, float **out, size_t size) {
    
    float ampGain = minGain + (drive_param * maxGain);

    for (size_t i = 0; i < size; i++) {
        float cleanSig = in[0][i];

        
        cleanSig = alias_cut.Process(cleanSig);

        cleanSig = pre_bass_cut.Process(cleanSig);

        float ampOut = cleanSig * ampGain;

        if(ampOut > ampPosClip) {
            ampOut  = ampPosClip;
        } else if(ampOut < ampNegClip) {
            ampOut  = ampNegClip;
        } 

        float ampOutHPF = pre_diode_couple.Process(ampOut);

        float diodeIn = ampOutHPF * 0.1;
        
        float diodeOut = hard_clip_diode(diodeIn, fVoltPos, fVoltNeg);

        float distOut = diode_cap_lpf.Process(diodeOut);

        // Route mono out to both left and right DAC channels
        out[0][i] = distOut;
        out[1][i] = distOut;
    }
}

void setup() {
    hw = DAISY.init(DAISY_SEED, AUDIO_SR_48K);
    float sample_rate = DAISY.get_samplerate();

    alias_cut.Init(sample_rate);
    float fc = 12000.0f;
    alias_cut.SetFreq(fc);

    pre_bass_cut.Init(sample_rate);
    fc = 700.0f;
    pre_bass_cut.SetFreq(fc);

    pre_diode_couple.Init(sample_rate);
    fc = 10.0f;
    pre_diode_couple.SetFreq(fc);

    diode_cap_lpf.Init(sample_rate);
    fc = 15915.0f; // 10k resistor + 1nF cap cutoff
    diode_cap_lpf.SetFreq(fc);

    DAISY.begin(AudioCallback);
}

void loop() {
    // Read hardware pots here if connected:
    drive_param = analogRead(A1) / 1023.0f;
    level_param = analogRead(A2) / 1023.0f;

    delay(10);
}