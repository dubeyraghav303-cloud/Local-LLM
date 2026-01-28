import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import QtQuick.Dialogs // Standard File Picker

ApplicationWindow {
    id: window
    visible: true
    width: 1000
    height: 800
    title: "CodeWriter (Metal GPU)"
    color: "#1E1E1E" // VS Code Dark Theme

    // 1. FILE PICKER (Native macOS Dialog)
    FileDialog {
        id: fileDialog
        title: "Add Context Files"
        currentFolder: StandardPaths.standardLocations(StandardPaths.HomeLocation)[0]
        fileMode: FileDialog.OpenFiles // Allow selecting multiple files
        onAccepted: {
            // Loop through selected files and send to C++
            for (var i = 0; i < selectedFiles.length; i++) {
                backend.addContextFile(selectedFiles[i])
            }
        }
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 20
        spacing: 15

        // 2. CHAT HISTORY
        ListView {
            id: chatView
            Layout.fillWidth: true
            Layout.fillHeight: true
            clip: true
            model: ListModel { id: chatModel }

            delegate: ChatBubble {
                messageText: model.text
                isUser: model.isUser
            }

            // Auto-scroll to bottom
            onCountChanged: positionViewAtEnd()
        }

        // 3. CONTEXT CHIPS (The "Backpack")
        // Only visible if files are attached
        ScrollView {
            Layout.fillWidth: true
            Layout.preferredHeight: backend.attachedFiles.length > 0 ? 40 : 0
            visible: backend.attachedFiles.length > 0
            
            Row {
                spacing: 10
                Repeater {
                    model: backend.attachedFiles
                    delegate: Rectangle {
                        color: "#3A3A3C"
                        height: 30
                        width: fileLabel.implicitWidth + 30
                        radius: 5
                        
                        Row {
                            anchors.centerIn: parent
                            spacing: 5
                            
                            // File Name
                            Text {
                                id: fileLabel
                                text: modelData
                                color: "#E0E0E0"
                                font.pixelSize: 12
                            }
                            
                            // "X" Delete Button
                            Text {
                                text: "✕"
                                color: "#FF453A"
                                font.bold: true
                                MouseArea {
                                    anchors.fill: parent
                                    onClicked: backend.removeContextFile(index)
                                }
                            }
                        }
                    }
                }
            }
        }

        // 4. INPUT AREA
        RowLayout {
            Layout.fillWidth: true
            spacing: 10

            // Paperclip Button
            Button {
                text: "📎"
                Layout.preferredWidth: 40
                onClicked: fileDialog.open()
                
                background: Rectangle {
                    color: parent.down ? "#505050" : "#3A3A3C"
                    radius: 5
                }
                contentItem: Text {
                    text: parent.text
                    color: "white"
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                }
            }

            // Text Box
            ScrollView {
                Layout.fillWidth: true
                Layout.preferredHeight: Math.min(Math.max(inputField.implicitHeight, 40), 150) // Auto-grow

                TextArea {
                    id: inputField
                    placeholderText: "Ask CodeWriter..."
                    color: "white"
                    font.pixelSize: 14
                    wrapMode: Text.Wrap
                    background: Rectangle {
                        color: "#252526"
                        radius: 8
                        border.color: inputField.activeFocus ? "#007AFF" : "#3A3A3C"
                    }
                    
                    // Shift+Enter for new line, Enter to send
                    Keys.onReturnPressed: (event) => {
                        if (event.modifiers & Qt.ShiftModifier) {
                            insert(cursorPosition, "\n")
                        } else {
                            sendButton.clicked()
                        }
                    }
                }
            }

            // Send Button
            Button {
                id: sendButton
                text: "Undefined" // Placeholder
                Layout.preferredWidth: 40
                
                enabled: !backend.isGenerating && inputField.text.trim().length > 0
                
                onClicked: {
                    // Add User Message to Chat
                    chatModel.append({ "text": inputField.text, "isUser": true })
                    
                    // Send to C++
                    backend.sendPrompt(inputField.text)
                    
                    // Clear Input
                    inputField.text = ""
                    
                    // Prepare AI Message placeholder
                    chatModel.append({ "text": "", "isUser": false })
                }
                
                background: Rectangle {
                    color: parent.enabled ? "#007AFF" : "#3A3A3C"
                    radius: 20
                }
                
                // Icon (Up Arrow)
                contentItem: Text {
                    text: "⬆"
                    color: "white"
                    font.bold: true
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                }
            }
        }
    }

    // 5. C++ CONNECTIONS
    Connections {
        target: backend
        
        function onResponseReady(chunk) {
            // Append chunk to the last message (the AI placeholder)
            let lastIdx = chatModel.count - 1
            let currentText = chatModel.get(lastIdx).text
            chatModel.setProperty(lastIdx, "text", currentText + chunk)
        }
        
        function onAttachedFilesChanged() {
            // Force redraw of chips is automatic via property binding
        }
    }
}