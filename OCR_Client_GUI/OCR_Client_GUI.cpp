#include "OCR_Client_GUI.h"
#include "httplib.h"
#include <QFileDialog>

OCR_Client_GUI::OCR_Client_GUI(QWidget* parent)
    : QMainWindow(parent)
{
    ui.setupUi(this);
}

OCR_Client_GUI::~OCR_Client_GUI()
{}

void OCR_Client_GUI::on_openButton_clicked()
{
    // Let the user choose an image file from disk.
    QString fileName = QFileDialog::getOpenFileName(
        this,
        tr("Select image"),
        QString(),
        tr("Image Files (*.png *.jpg *.jpeg *.bmp *.tif *.tiff);;All Files (*)")
    );

    if (!fileName.isEmpty()) {
        // Show the selected file path in the input field.
        ui.filePathLineEdit->setText(fileName);

        // Provide short feedback in the status bar.
        ui.statusBar->showMessage(tr("File selected: %1").arg(fileName), 5000);
    }
}

void OCR_Client_GUI::on_extractTextButton_clicked()
{
    // Read the path currently entered or selected in the input field.
    const QString qFilePath = ui.filePathLineEdit->text();
    if (qFilePath.isEmpty()) {
        ui.statusBar->showMessage("Please select a file first.", 5000);
        return;
    }

    // Convert the Qt string into a standard string for the HTTP client.
    const std::string image_path = qFilePath.toStdString();

    // Map the visible language selection to the OCR language code expected by the server.
    std::string language = "deu";
    if (ui.languageComboBox->currentText() == "English") {
        language = "eng";
    }

    // Create a client for the local OCR server.
    httplib::Client cli("http://127.0.0.1:8080");

    // Read the selected image file as raw bytes for the request body.
    auto [size, provider] = httplib::make_file_body(image_path);

    // Pass the OCR language to the server via a custom header.
    httplib::Headers headers = {
        { "X-Language", language }
    };

    // Send the request to the OCR server.
    auto res = cli.Post(
        "/upload",
        headers,
        size,
        provider,
        "application/octet-stream"
    );

    if (!res) {
        // No response at all, e.g. server unreachable.
        ui.extractedTextEdit->setPlainText("Request failed.");
        ui.statusBar->showMessage("Request failed.", 5000);
        return;
    }

    if (res->status != 200) {
        // The server responded, but the OCR request failed.
        ui.extractedTextEdit->setPlainText(QString("Server error: %1").arg(res->status));
        ui.statusBar->showMessage("OCR failed.", 5000);
        return;
    }

    // Show the extracted text returned by the server.
    ui.extractedTextEdit->setPlainText(QString::fromStdString(res->body));
    ui.statusBar->showMessage("Text extracted successfully.", 5000);
}