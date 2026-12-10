#include "PluginProcessor.h"
#include "PluginEditor.h"
#include <cmath>

TwoStarStripAudioProcessor::TwoStarStripAudioProcessor()
    : AudioProcessor (BusesProperties()
        .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
        .withOutput ("Output", juce::AudioChannelSet::stereo(), true))
{
}

juce::AudioProcessorValueTreeState::ParameterLayout TwoStarStripAudioProcessor::createParameterLayout()
{
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> params;

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "preampDrive", 1 },
        "Console Preamp Drive",
        juce::NormalisableRange<float> (0.00f, 24.00f, 0.10f, 1.0f),
        4.20f,
        "dB"
    ));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "tapeAsymmetry", 1 },
        "Harmonic Warmth",
        juce::NormalisableRange<float> (0.00f, 100.00f, 1.00f, 1.0f),
        26.00f,
        "%"
    ));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "compSquash", 1 },
        "Studio Opto Glue",
        juce::NormalisableRange<float> (0.00f, 100.00f, 1.00f, 1.0f),
        36.00f,
        "%"
    ));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "tapeHiss", 1 },
        "Analog Air Floor",
        juce::NormalisableRange<float> (0.00f, 100.00f, 1.00f, 1.0f),
        3.00f,
        "%"
    ));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "wowDepth", 1 },
        "Tape Wow Depth",
        juce::NormalisableRange<float> (0.00f, 100.00f, 1.00f, 1.0f),
        16.00f,
        "%"
    ));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "wowRate", 1 },
        "Wow Speed",
        juce::NormalisableRange<float> (0.15f, 2.50f, 0.05f, 1.0f),
        0.50f,
        "Hz"
    ));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "flutterDepth", 1 },
        "Flutter Shimmer",
        juce::NormalisableRange<float> (0.00f, 100.00f, 1.00f, 1.0f),
        20.00f,
        "%"
    ));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "chorusDepth", 1 },
        "Dimension Chorus",
        juce::NormalisableRange<float> (0.00f, 100.00f, 1.00f, 1.0f),
        46.00f,
        "%"
    ));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "subDoubler", 1 },
        "Clean Sub Body",
        juce::NormalisableRange<float> (0.00f, 100.00f, 1.00f, 1.0f),
        24.00f,
        "%"
    ));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "hpFreq", 1 },
        "High-Pass Tightener",
        juce::NormalisableRange<float> (20.00f, 450.00f, 1.00f, 0.35f),
        86.00f,
        "Hz"
    ));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "cutoff", 1 },
        "Console Top Silk",
        juce::NormalisableRange<float> (350.00f, 18000.00f, 10.00f, 0.35f),
        9600.00f,
        "Hz"
    ));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "resonance", 1 },
        "Console Focus",
        juce::NormalisableRange<float> (0.50f, 9.00f, 0.10f, 1.0f),
        1.00f,
        "Q"
    ));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "cabTone", 1 },
        "RoomTone Cab Air",
        juce::NormalisableRange<float> (0.00f, 100.00f, 1.00f, 1.0f),
        64.00f,
        "%"
    ));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "delayTime", 1 },
        "Analog Delay Time",
        juce::NormalisableRange<float> (45.00f, 850.00f, 1.00f, 1.0f),
        220.00f,
        "ms"
    ));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "delayFeedback", 1 },
        "Echo Feedback",
        juce::NormalisableRange<float> (0.00f, 88.00f, 1.00f, 1.0f),
        34.00f,
        "%"
    ));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "delayDrift", 1 },
        "Random Time Drift",
        juce::NormalisableRange<float> (0.00f, 100.00f, 1.00f, 1.0f),
        26.00f,
        "%"
    ));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "delaySpread", 1 },
        "Stereo L/R Offset",
        juce::NormalisableRange<float> (0.00f, 100.00f, 1.00f, 1.0f),
        48.00f,
        "%"
    ));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "delayTone", 1 },
        "BBD Echo Darkness",
        juce::NormalisableRange<float> (400.00f, 8500.00f, 10.00f, 0.35f),
        3200.00f,
        "Hz"
    ));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "delayMix", 1 },
        "Echo Mix",
        juce::NormalisableRange<float> (0.00f, 100.00f, 1.00f, 1.0f),
        22.00f,
        "%"
    ));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "roomSpace", 1 },
        "Studio Room Reflections",
        juce::NormalisableRange<float> (0.00f, 100.00f, 1.00f, 1.0f),
        49.00f,
        "%"
    ));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "reverbSize", 1 },
        "Plate Size",
        juce::NormalisableRange<float> (10.00f, 100.00f, 1.00f, 1.0f),
        58.00f,
        "%"
    ));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "reverbMix", 1 },
        "Plate Reverb Mix",
        juce::NormalisableRange<float> (0.00f, 100.00f, 1.00f, 1.0f),
        24.00f,
        "%"
    ));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "dryWetMix", 1 },
        "Parallel Blend",
        juce::NormalisableRange<float> (0.00f, 100.00f, 1.00f, 1.0f),
        92.00f,
        "%"
    ));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "masterGain", 1 },
        "Output Trim",
        juce::NormalisableRange<float> (-24.00f, 9.00f, 0.10f, 1.0f),
        -1.00f,
        "dB"
    ));

    return { params.begin(), params.end() };
}

