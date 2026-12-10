#pragma once

#include "PluginProcessor.h"
#include <array>

class TwoStarStripAudioProcessorEditor : public juce::AudioProcessorEditor
{
public:
    explicit TwoStarStripAudioProcessorEditor (TwoStarStripAudioProcessor&);
    ~TwoStarStripAudioProcessorEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    TwoStarStripAudioProcessor& audioProcessor;

    struct RotaryControl
    {
        juce::Slider slider;
        juce::Label label;
        std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> attachment;
    };

    static constexpr int numControls = 24;
    std::array<RotaryControl, numControls> controls;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (TwoStarStripAudioProcessorEditor)
};
