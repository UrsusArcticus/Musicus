#pragma once

#include <functional>
#include <JuceHeader.h>

namespace musicus {

class TextDialog : public juce::Component {
public:
    using FinishedHandler = std::function<void(const juce::String&, bool)>;

    TextDialog();
    static void showDialog(const juce::String& title, const juce::String& description,
                           FinishedHandler finishedHandler);

    void setDescription(const juce::String& description);
    juce::String getDescription() const;
    void setText(const juce::String& text);
    juce::String getText() const;
    void resized() override;

private:
    juce::Label descriptionLabel;
    juce::TextEditor textEditor;
    juce::TextButton okButton{"OK"};
    juce::TextButton cancelButton{"Cancel"};
    FinishedHandler finishedHandler;

    void accept();
    void cancel();
    void finish(bool accepted);
};

}
