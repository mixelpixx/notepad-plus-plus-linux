#include <QApplication>
#include <QCommandLineParser>
#include <QIcon>
#include <QDebug>
#include <QTranslator>
#include <QLocale>
#include <QLibraryInfo>
#include <QSettings>
#include <QStandardPaths>
#include <QDir>
#include <QMap>
#include <QFileInfo>
#include <QLocalServer>
#include <QLocalSocket>
#include <memory>
#include "core/Application.h"

int main(int argc, char *argv[])
{
    qunsetenv("SESSION_MANAGER");

    QApplication app(argc, argv);
    
    // Set application metadata
    QCoreApplication::setOrganizationName("Notepad++");
    QCoreApplication::setApplicationName("Notepad++ Linux");
    QCoreApplication::setApplicationVersion("1.2.0");
    app.setWindowIcon(QIcon(":/images/notepad++linux3_600.png"));
    
    // Load translations
    QTranslator translator;
    QTranslator qtTranslator;
    
    // Check user language preference - use same settings file as ConfigManager
    QString configDir = QStandardPaths::writableLocation(QStandardPaths::AppConfigLocation);
    QString configFile = QDir(configDir).filePath("notepadplusplus.ini");
    QSettings settings(configFile, QSettings::IniFormat);
    QString userLanguage = settings.value("General/Language", "System").toString();
    
    QString language;
    QString locale;
    
    // Determine which language to use
    if (userLanguage == "System") {
        // Use system locale
        locale = QLocale::system().name(); // e.g., "de_DE"
        language = locale.section('_', 0, 0); // e.g., "de"
    } else if (userLanguage == "English") {
        // Use English (no translation needed)
        language = "";
        locale = "en_US";
    } else {
        // Map language names to codes
        QMap<QString, QString> languageMap = {
            {"Deutsch", "de"},
            {"Español", "es"},
            {"Français", "fr"},
            {"中文", "zh"},
            {"日本語", "ja"},
            {"Русский", "ru"}
        };
        language = languageMap.value(userLanguage, "");
        locale = language + "_" + language.toUpper();
    }
    
    // Try to load Qt translations if not English
    if (!language.isEmpty()) {
        if (qtTranslator.load("qt_" + locale,
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
            QLibraryInfo::path(QLibraryInfo::TranslationsPath)
#else
            QLibraryInfo::location(QLibraryInfo::TranslationsPath)
#endif
        )) {
            app.installTranslator(&qtTranslator);
        }
        
        // Try to load application translations
        // First try from installation directory
        QString translationPath = "/usr/local/share/notepadplusplus/translations";
        if (translator.load("notepadplusplus_" + language, translationPath)) {
            app.installTranslator(&translator);
            qDebug() << "Loaded translation:" << userLanguage << "(" << language << ")" << "from" << translationPath;
        }
        // Try from build directory (for development)
        else if (translator.load("notepadplusplus_" + language, "./translations")) {
            app.installTranslator(&translator);
            qDebug() << "Loaded translation:" << userLanguage << "(" << language << ")" << "from ./translations";
        }
        // Try from parent directory (for development)
        else if (translator.load("notepadplusplus_" + language, "../translations")) {
            app.installTranslator(&translator);
            qDebug() << "Loaded translation:" << userLanguage << "(" << language << ")" << "from ../translations";
        }
        else {
        }
    } else {
    }
    
    // Command line parser
    QCommandLineParser parser;
    parser.setApplicationDescription("Notepad++ - Free source code editor for Linux");
    parser.addHelpOption();
    parser.addVersionOption();
    
    // Add custom command line options
    QCommandLineOption sessionOption(QStringList() << "s" << "session",
                                     "Load session file", "session");
    parser.addOption(sessionOption);
    
    QCommandLineOption readOnlyOption(QStringList() << "ro" << "readonly",
                                      "Open files in read-only mode");
    parser.addOption(readOnlyOption);
    
    parser.addPositionalArgument("files", "Files to open", "[files...]");
    parser.process(app);

    const QString instanceName =
        QStringLiteral("notepadplusplus-") + QString::fromLocal8Bit(qgetenv("USER"));
    const bool multiInstance = settings.value("General/MultiInstance", false).toBool();
    bool primaryRunning = false;
    {
        QLocalSocket socket;
        socket.connectToServer(instanceName);
        primaryRunning = socket.waitForConnected(500);
        if (primaryRunning && !multiInstance) {
            QStringList paths;
            for (const QString& file : parser.positionalArguments()) {
                paths << QFileInfo(file).absoluteFilePath();
            }
            socket.write(paths.join('\n').toUtf8());
            socket.waitForBytesWritten(2000);
            socket.disconnectFromServer();
            return 0;
        }
    }

    NotepadPlusPlus::Application notepadApp(!primaryRunning);

    QLocalServer instanceServer;
    if (!primaryRunning) {
        QLocalServer::removeServer(instanceName);
        instanceServer.setSocketOptions(QLocalServer::UserAccessOption);
    }
    if (!primaryRunning && instanceServer.listen(instanceName)) {
        QObject::connect(&instanceServer, &QLocalServer::newConnection, [&]() {
            while (QLocalSocket* client = instanceServer.nextPendingConnection()) {
                auto buffer = std::make_shared<QByteArray>();
                QObject::connect(client, &QLocalSocket::readyRead, client, [client, buffer]() {
                    buffer->append(client->readAll());
                });
                auto onDone = [&notepadApp, client, buffer]() {
                    buffer->append(client->readAll());
                    const QStringList paths =
                        QString::fromUtf8(*buffer).split('\n', Qt::SkipEmptyParts);
                    for (const QString& path : paths) {
                        notepadApp.openFile(path);
                    }
                    notepadApp.raiseWindow();
                    client->deleteLater();
                };
                QObject::connect(client, &QLocalSocket::disconnected, client, onDone);
            }
        });
    }
    
    // Handle command line arguments
    if (parser.isSet(sessionOption)) {
        notepadApp.loadSession(parser.value(sessionOption));
    }
    
    if (parser.isSet(readOnlyOption)) {
        notepadApp.setReadOnlyMode(true);
    }
    
    // Open files from command line
    const QStringList files = parser.positionalArguments();
    for (const QString& file : files) {
        notepadApp.openFile(file);
    }
    
    // Show main window and run
    notepadApp.show();
    
    return app.exec();
}