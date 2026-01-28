import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import CodeWriter 1.0 // Import our C++ Highlighter

Rectangle {
    id: bubble
    
    property string messageText: ""
    property bool isUser: false

    width: parent.width
    height: content.height + 20 
    color: "transparent"

    Rectangle {
        id: bg
        color: isUser ? "#007AFF" : "#252526" 
        radius: 12
        
        anchors.right: isUser ? parent.right : undefined
        anchors.left: isUser ? undefined : parent.left
        anchors.margins: 10
        
        width: Math.min(content.implicitWidth + 30, parent.width * 0.85)
        height: content.implicitHeight + 20

        TextEdit {
            id: content
            anchors.centerIn: parent
            width: parent.width - 20
            
            text: bubble.messageText
            color: "white"
            font.pixelSize: 14
            font.family: isUser ? "System" : "Menlo" 
            
            textFormat: TextEdit.MarkdownText 
            readOnly: true
            selectByMouse: true
            wrapMode: Text.Wrap
            tabStopDistance: 20

            // ------------------------------------------------
            // THE HIGHLIGHTER ATTACHMENT
            // ------------------------------------------------
            SyntaxHighlighter {
                id: highlighter
                textDocument: content.textDocument
            }
        }
    }
}