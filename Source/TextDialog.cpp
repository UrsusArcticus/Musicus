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

void TextDialog::showDialog(const juce::String& title, const juce::String& description,
                            FinishedHandler handler) {
    auto* dialog = new TextDialog();
    dialog->setDescription(description);
    dialog->finishedHandler = std::move(handler);
    dialog->setSize(400, 130);

    juce::DialogWindow::LaunchOptions options;
    options.content = juce::OptionalScopedPointer<juce::Component>(dialog, true);
    options.dialogTitle = title;
    options.dialogBackgroundColour = juce::LookAndFeel::getDefaultLookAndFeel()
        .findColour(juce::ResizableWindow::backgroundColourId);
    options.escapeKeyTriggersCloseButton = true;
    options.resizable = false;
    options.useNativeTitleBar = true;
    options.launchAsync();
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

void TextDialog::resized() {
    auto area = getLocalBounds().reduced(12);
    const int buttonHeight = 28;
    const int spacing = 8;

    auto buttons = area.removeFromBottom(buttonHeight);
    okButton.setBounds(buttons.removeFromRight(86));
    buttons.removeFromRight(spacing);
    cancelButton.setBounds(buttons.removeFromRight(86));

    area.removeFromBottom(spacing);
    textEditor.setBounds(area.removeFromBottom(30));
    area.removeFromBottom(spacing);
    descriptionLabel.setBounds(area);
}

void TextDialog::accept() {
    finish(true);
}

void TextDialog::cancel() {
    finish(false);
}

void TextDialog::finish(bool accepted) {
    auto handler = std::move(finishedHandler);
    const auto text = textEditor.getText();
    if (auto* window = findParentComponentOfClass<juce::DialogWindow>()) {
        window->exitModalState(0);
    }
    if (handler) {
        handler(text, accepted);
    }
}

}
