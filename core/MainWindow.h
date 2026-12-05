#pragma once

#include <QMainWindow>
#include <QString>
#include <memory>

QT_BEGIN_NAMESPACE
class QTabWidget;
class QFileSystemWatcher;
class QToolBar;
class QStatusBar;
class QMenu;
class QAction;
class QSplitter;
QT_END_NAMESPACE

namespace NotepadPlusPlus {

class EditorWidget;
class FindReplaceDialog;
class FindInFilesDialog;
class DocumentMapPanel;
class PreferencesDialog;
class IncrementalSearchBar;
class ClickableLabel;
class FunctionListPanel;
class WorkspacePanel;
class DocumentSwitcher;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
    
    // File operations
    bool openFile(const QString& filePath);
    bool saveFile(const QString& filePath);
    bool saveCurrentFile();
    bool saveAllFiles();
    bool closeFile(int index = -1);
    bool closeAllFiles();
    
    // Editor management
    QString getFilePath(int index) const;
    int getOpenFileCount() const;
    int getActiveTabIndex() const;
    void setActiveTab(int index);
    int getCursorPosition(int index) const;
    void setCursorPosition(int index, int position);

    bool saveSessionSnapshot();
    void restoreSessionSnapshot();
    void setSessionOwner(bool owner);

    // UI control
    void setReadOnlyMode(bool readOnly);
    void handleExternalModification(const QString& filePath);
    void setFileWatcher(QFileSystemWatcher* watcher);
    
signals:
    void fileOpened(const QString& filePath);
    void fileSaved(const QString& filePath);
    void fileClosed(const QString& filePath);
    void currentFileChanged(const QString& filePath);
    
private slots:
    // File menu actions
    void onNewFile();
    void onOpenFile();
    void onSaveFile();
    void onSaveAsFile();
    void onCloseFile();
    void onCloseAllFiles();
    void onPrint();
    void onPrintPreview();
    void onExit();
    
    // Edit menu actions
    void onUndo();
    void onRedo();
    void onCut();
    void onCopy();
    void onPaste();
    void onSelectAll();
    void onToggleMultiEdit();
    void onToggleSmartHighlight();
    void onFind();
    void onReplace();
    void onFindInFiles();
    void onGoToLine();
    void onToggleIncrementalSearch();

    // Split view
    void onSplitHorizontal();
    void onSplitVertical();
    void onCloseSplitView();
    void onMoveToOtherView();
    void onCloneToOtherView();
    void onFocusOtherView();
    void onSecondViewTabChanged(int index);
    void onSecondViewTabCloseRequested(int index);

    // Line operations
    void onSortLinesAsc();
    void onSortLinesDesc();
    void onSortLinesAsInt();
    void onSortLinesCaseInsensitive();
    void onRemoveDuplicateLines();
    void onRemoveConsecutiveDuplicates();
    void onRemoveBlankLines();
    void onJoinLines();
    void onSplitLines();
    void onMoveLineUp();
    void onMoveLineDown();
    void onDuplicateLine();
    void onReverseLineOrder();

    // Case conversion
    void onUpperCase();
    void onLowerCase();
    void onTitleCase();
    void onSentenceCase();
    void onInvertCase();
    void onRandomCase();

    // Bookmark actions
    void onToggleBookmark();
    void onNextBookmark();
    void onPreviousBookmark();
    void onClearAllBookmarks();
    void onCutBookmarkedLines();
    void onCopyBookmarkedLines();
    void onDeleteBookmarkedLines();
    void onPasteToReplaceBookmarkedLines();
    void onInverseBookmarks();

    // View menu actions
    void onToggleWordWrap();
    void onToggleLineNumbers();
    void onToggleDocumentMap();
    void onToggleShowWhitespace();
    void onToggleShowEol();
    void onToggleShowIndentGuide();
    void onToggleShowAllChars();
    void onToggleFullScreen();
    void onToggleFunctionList();
    void onToggleWorkspace();
    void onZoomIn();
    void onZoomOut();
    void onResetZoom();
    
    // Tab management
    void onTabChanged(int index);
    void onTabCloseRequested(int index);
    void onEditorModified(bool modified);

    // Tab context menu
    void onTabContextMenu(const QPoint& pos);
    void onSecondViewTabContextMenu(const QPoint& pos);

    // Status bar clicks
    void onStatusEncodingClicked();
    void onStatusLineEndingClicked();
    void onStatusLanguageClicked();
    void onStatusPositionClicked();
    void onShowDocumentSwitcher();
    
