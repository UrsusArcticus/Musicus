#pragma once

#include <functional>
#include <JuceHeader.h>

namespace musicus {

class TextDialog : public juce::Component {
public:
    TextDialog();

    void setDescription(const juce::String& description);
    juce::String getDescription() const;
    void setText(const juce::String& text);
    juce::String getText() const;
    void setOkHandler(std::function<void(const juce::String&)> handler);
    void setCancelHandler(std::function<void()> handler);
    void resized() override;

private:
    juce::Label descriptionLabel;
    juce::TextEditor textEditor;
    juce::TextButton okButton{"OK"};
    juce::TextButton cancelButton{"Cancel"};
    std::function<void(const juce::String&)> okHandler;
    std::function<void()> cancelHandler;

    void accept();
    void cancel();
};

}
