#pragma once

#include <array>
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_dsp/juce_dsp.h>

class TwoStarStripAudioProcessor : public juce::AudioProcessor
{
public:
    TwoStarStripAudioProcessor();
    ~TwoStarStripAudioProcessor() override = default;

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;

    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return JucePlugin_Name; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 3.0; }

    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram (int) override {}
    const juce::String getProgramName (int) override { return "Default"; }
    void changeProgramName (int, const juce::String&) override {}

    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();
    juce::AudioProcessorValueTreeState apvts { *this, nullptr, "PARAMETERS", createParameterLayout() };

private:
    // 1. Input Conditioning & Cassette Squash
    juce::dsp::StateVariableTPTFilter<float> hpFilter;
    juce::dsp::Compressor<float> cassetteComp;

    // 2. Tape Wow & Flutter Modulated Pitch Line
    juce::dsp::DelayLine<float, juce::dsp::DelayLineInterpolationTypes::Lagrange3rd> wowDelay { 8192 };
    double wowPhase = 0.0;
    double flutterPhase = 0.0;

    // 3. Tone Filter, RoomTone Cab Air, Dimension Chorus, Random Delay, Studio Room, Plate & Limiter
    juce::dsp::StateVariableTPTFilter<float> toneFilter;
    juce::dsp::ProcessorDuplicator<juce::dsp::IIR::Filter<float>, juce::dsp::IIR::Coefficients<float>> cabBodyFilter;
    juce::dsp::ProcessorDuplicator<juce::dsp::IIR::Filter<float>, juce::dsp::IIR::Coefficients<float>> cabPresenceFilter;
    juce::dsp::StateVariableTPTFilter<float> cabAirFilter;

    juce::dsp::Chorus<float> dimensionChorus;
    juce::dsp::DelayLine<float, juce::dsp::DelayLineInterpolationTypes::Linear> tapeEcho { 192000 };
    std::array<float, 2> echoLpState {{ 0.0f, 0.0f }};
    std::array<float, 2> delayWanderTarget {{ 0.0f, 0.0f }};
    std::array<float, 2> delayWanderCurrent {{ 0.0f, 0.0f }};
    int delayHopCounter = 0;

    juce::dsp::DelayLine<float, juce::dsp::DelayLineInterpolationTypes::Linear> roomDelay { 8192 };
    std::array<float, 2> roomLpState {{ 0.0f, 0.0f }};

    juce::dsp::Reverb darkReverb;
    juce::dsp::Limiter<float> outputLimiter;
    juce::dsp::Gain<float> outputGain;

    juce::AudioBuffer<float> dryBuffer;
    juce::Random noiseRng;

    void updateDspParameters();

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (TwoStarStripAudioProcessor)
};