    // Encoding menu actions
    void onEncodingUTF8();
    void onEncodingUTF16();
    void onEncodingANSI();
    
    // Tools menu actions
    void onWordCount();
    void onLineEndingToWindows();
    void onLineEndingToUnix();
    void onLineEndingToMac();
    void onBase64Encode();
    void onBase64Decode();
    void onURLEncode();
    void onURLDecode();
    void onMD5Hash();
    void onSHA256Hash();
    
    // Macro menu actions
    void onStartRecording();
    void onStopRecording();
    void onPlayMacro();
    void onSaveCurrentMacro();
    void onLoadMacro();
    void onRunMultipleMacros();
    
    // Run menu actions
    void onLaunchInBrowser();
    void onRunCommand();
    void onCompileAndRun();
    void onRunPython();
    void onRunJavaScript();
    
    // Window menu actions
    void onNewWindow();
    void onCloseWindow();
    void onNextTab();
    void onPreviousTab();
    void onTileHorizontally();
    void onTileVertically();
    void onCascadeWindows();
    
    // Settings menu actions
    void onPreferences();
    
    // Help menu actions
    void onAbout();
    
protected:
    void closeEvent(QCloseEvent *event) override;
    void dragEnterEvent(QDragEnterEvent *event) override;
    void dropEvent(QDropEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;
    
private:
    void setupUi();
    void createMenus();
    void createToolBars();
    void createStatusBar();
    void createActions();
    void connectSignals();
    
    EditorWidget* createEditor();
    EditorWidget* currentEditor() const;
    EditorWidget* getEditor(int index) const;
    int findEditorIndex(const QString& filePath) const;
    EditorWidget* currentEditorFromSecondView() const;
    QTabWidget* activeTabWidget() const;
    
    void showTabContextMenu(QTabWidget* tabWidget, const QPoint& pos);
    void updateWindowTitle();
    void updateStatusBar();
    void updateRecentFilesMenu();
    void updateMacroUI();
    void registerMacroShortcuts();
    void applyTheme(const QString& themeName);
    
    bool maybeSave(int index = -1);
    bool saveFileAs(int index = -1);
    
    // UI Components
    QTabWidget* m_tabWidget;
    QSplitter* m_splitter;
    QTabWidget* m_secondTabWidget;
    bool m_splitViewActive;
    QFileSystemWatcher* m_fileWatcher;
    std::unique_ptr<FindReplaceDialog> m_findReplaceDialog;
    std::unique_ptr<FindInFilesDialog> m_findInFilesDialog;
    std::unique_ptr<PreferencesDialog> m_preferencesDialog;
    DocumentMapPanel* m_documentMapPanel;
    FunctionListPanel* m_functionListPanel;
    WorkspacePanel* m_workspacePanel;
    IncrementalSearchBar* m_incrementalSearchBar;
    DocumentSwitcher* m_documentSwitcher;
    
    // Menus
    QMenu* m_fileMenu;
    QMenu* m_editMenu;
    QMenu* m_searchMenu;
    QMenu* m_viewMenu;
    QMenu* m_encodingMenu;
    QMenu* m_languageMenu;
    QMenu* m_settingsMenu;
    QMenu* m_toolsMenu;
    QMenu* m_macroMenu;
    QMenu* m_runMenu;
    QMenu* m_pluginsMenu;
    QMenu* m_windowMenu;
    QMenu* m_helpMenu;
    QMenu* m_recentFilesMenu;
    
    // Toolbars
    QToolBar* m_fileToolBar;
    QToolBar* m_editToolBar;
    QToolBar* m_searchToolBar;
    
    // Actions
    QAction* m_newAction;
    QAction* m_openAction;
    QAction* m_saveAction;
    QAction* m_saveAsAction;
    QAction* m_saveAllAction;
    QAction* m_closeAction;
    QAction* m_closeAllAction;
    QAction* m_printAction;
    QAction* m_printPreviewAction;
    QAction* m_exitAction;
    
    QAction* m_undoAction;
    QAction* m_redoAction;
    QAction* m_cutAction;
    QAction* m_copyAction;
    QAction* m_pasteAction;
    QAction* m_selectAllAction;
    QAction* m_findAction;
    QAction* m_replaceAction;
    QAction* m_findInFilesAction;
    QAction* m_goToLineAction;
    QAction* m_multiEditAction;
    QAction* m_incrementalSearchAction;

    QAction* m_smartHighlightAction;

    // Split view actions
    QAction* m_splitHorizontalAction;
    QAction* m_splitVerticalAction;
    QAction* m_closeSplitViewAction;
    QAction* m_moveToOtherViewAction;
    QAction* m_cloneToOtherViewAction;
    QAction* m_focusOtherViewAction;

    // Line operation actions
    QAction* m_sortLinesAscAction;
    QAction* m_sortLinesDescAction;
    QAction* m_sortLinesAsIntAction;
    QAction* m_sortLinesCaseInsensitiveAction;
    QAction* m_removeDuplicateLinesAction;
    QAction* m_removeConsecutiveDuplicatesAction;
    QAction* m_removeBlankLinesAction;
    QAction* m_joinLinesAction;
    QAction* m_splitLinesAction;
    QAction* m_moveLineUpAction;
    QAction* m_moveLineDownAction;
    QAction* m_duplicateLineAction;
    QAction* m_reverseLineOrderAction;

    // Case conversion actions
    QAction* m_upperCaseAction;
    QAction* m_lowerCaseAction;
    QAction* m_titleCaseAction;
    QAction* m_sentenceCaseAction;
    QAction* m_invertCaseAction;
    QAction* m_randomCaseAction;

    // Bookmark actions
    QAction* m_toggleBookmarkAction;
    QAction* m_nextBookmarkAction;
    QAction* m_previousBookmarkAction;
    QAction* m_clearAllBookmarksAction;
    QAction* m_cutBookmarkedLinesAction;
    QAction* m_copyBookmarkedLinesAction;
    QAction* m_deleteBookmarkedLinesAction;
    QAction* m_pasteToReplaceBookmarkedLinesAction;
    QAction* m_inverseBookmarksAction;

    QAction* m_wordWrapAction;
    QAction* m_lineNumbersAction;
    QAction* m_documentMapAction;
    QAction* m_showWhitespaceAction;
    QAction* m_showEolAction;
    QAction* m_showIndentGuideAction;
    QAction* m_showAllCharsAction;
    QAction* m_fullScreenAction;
    QAction* m_functionListAction;
    QAction* m_workspaceAction;
    QAction* m_zoomInAction;
    QAction* m_zoomOutAction;
    QAction* m_resetZoomAction;
    
    // Encoding actions
    QAction* m_encodingUTF8Action;
    QAction* m_encodingUTF16Action;
    QAction* m_encodingANSIAction;
    
    // Tools actions
    QAction* m_wordCountAction;
    QAction* m_lineEndingWindowsAction;
    QAction* m_lineEndingUnixAction;
    QAction* m_lineEndingMacAction;
    QAction* m_base64EncodeAction;
    QAction* m_base64DecodeAction;
    QAction* m_urlEncodeAction;
    QAction* m_urlDecodeAction;
    QAction* m_md5HashAction;
    QAction* m_sha256HashAction;
    
    // Macro actions
    QAction* m_startRecordingAction;
    QAction* m_stopRecordingAction;
    QAction* m_playMacroAction;
    QVector<QAction*> m_macroShortcutActions;  // Dynamically created actions for macro shortcuts
    QAction* m_saveCurrentMacroAction;
    QAction* m_loadMacroAction;
    QAction* m_runMultipleMacrosAction;
    
    // Run actions
    QAction* m_launchInBrowserAction;
    QAction* m_runCommandAction;
    QAction* m_compileAndRunAction;
    QAction* m_runPythonAction;
    QAction* m_runJavaScriptAction;
    
    // Window actions
    QAction* m_newWindowAction;
    QAction* m_closeWindowAction;
    QAction* m_nextTabAction;
    QAction* m_previousTabAction;
    QAction* m_tileHorizontallyAction;
    QAction* m_tileVerticallyAction;
    QAction* m_cascadeWindowsAction;
    
    QAction* m_preferencesAction;
    QAction* m_aboutAction;
    
    // State
    bool m_readOnlyMode;
    int m_untitledCounter;
    bool m_sessionOwner = true;
    bool m_isFullScreen;

    // Tab context menu state
    int m_contextMenuTabIndex;
    QTabWidget* m_contextMenuTabWidget;

    // Status bar widgets
    ClickableLabel* m_statusPositionLabel;
    ClickableLabel* m_statusEncodingLabel;
    ClickableLabel* m_statusLengthLabel;
    ClickableLabel* m_statusFileSizeLabel;
    ClickableLabel* m_statusLineEndingLabel;
    ClickableLabel* m_statusLanguageLabel;
};

} // namespace NotepadPlusPlus