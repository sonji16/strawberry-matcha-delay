#pragma once
#include <JuceHeader.h>

/*
  ==============================================================================

    DelayLookAndFeel.h
    Custom LookAndFeel for the 177 Delay plugin.

    Drop this header into your project and in PluginEditor.h:
      - #include "DelayLookAndFeel.h"
      - Add a member:  DelayLookAndFeel laf;
      - In the editor constructor, call setLookAndFeel (&laf);
      - In the editor destructor, call setLookAndFeel (nullptr);

  ==============================================================================
*/

class DelayLookAndFeel : public juce::LookAndFeel_V4
{
public:
    //==========================================================================
    // Colours
    static constexpr uint32_t colBackground  = 0xff838f58;  // olive green  — plugin panel
    static constexpr uint32_t colSurface     = 0xff6F4E37;  // brown        — knob body
    static constexpr uint32_t colBorder      = 0xff4a3020;  // dark brown   — knob rim
    static constexpr uint32_t colPink        = 0xffF6B0BB;  // pink         — arc / dot / text
    static constexpr uint32_t colPinkDim     = 0x88F6B0BB;  // pink 53%     — highlight / selection
    static constexpr uint32_t colTextPrimary = 0xff2a2e1a;  // dark olive   — labels
    static constexpr uint32_t colTextMuted   = 0xff2a2e1a;  // dark olive   — secondary labels
    static constexpr uint32_t colHighlight   = 0x18ffffff;  // white glint  — inner knob glint

    DelayLookAndFeel()
    {
        // Window background
        setColour (juce::ResizableWindow::backgroundColourId,
                   juce::Colour (colBackground));

        // Slider thumb / track
        setColour (juce::Slider::thumbColourId,
                   juce::Colour (colPink));
        setColour (juce::Slider::rotarySliderFillColourId,
                   juce::Colour (colPink));
        setColour (juce::Slider::rotarySliderOutlineColourId,
                   juce::Colour (0xff5a6640));  // muted olive — track bg arc
        setColour (juce::Slider::textBoxTextColourId,
                   juce::Colour (colPink));
        setColour (juce::Slider::textBoxBackgroundColourId,
                   juce::Colour (0xff3e2b1a));  // dark brown  — value readout bg
        setColour (juce::Slider::textBoxOutlineColourId,
                   juce::Colour (0xff4a3020));  // dark brown  — value readout border
        setColour (juce::Slider::textBoxHighlightColourId,
                   juce::Colour (colPinkDim));

        // Labels
        setColour (juce::Label::textColourId,
                   juce::Colour (colTextMuted));
    }

    //==========================================================================
    // Rotary knob
    void drawRotarySlider (juce::Graphics& g,
                           int x, int y, int width, int height,
                           float sliderPosProportional,
                           float rotaryStartAngle,
                           float rotaryEndAngle,
                           juce::Slider& /*slider*/) override
    {
        const float cx     = x + width  * 0.5f;
        const float cy     = y + height * 0.5f;
        const float radius = juce::jmin (width, height) * 0.5f - 4.0f;

        // --- Track arc (muted olive background arc) ---
        {
            juce::Path trackArc;
            trackArc.addCentredArc (cx, cy, radius, radius, 0.0f,
                                    rotaryStartAngle, rotaryEndAngle, true);
            g.setColour (juce::Colour (0xff5a6640));
            g.strokePath (trackArc, juce::PathStrokeType (3.0f,
                          juce::PathStrokeType::curved,
                          juce::PathStrokeType::rounded));
        }

        // --- Fill arc (pink, proportional) ---
        {
            const float angle = rotaryStartAngle
                                + sliderPosProportional * (rotaryEndAngle - rotaryStartAngle);
            juce::Path fillArc;
            fillArc.addCentredArc (cx, cy, radius, radius, 0.0f,
                                   rotaryStartAngle, angle, true);
            g.setColour (juce::Colour (colPink));
            g.strokePath (fillArc, juce::PathStrokeType (3.0f,
                          juce::PathStrokeType::curved,
                          juce::PathStrokeType::rounded));
        }

        // --- Knob body (brown) ---
        const float bodyRadius = radius * 0.72f;
        g.setColour (juce::Colour (colSurface));
        g.fillEllipse (cx - bodyRadius, cy - bodyRadius,
                       bodyRadius * 2.0f, bodyRadius * 2.0f);

        g.setColour (juce::Colour (colBorder));
        g.drawEllipse (cx - bodyRadius, cy - bodyRadius,
                       bodyRadius * 2.0f, bodyRadius * 2.0f, 1.0f);

        // --- Inner highlight (top-left glint) ---
        {
            juce::Path glint;
            glint.addCentredArc (cx, cy - bodyRadius * 0.25f,
                                 bodyRadius * 0.45f, bodyRadius * 0.28f,
                                 0.0f,
                                 juce::MathConstants<float>::pi * 1.1f,
                                 juce::MathConstants<float>::pi * 1.9f,
                                 true);
            g.setColour (juce::Colour (colHighlight));
            g.strokePath (glint, juce::PathStrokeType (1.0f));
        }

        // --- Indicator dot (pink) ---
        {
            const float angle = rotaryStartAngle
                                + sliderPosProportional * (rotaryEndAngle - rotaryStartAngle)
                                - juce::MathConstants<float>::halfPi;
            const float dotR   = bodyRadius * 0.82f;
            const float dotCx  = cx + dotR * std::cos (angle);
            const float dotCy  = cy + dotR * std::sin (angle);
            const float dotSz  = 3.0f;

            g.setColour (juce::Colour (colPink));
            g.fillEllipse (dotCx - dotSz, dotCy - dotSz, dotSz * 2.0f, dotSz * 2.0f);
        }
    }

    //==========================================================================
    // Text box inside the slider (value readout)
    juce::Label* createSliderTextBox (juce::Slider& slider) override
    {
        auto* label = LookAndFeel_V4::createSliderTextBox (slider);
        label->setFont (juce::Font (juce::Font::getDefaultMonospacedFontName(), 11.0f, juce::Font::plain));
        label->setJustificationType (juce::Justification::centred);
        return label;
    }

    //==========================================================================
    // Label font
    juce::Font getLabelFont (juce::Label&) override
    {
        return juce::Font (juce::Font::getDefaultSansSerifFontName(), 10.5f, juce::Font::bold);
    }
};
