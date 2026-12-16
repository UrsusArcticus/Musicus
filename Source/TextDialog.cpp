#include "TextDialog.h"

#include <utility>

namespace musicus {

TextDialog::TextDialog() {
    addAndMakeVisible(descriptionLabel);
    descriptionLabel.setJustificationType(juce::Justification::centredLeft);

    addAndMakeVisible(textEditor);
    textEditor.onReturnKey = [this] { accept(); };
    textEditor.onEscapeKey = [this] { cancel(); };

    addAndMakeVisible(okButton);
    okButton.onClick = [this] { accept(); };
    addAndMakeVisible(cancelButton);
    cancelButton.onClick = [this] { cancel(); };
}

void TextDialog::setDescription(const juce::String& description) {
    descriptionLabel.setText(description, juce::dontSendNotification);
}

juce::String TextDialog::getDescription() const {
    return descriptionLabel.getText();
}

void TextDialog::setText(const juce::String& text) {
    textEditor.setText(text, juce::dontSendNotification);
}

juce::String TextDialog::getText() const {
    return textEditor.getText();
}

void TextDialog::setOkHandler(std::function<void(const juce::String&)> handler) {
    okHandler = std::move(handler);
}

void TextDialog::setCancelHandler(std::function<void()> handler) {
    cancelHandler = std::move(handler);
}

void TextDialog::resized() {
    auto area = getLocalBounds().reduced(12);
    const int buttonHeight = 28;
    const int spacing = 8;

    auto buttons = area.removeFromBottom(buttonHeight);
    cancelButton.setBounds(buttons.removeFromRight(86));
    buttons.removeFromRight(spacing);
    okButton.setBounds(buttons.removeFromRight(86));

    area.removeFromBottom(spacing);
    textEditor.setBounds(area.removeFromBottom(30));
    area.removeFromBottom(spacing);
    descriptionLabel.setBounds(area);
}

void TextDialog::accept() {
    if (okHandler) {
        okHandler(textEditor.getText());
    }
}

void TextDialog::cancel() {
    if (cancelHandler) {
        cancelHandler();
    }
}

}
