#include "PluginEditor.h"

TwoStarStripAudioProcessorEditor::TwoStarStripAudioProcessorEditor (TwoStarStripAudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p)
{
    struct ParamMeta { const char* id; const char* title; };
    const std::array<ParamMeta, numControls> metadata {{
        { "preampDrive", "Drive" },
        { "tapeAsymmetry", "Warmth" },
        { "compSquash", "Glue" },
        { "tapeHiss", "Tape Air" },
        { "wowDepth", "Wobble" },
        { "wowRate", "Speed" },
        { "flutterDepth", "Flutter" },
        { "chorusDepth", "Chorus" },
        { "subDoubler", "Sub Body" },
        { "hpFreq", "Low Cut" },
        { "cutoff", "Tone" },
        { "resonance", "Focus Q" },
        { "cabTone", "Cab Air" },
        { "delayTime", "Echo Time" },
        { "delayFeedback", "Repeats" },
        { "delayDrift", "Drift" },
        { "delaySpread", "Stereo Split" },
        { "delayTone", "Echo Dark" },
        { "delayMix", "Echo Mix" },
        { "roomSpace", "RoomTone" },
        { "reverbSize", "Plate Size" },
        { "reverbMix", "Reverb" },
        { "dryWetMix", "Mix" },
        { "masterGain", "Volume" }
    }};

    for (size_t i = 0; i < numControls; ++i)
    {
        auto& ctrl = controls[i];
        ctrl.slider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
        ctrl.slider.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 64, 18);
        ctrl.slider.setColour (juce::Slider::rotarySliderFillColourId, juce::Colour (0xffd96b27));
        ctrl.slider.setColour (juce::Slider::thumbColourId, juce::Colour (0xffd96b27));
        ctrl.slider.setColour (juce::Slider::textBoxTextColourId, juce::Colour (0xfff1ece1));
        ctrl.slider.setColour (juce::Slider::textBoxOutlineColourId, juce::Colours::transparentBlack);
        addAndMakeVisible (ctrl.slider);

        ctrl.label.setText (metadata[i].title, juce::dontSendNotification);
        ctrl.label.setJustificationType (juce::Justification::centred);
        ctrl.label.setColour (juce::Label::textColourId, juce::Colour (0xfff1ece1));
        ctrl.label.setFont (juce::FontOptions (12.0f, juce::Font::bold));
        addAndMakeVisible (ctrl.label);

        ctrl.attachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (
            audioProcessor.apvts, metadata[i].id, ctrl.slider);
    }

    setSize (900, 600);
}

TwoStarStripAudioProcessorEditor::~TwoStarStripAudioProcessorEditor() = default;

void TwoStarStripAudioProcessorEditor::paint (juce::Graphics& g)
{
    g.fillAll (juce::Colour (0xff212a34));

    g.setColour (juce::Colour (0xff1a222b));
    g.fillRect (0, 0, getWidth(), 58);

    g.setColour (juce::Colour (0xfff1ece1));
    g.setFont (juce::FontOptions (20.0f, juce::Font::bold));
    g.drawText ("Two Star Strip", 24, 10, 360, 24, juce::Justification::centredLeft);

    g.setColour (juce::Colour (0xfff1ece1).withAlpha (0.65f));
    g.setFont (juce::FontOptions (12.0f));
    g.drawText ("Dreamline Audio  |  Analog Console & Random Delay Effect  |  v1.0.0",
                24, 34, 520, 16, juce::Justification::centredLeft);
}

void TwoStarStripAudioProcessorEditor::resized()
{
    auto area = getLocalBounds().withTrimmedTop (74).reduced (20);
    const int cols = 6;
    const int rows = 4;
    const int cellW = area.getWidth() / cols;
    const int cellH = area.getHeight() / rows;

    for (size_t i = 0; i < numControls; ++i)
    {
        const int r = static_cast<int> (i) / cols;
        const int c = static_cast<int> (i) % cols;
        auto cell = juce::Rectangle<int> (area.getX() + c * cellW, area.getY() + r * cellH, cellW, cellH).reduced (6);
        controls[i].label.setBounds (cell.removeFromTop (20));
        controls[i].slider.setBounds (cell);
    }
}