bool TwoStarStripAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::mono()
        && layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
        return false;

    return layouts.getMainOutputChannelSet() == layouts.getMainInputChannelSet();
}

void TwoStarStripAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    juce::dsp::ProcessSpec spec;
    spec.sampleRate = sampleRate;
    spec.maximumBlockSize = static_cast<juce::uint32> (juce::jmax (1, samplesPerBlock));
    spec.numChannels = static_cast<juce::uint32> (juce::jmax (1, getTotalNumOutputChannels()));

    hpFilter.prepare (spec);
    hpFilter.setType (juce::dsp::StateVariableTPTFilterType::highpass);

    cassetteComp.prepare (spec);
    cassetteComp.setAttack (14.0f);
    cassetteComp.setRelease (160.0f);

    wowDelay.prepare (spec);
    wowPhase = 0.0;
    flutterPhase = 0.0;

    toneFilter.prepare (spec);
    toneFilter.setType (juce::dsp::StateVariableTPTFilterType::lowpass);

    cabBodyFilter.prepare (spec);
    cabPresenceFilter.prepare (spec);
    cabAirFilter.prepare (spec);
    cabAirFilter.setType (juce::dsp::StateVariableTPTFilterType::lowpass);

    dimensionChorus.prepare (spec);
    tapeEcho.prepare (spec);
    echoLpState = { 0.0f, 0.0f };
    delayWanderTarget = { 0.0f, 0.0f };
    delayWanderCurrent = { 0.0f, 0.0f };
    delayHopCounter = 0;

    roomDelay.prepare (spec);
    roomLpState = { 0.0f, 0.0f };

    darkReverb.prepare (spec);
    outputLimiter.prepare (spec);
    outputLimiter.setThreshold (-1.0f);
    outputLimiter.setRelease (80.0f);

    outputGain.prepare (spec);
    outputGain.setRampDurationSeconds (0.02);

    // Pre-allocate extra headroom for variable-buffer hosts like FL Studio
    dryBuffer.setSize (static_cast<int> (spec.numChannels), juce::jmax (512, samplesPerBlock * 2));
}

void TwoStarStripAudioProcessor::releaseResources()
{
    wowDelay.reset();
    cabBodyFilter.reset();
    cabPresenceFilter.reset();
    cabAirFilter.reset();
    dimensionChorus.reset();
    tapeEcho.reset();
    roomDelay.reset();
    darkReverb.reset();
}

void TwoStarStripAudioProcessor::updateDspParameters()
{
    const float hpHz        = apvts.getRawParameterValue ("hpFreq")->load();
    const float cutoffHz    = apvts.getRawParameterValue ("cutoff")->load();
    const float resoQ       = apvts.getRawParameterValue ("resonance")->load();
    const float cabNorm     = apvts.getRawParameterValue ("cabTone")->load() * 0.01f;
    const float squashNorm  = apvts.getRawParameterValue ("compSquash")->load() * 0.01f;
    const float chorusNorm  = apvts.getRawParameterValue ("chorusDepth")->load() * 0.01f;
    const float revSize     = apvts.getRawParameterValue ("reverbSize")->load() * 0.01f;
    const float revMix      = apvts.getRawParameterValue ("reverbMix")->load() * 0.01f;
    const float outGainDb   = apvts.getRawParameterValue ("masterGain")->load();
    const double sr         = juce::jmax (44100.0, getSampleRate());

    hpFilter.setCutoffFrequency (hpHz);
    toneFilter.setCutoffFrequency (cutoffHz);
    toneFilter.setResonance (resoQ);

    *cabBodyFilter.state = *juce::dsp::IIR::Coefficients<float>::makePeakFilter (
        sr, 155.0f, 0.85f, juce::Decibels::decibelsToGain (cabNorm * 3.4f));
    *cabPresenceFilter.state = *juce::dsp::IIR::Coefficients<float>::makePeakFilter (
        sr, 2700.0f, 1.05f, juce::Decibels::decibelsToGain (cabNorm * 2.8f));
    cabAirFilter.setCutoffFrequency (18500.0f - cabNorm * 11200.0f);

    cassetteComp.setThreshold (-10.0f - squashNorm * 22.0f);
    cassetteComp.setRatio (1.8f + squashNorm * 8.0f);

    dimensionChorus.setRate (0.68f);
    dimensionChorus.setDepth (chorusNorm * 0.44f);
    dimensionChorus.setMix (chorusNorm * 0.62f);

    juce::dsp::Reverb::Parameters revParams;
    revParams.roomSize = revSize;
    revParams.damping = 0.72f;
    revParams.wetLevel = revMix * 0.85f;
    revParams.dryLevel = 1.0f - (revMix * 0.25f);
    revParams.width = 1.0f;
    darkReverb.setParameters (revParams);

    outputGain.setGainDecibels (outGainDb);
}

void TwoStarStripAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{
    juce::ScopedNoDenormals noDenormals;
    juce::ignoreUnused (midiMessages);
    updateDspParameters();

    const int numChannels = buffer.getNumChannels();
    const int numSamples  = buffer.getNumSamples();
    if (numChannels == 0 || numSamples == 0)
        return;

    const double sr = getSampleRate();

    // Capture dry input safely without reallocation for FL Studio variable buffers
    dryBuffer.setSize (numChannels, numSamples, false, false, true);
    for (int ch = 0; ch < numChannels; ++ch)
        dryBuffer.copyFrom (ch, 0, buffer, ch, 0, numSamples);

    juce::dsp::AudioBlock<float> block (buffer);
    juce::dsp::ProcessContextReplacing<float> context (block);

    // 1. Tight HPF + Cassette Squash Compression
    hpFilter.process (context);
    cassetteComp.process (context);

    // 2. Clean Asymmetric Tascam / Console Drive + Subtle Air + Smooth Sub Body
    const float driveDb   = apvts.getRawParameterValue ("preampDrive")->load();
    const float asymNorm  = apvts.getRawParameterValue ("tapeAsymmetry")->load() * 0.01f;
    const float hissNorm  = apvts.getRawParameterValue ("tapeHiss")->load() * 0.01f;
    const float subNorm   = apvts.getRawParameterValue ("subDoubler")->load() * 0.01f;
    const float driveLin  = juce::Decibels::decibelsToGain (driveDb);
    const float bias      = asymNorm * 0.22f;
    const float dcComp    = std::tanh (bias * driveLin) * 0.92f;
    const float autoComp  = 1.0f / (1.0f + driveDb * 0.068f);

    for (int ch = 0; ch < numChannels; ++ch)
    {
        auto* data = buffer.getWritePointer (ch);
        for (int i = 0; i < numSamples; ++i)
        {
            const float hiss = (noiseRng.nextFloat() * 2.0f - 1.0f) * hissNorm * 0.0018f;
            const float x = data[i] + hiss;
            const float sat = (std::tanh ((x + bias * (1.0f - x * x * 0.25f)) * driveLin) - dcComp) * autoComp;
            const float subBody = std::tanh (sat * 1.15f + (sat * sat - 0.1f) * 0.18f) * (subNorm * 0.22f);
            data[i] = sat + subBody;
        }
    }

    // 3. Tape Wow & Flutter Modulated Pitch Warble
    const float wowDepth     = apvts.getRawParameterValue ("wowDepth")->load() * 0.01f;
    const float wowRate      = apvts.getRawParameterValue ("wowRate")->load();
    const float flutterDepth = apvts.getRawParameterValue ("flutterDepth")->load() * 0.01f;

    if (wowDepth > 0.001f || flutterDepth > 0.001f)
    {
        const double wowInc     = (juce::MathConstants<double>::twoPi * wowRate) / sr;
        const double flutterInc = (juce::MathConstants<double>::twoPi * 4.6) / sr;
        const float baseDelay   = static_cast<float> (0.012 * sr);

        for (int i = 0; i < numSamples; ++i)
        {
            const float modSec = static_cast<float> (
                std::sin (wowPhase) * (wowDepth * 0.0038)
                + std::sin (flutterPhase) * (flutterDepth * 0.0012));
            const float delaySamples = juce::jlimit (1.0f, 8000.0f, baseDelay + modSec * static_cast<float> (sr));

            for (int ch = 0; ch < numChannels; ++ch)
            {
                auto* data = buffer.getWritePointer (ch);
                wowDelay.pushSample (ch, data[i]);
                data[i] = wowDelay.popSample (ch, delaySamples);
            }
            wowPhase = std::fmod (wowPhase + wowInc, juce::MathConstants<double>::twoPi);
            flutterPhase = std::fmod (flutterPhase + flutterInc, juce::MathConstants<double>::twoPi);
        }
    }

    // 4. Console EQ, RoomTone Cab & Mic Air, and Dimension Stereo Chorus
    toneFilter.process (context);
    cabBodyFilter.process (context);
    cabPresenceFilter.process (context);
    cabAirFilter.process (context);
    dimensionChorus.process (context);

    // 5. Random Stereo Analog Delay (Drift + L/R Offset + Dark Feedback Filter)
    const float delayMs     = apvts.getRawParameterValue ("delayTime")->load();
    const float delayFdbk   = apvts.getRawParameterValue ("delayFeedback")->load() * 0.01f;
    const float delayDrift  = apvts.getRawParameterValue ("delayDrift")->load() * 0.01f;
    const float delaySpread = apvts.getRawParameterValue ("delaySpread")->load() * 0.01f;
    const float delayToneHz = apvts.getRawParameterValue ("delayTone")->load();
    const float delayMix    = apvts.getRawParameterValue ("delayMix")->load() * 0.01f;

    if (delayMix > 0.001f)
    {
        const float baseSamples = static_cast<float> ((delayMs * 0.001) * sr);
        const float lpAlpha = juce::jlimit (0.04f, 0.98f, static_cast<float> (1.0 - std::exp (-juce::MathConstants<double>::twoPi * delayToneHz / sr)));
        const int hopInterval = static_cast<int> (sr * 0.25);

        for (int i = 0; i < numSamples; ++i)
        {
            if (++delayHopCounter >= hopInterval)
            {
                delayHopCounter = 0;
                delayWanderTarget[0] = (noiseRng.nextFloat() * 2.0f - 1.0f) * baseSamples * 0.18f * delayDrift;
                delayWanderTarget[1] = (noiseRng.nextFloat() * 2.0f - 1.0f) * baseSamples * 0.20f * delayDrift;
            }

            delayWanderCurrent[0] += (delayWanderTarget[0] - delayWanderCurrent[0]) * 0.0005f;
            delayWanderCurrent[1] += (delayWanderTarget[1] - delayWanderCurrent[1]) * 0.0005f;

            for (int ch = 0; ch < numChannels; ++ch)
            {
                const size_t chIdx = static_cast<size_t> (juce::jmin (ch, 1));
                const float spreadOffset = (chIdx == 1) ? (baseSamples * delaySpread * 0.36f) : 0.0f;
                const float echoSamples = juce::jlimit (1.0f, 190000.0f, baseSamples + spreadOffset + delayWanderCurrent[chIdx]);

                auto* data = buffer.getWritePointer (ch);
                const float dry = data[i];
                const float rawTap = tapeEcho.popSample (ch, echoSamples);
                echoLpState[chIdx] += lpAlpha * (rawTap - echoLpState[chIdx]);
                tapeEcho.pushSample (ch, dry + echoLpState[chIdx] * delayFdbk);
                data[i] = dry * (1.0f - delayMix * 0.14f) + echoLpState[chIdx] * (delayMix * 0.92f);
            }
        }
    }

    // 6. Studio Room Early Reflections (RoomTone AmpSim) + Dark Plate Reverb
    const float roomSpace = apvts.getRawParameterValue ("roomSpace")->load() * 0.01f;
    if (roomSpace > 0.005f)
    {
        const float roomAlpha = juce::jlimit (0.08f, 0.95f, static_cast<float> (1.0 - std::exp (-juce::MathConstants<double>::twoPi * 3700.0 / sr)));
        for (int ch = 0; ch < numChannels; ++ch)
        {
            const size_t chIdx = static_cast<size_t> (juce::jmin (ch, 1));
            const float roomSamples = static_cast<float> (((chIdx == 0) ? 0.0175 : 0.0273) * sr);
            auto* data = buffer.getWritePointer (ch);
            for (int i = 0; i < numSamples; ++i)
            {
                const float dry = data[i];
                roomDelay.pushSample (ch, dry);
                const float tap = roomDelay.popSample (ch, roomSamples);
                roomLpState[chIdx] += roomAlpha * (tap - roomLpState[chIdx]);
                data[i] = dry + roomLpState[chIdx] * (roomSpace * 0.36f);
            }
        }
    }

    darkReverb.process (context);

    // 7. Parallel Dry/Wet Blend + Output Trim + Safety Limiter
    const float wetAmt = apvts.getRawParameterValue ("dryWetMix")->load() * 0.01f;
    const float dryAmt = 1.0f - wetAmt;

    for (int ch = 0; ch < numChannels; ++ch)
    {
        auto* wet = buffer.getWritePointer (ch);
        const auto* dry = dryBuffer.getReadPointer (ch);
        for (int i = 0; i < numSamples; ++i)
            wet[i] = dry[i] * dryAmt + wet[i] * wetAmt;
    }

    outputGain.process (context);
    outputLimiter.process (context);
}

void TwoStarStripAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    auto state = apvts.copyState();
    std::unique_ptr<juce::XmlElement> xml (state.createXml());
    copyXmlToBinary (*xml, destData);
}

void TwoStarStripAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xmlState (getXmlFromBinary (data, sizeInBytes));
    if (xmlState != nullptr && xmlState->hasTagName (apvts.state.getType()))
        apvts.replaceState (juce::ValueTree::fromXml (*xmlState));
}

juce::AudioProcessorEditor* TwoStarStripAudioProcessor::createEditor()
{
    return new TwoStarStripAudioProcessorEditor (*this);
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new TwoStarStripAudioProcessor();
}
