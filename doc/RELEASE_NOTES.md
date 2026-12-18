## Version 1.4.2

### Compatibility

- Requires range-ai-lib v1.3.0

### Improvements

#### AI agent settings

- **RAiAgentSettingsWidget** has a *Model preset* list on top. Choosing a preset fills the
  API type, URL and model from `RAgentSettings::getPresets()` and keeps the API key and
  the other values. Editing the type, URL or model switches the list to *Custom* unless
  the values match another preset
- The *Temperature* row is shown only for API types that send it
  (`RAgentSettings::usesTemperature()`)
- An agent added in the dialog takes the name of the model chosen from the presets
  (e.g. *Claude Opus 5.5*), with a number from 2 appended when the name is taken. This
  stops once the user renames the agent. New signal
  `RAiAgentSettingsWidget::presetApplied()`

#### Actions and commands

- **RAction** has a *class* giving its place in the menu (e.g. `Geometry::Surface`) and a
  *command* (e.g. `MarkSurface`), see `getClass()`, `getCommand()` and `getFullCommand()`.
  Both are new parameters of `RAction::definition()` following the action name, so
  applications have to provide them
- New **RCommandProcessor** executes actions by their commands and new
  **RCommandLineWidget** is a command line with completion and history of commands
- New **RActionHistory** records executed actions. **RApplication** writes them to
  `RApplicationSettings::getHistoryFileName()` (`history.log` in the log directory)
- **RActionList** finds actions by command with `findAction()` and emits
  `actionAboutToExecute()` before an action is executed

### Bug fixes

- **RAiAgentSettingsListWidget** crashed the application when an AI agent was added,
  removed or renamed after the AI settings dialog had been opened and closed before.
  Its connections to the settings manager outlived the closed dialog
- An agent renamed outside the list (not by editing the item) was reported as an
  invalid name and its old name stayed in the list

#### AI chat

- **RAiChatWidget** gives applications more control over the chat:
  - `formLayout` is accessible, so applications can add their own rows (e.g. a topic
    selection)
  - `getSharedDataDescription()` describes the data shown in the permission request.
    Its default no longer speaks of a family tree; Range Family has to override it to
    keep its description
  - `getQueryBlockedReason()` keeps the question field disabled and shows the reason
    in it until `updateQueryState()` finds none
  - `startNewChat()` clears the chat history and starts a new conversation with the
    agent, stopping a pending question
- **RAiConsent** no longer mentions a family tree in the permission request

---

## Version 1.4.1

### Compatibility

- Requires range-base-lib v1.3.0 and range-cloud-lib v1.5.0

### Improvements

#### Crash and usage reports

- Reports state their type (`RReportRecord::Crash`, `RReportRecord::Usage`), so that they
  can be told apart in the Cloud
- **RCloudReportSender** uses the renamed `RCloudClient::requestReportSubmit()`

#### Command line

- **RApplication** uses the `RArgumentsParser::Files::Multiple` mode. Command-line
  behaviour is unchanged

### Bug fixes

- **RCrashReportDialog** used an uninitialised log browser when the crashed instance left
  no log file, so sending the crash report could crash the application. The report is now
  sent with the additional information only

---

## Version 1.4.0

### Improvements

- AI services are offered only by applications which implement them. An
  application declares it with `RApplicationSettings::setAiSupported(true)`,
  typically in its `RApplication` constructor; the default is no AI support.
  Without it the "AI services" group of the *Privacy* page of
  **RApplicationSettingsWidget** is hidden, and **RApplication** neither reads
  nor stores the AI agent settings file (`aiAgentSettings.json`); the AI agent
  settings manager stays available but empty

### Upgrade notes

- An application using AI services (AI chat, Cloud AI queries, AI agent
  settings) has to call `setAiSupported(true)`, otherwise its AI agent settings
  are no longer loaded or saved and the AI permissions cannot be withdrawn

---

## Version 1.3.5

### Bug fixes

- **RApplicationSettingsWidget** hid "Check for software update" in every build,
  not only in store builds (`STORE_BUILD`), because the guard around hiding it was
  commented out

---

## Version 1.3.4

### Improvements

- **RApplicationSettingsDialog** is easier to read. Its pages are listed on the
  left side instead of in tabs, so no page name is cut off, and the dialog opens
  at least 760 × 480 pixels large
  - "Appearance" is renamed to "General"
  - New "Privacy" page holds "Send usage information", "Check for software
    update" and the "AI services" group, which were on the "Network" page
  - "Network proxy" puts the host and the port on one line and has no inner
    frame. Units of the Cloud refresh timeout and the certificate expiry are
    shown in their spin boxes, and the expiry is enabled only when the client
    certificate is renewed
  - The protected **RApplicationSettingsWidget::tabWidget** is replaced by
    **pageList** and **pageStack**; **RProxySettingsWidget::formGroupBox** is
    removed
- New texts are translated into all supported languages

---

## Version 1.3.3

### Improvements

- New **RAiConsent::request()** asks the user for permission before personal data
  is sent to an AI service for the first time. The dialog names the service and
  lists the data to be sent. The answer is remembered per service in the new
  **RApplicationSettings::getAiDataSharingConsent()** and
  **setAiDataSharingConsent()**; declining sends nothing
- **RAiChatWidget** asks for permission before the first question is sent to an AI
  agent. Permission is bound to the host of the agent's API URL, so pointing an
  agent to another service asks again. The widget now takes a non-const
  **RApplicationSettings** pointer
- **RCloudAiQueryWidget** asks for permission before the first query is sent to
  Range Cloud, naming the family tree file and the user's name, e-mail address
  and territory which are sent along
- New "AI services" group on the "Network" tab of **RApplicationSettingsWidget**
  withdraws all given permissions, so the user is asked again. Restoring default
  settings withdraws them as well. New
  **RApplicationSettings::hasAiDataSharingConsent()** and
  **clearAiDataSharingConsent()**
- In store builds (`STORE_BUILD`) sending of usage information is turned off by
  default and is sent only after the user turns it on
- New texts are translated into all supported languages

---

## Version 1.3.2

### Bug fixes

- **RProgressBar** displays only its status text while pulsing, instead of appending
  a misleading `0%`
- **RApplicationSettings::getTmpDir()**, **getLogDir()**, **getCertDir()** and
  **getSessionDir()** were placed in the application home directory in
  `Documents`, which may be synchronized across devices (e.g. iCloud). The lock
  file, the Cloud file synchronization cache, the logs, private keys,
  certificates and Cloud sessions describe a single device, so sharing them
  mixed up the state of several devices and spread private keys to all of them.
  They are now placed in the new **RApplicationSettings::getAppLocalDir()**
  (`Application Support` on macOS, `AppData/Local` on Windows, `~/.local/share`
  on Linux), which is never synchronized. Sandboxed applications keep using
  their container. New **getAppLocalDataDir()** returns a subdirectory of it
- New **RApplicationSettings::migrateLocalDataDirs()**, called by
  **RApplication** at start, copies certificates and sessions from the old
  location when the new directories are empty, and changes paths to the old
  certificate directory stored in session files to the new one. The old files
  are left in place, so other devices can migrate them as well. Both directories
  are made readable by the owner only
- The placeholder text of **RAiChatWidget** and **RCloudAiQueryWidget** read "Ask
  your question an press Enter" instead of "Ask your question and press Enter"

---

## Version 1.3.1

### Improvements

#### Ribbon and tool bar widgets

- New `RRibbonBar` and `RRibbonGroup` widgets provide a ribbon with tabbed pages of grouped
  buttons. Buttons present existing actions, so text, enabled state and shortcuts stay
  managed by the actions. Pages can be collapsed and scroll when they do not fit. Compact
  mode shows all buttons small in two rows and hides group titles
- New `RSplitToolButton` triggers one of given actions and offers the others in a
  drop-down list. It can remember the last used action

#### Cloud file manager

- Confirmation messages shown after a file operation name the affected file.
  Cloud files are shown with their path and identifier (upload, replace, update,
  access mode, access owner, version, tags and remove), downloaded files with their
  local file name. File names are HTML-escaped, so names containing characters
  such as `<` or `&` are displayed correctly

#### Application settings

- The *OpenSSL tool* and *OpenSSL configuration* paths are hidden when keys and
  certificate signing requests are generated without the `openssl` tool
  (`ROpenSslTool::isToolRequired()`, macOS builds of range-cloud-lib with
  `RANGE_NATIVE_KEY_TOOL`)

#### Cloud sessions

- New *Verification* setting of the Cloud host in the session manager
  (`RCloudSessionWidget`): *Full verification* (default), *Trusted certificate only
  (skip host name)* and *No verification*. `RCloudConnectionHandler` passes it to
  the public and the private Cloud clients and to the connection tests. Each option
  explains in its tooltip what is verified. Translated to all supported languages

#### Includes

- `rgl_application.h` forward declares `RActionList`, `RCloudConnectionHandler`,
  `RCloudFileManager` and `RCloudSessionManager` instead of including their headers,
  and unused includes are removed from public headers and source files. Code that
  received these headers through this library has to include them directly

### Bug fixes

- New signal **RApplication::styleApplied()** is emitted after the application
  style or color scheme has been applied. Qt does not notify widgets which have
  a style of their own, so they can rebuild it on this signal
- **RApplicationSettings::getSupportedDocumentFormats()** listed `odf`, the
  extension of OpenDocument formulas, instead of `odt` for OpenDocument texts, so
  text documents such as reports were not found

---

## Version 1.3.0

### Improvements

#### Desktop services

- `RDesktopServices::openDirectory()` opens a directory in the file browser of the
  operating system (Finder on macOS, File Explorer on Windows, the file manager on
  Linux). The URL is built with `QUrl::fromLocalFile()`, so Windows drive letters and
  paths containing spaces or non-ASCII characters are handled on every platform

#### Data directories

- `RApplicationSettings::isSandboxed()` reports whether the application runs inside
  the macOS App Sandbox (Mac App Store)

### Bug fixes

- A sandboxed application could not create or write to its directories.
  `RApplicationSettings::getAppHomeDir()` placed them in the user's Documents folder,
  which the sandbox only exposes as a link from the container and does not allow
  to be written to. A sandboxed application now uses Application Support inside its
  container, `~/Library/Containers/<bundle identifier>/Data/Library/Application Support/<family name>/<short name>`.
  Applications which are not sandboxed keep using the Documents folder

---

## Version 1.2.0

### Improvements

#### Languages

- The user interface is translated to Czech, German, Spanish, French, Italian, Polish
  and Ukrainian in addition to English and Slovak. `RApplicationSettings::Language`
  holds the code and the native name of each language and all of them are offered in
  the language selection of the application settings
- Translation files of all languages are part of the library and are kept up to date
  with the strings of the library

#### Data directories

- Directories registered for update from the software installation (e.g. the data
  directory) which the user has emptied are offered to be repopulated with the files
  provided with the installation. The check runs at start up when no newer version of
  the software is being run, which would update the files anyway, and a directory is
  only offered when the installation provides files for it
- A directory which did not exist and is created at start up is populated from the
  installation right away, without asking. `RApplicationSettings::getDir()` records the
  directories it creates during the session and `RApplicationSettings::isDirCreated()`
  reports them
- `RApplication::findUpdaterSourceDir()` returns the installation directory files of
  given source name are copied from, and `RApplication::updateFiles()` takes the list of
  source names to update

#### Application settings

- `RApplicationSettings` holds a new **do not use native menubar** option, stored under
  `application/dontUseNativeMenuBar` and disabled by default. `RApplication` turns it into
  the `Qt::AA_DontUseNativeMenuBar` application attribute before the main window is built,
  so the menubar is drawn inside the application window instead of the system menubar
- The option is offered in the **Appearance** tab of `RApplicationSettingsWidget` and is
  only available on macOS, the single platform of the supported ones providing a native
  menubar. `RApplicationSettings::isNativeMenuBarSupported()` reports the availability;
  elsewhere the getter always returns false and the setter does nothing
- Taking the option into account requires an application restart, which is reported the
  same way as a language or a format change

#### Command line options

- `RApplication` offers two new virtual hooks so a derived application can extend the
  command line without changing the library. `getAdditionalArgumentOptions()` returns
  the options to be appended to the common ones, so they are validated and listed by
  `--help` the same way, and `processAdditionalArguments()` is called with the parsed
  arguments. Both do nothing by default
- The hooks are called while the command line is being processed, after
  `--reset-settings` has been handled and before `initialize()` builds the main window,
  so an option can influence how the user objects are built
- `--reset-settings` resets all application settings to their default values. The
  stored settings are discarded and written out right away, so the reset survives even
  if the application does not exit cleanly. It replaces `--reset-defaults`, which has
  been removed
- The reset is performed by the new `RApplication::resetSettings()` virtual hook, which
  also re-applies the settings the constructor has already consumed. A derived
  application overrides it to re-apply its own settings derived state and has to call
  the base implementation

#### Documents and help

- Links in a document shown by `RDocumentWidget` are followed, which they were not
  before. A document is handed to the text browser as content rather than as a
  source, so the browser could resolve neither a relative link nor a heading anchor
  and a click did nothing. The widget now switches `setOpenLinks()` off and follows
  every link itself
- A link into the document which is shown (`#some-heading`) scrolls the browser to
  that heading. Markdown headings carry no named anchor of their own, so the widget
  reads the headings of the document and derives the anchor of each one the way the
  usual Markdown renderers do - lower-cased, punctuation dropped, spaces turned into
  hyphens, repeated headings numbered. The heading is left at the top of the viewport
- A link carrying a scheme of its own - `http`, `https`, `mailto` - is handed to
  `QDesktopServices::openUrl()`, which opens it in the external web browser or
  whichever application the desktop has registered for it
- A link naming another document of the same set, which is how every help index page
  is written, loads that document and selects its entry in the chapter list. A
  fragment given with it is scrolled to once the document is loaded. The path is
  resolved against the directory of the document which is shown
- An unresolved link is reported in the log instead of being followed into an empty
  view
- The chapter list of `RDocumentWidget` is explicitly single selection.
  `RDocumentWidget::setSelectionRequired()` keeps exactly one chapter selected at all
  times: when enabled it selects the chapter of the document which is shown, or the
  first one, and a deselection - a Ctrl+click on the selected chapter - is undone
  with the document left as it is. A link to a document no chapter points to leaves
  the selection where it is
- `RReleaseNotesDialog` requires the selection, so it opens on the first chapter
  instead of an empty view - its index names no main document - and always shows
  one of them
- Images in a document shown by `RDocumentWidget` fit the width of the text browser.
  An image wider than the browser is scaled down to its width keeping its aspect
  ratio, and one which fits is shown at its natural size, so no horizontal scroll bar
  is needed to see a whole picture. The images are refitted whenever the browser is
  resized, once the resizing settles, so dragging the splitter stays smooth
- `RTextBrowser::addCornerWidget()` places widgets in the top right corner, left of
  the clear button, styled like it. Spin box arrows are drawn with
  `range-spin_up.svg` and `range-spin_down.svg` from the action icons and follow the
  colour scheme

#### Icons

- `RIcon::fromFile()` creates an icon which follows the colour scheme. When a file of
  the same name exists in a `dark` sub-directory next to the given one - for
  `:/icons/action/pixmaps/range-ok.svg` that is
  `:/icons/action/pixmaps/dark/range-ok.svg` - the icon paints the dark variant while
  the application palette is dark and the given file otherwise. Without a dark variant
  a plain `QIcon` of the given file is returned
- The variant is chosen each time the icon is painted, so icons already shown switch
  as soon as the colour scheme changes. A palette counts as dark when its window
  colour is darker than its window text colour, which also covers styles that ignore
  the requested colour scheme. `RIcon::isDarkPalette()` and
  `RIcon::toDarkFileName()` expose both rules
- Every icon of the library, including those of actions created by `RAction`, is
  loaded through `RIcon::fromFile()`

#### Store builds

- `RApplication` creates no `RSoftwareUpdateChecker` when `STORE_BUILD` is defined, and
  `RApplicationSettingsWidget` hides the matching **Check for software update** option.
  The Apple App Store and the Microsoft Store both forbid an application from
  downloading and installing its own updates
- The stored setting itself is left alone, so a build without `STORE_BUILD` keeps
  whatever the user had chosen

### Bug fixes

- `RAction::createSeparator()` returns a new separator action, so a widget can be
  given more than one. A single shared separator action could not be used twice
  in the same menu, tool bar or widget: `QWidget::insertAction()` removes an
  action the widget already holds before inserting it again, so every further
  add moved the one separator to the end and only the last one was displayed
- Corrected Slovak translation of several strings

---

## Version 1.1.0

### Improvements

#### Cloud AI query

- `RCloudAiQueryWidget`: new widget asking questions answered by an AI service through
  Range Cloud. The question is submitted with `RCloudClient::requestAIQuery()` and the
  answer is fetched with `RCloudClient::requestAIQueryResult()` repeated until the query
  is completed. The hosting dialog is provided by the application
- Unlike the AI chat widget no AI agent is selected and no file upload is supported.
  Only the response language can be chosen, defaulting to the application language
- Questions are submitted by pressing Enter or the default "Send" button and are
  displayed together with the answers as Markdown in a query history. An answer is
  awaited with an animated waiting message, a pending query can be canceled and failed
  requests are reported in the query history
- Conversation is preserved: up to 20 last answered questions with their answers are
  sent back as a query context, so follow-up questions can be asked. Information about
  the user (full name, e-mail and territory taken from `RApplicationSettings`) is sent
  with the first query of a conversation only
- Derived widgets fill in optional fields of the submitted query in `buildQuery()` and
  restart the conversation with `hasHistory()` and `clearHistory()`. Public
  `cancelQuery()` does nothing when no answer is being awaited, so a hosting dialog can
  cancel a running query when it is being closed

#### Cloud file manager

- `RCloudFileManager::findRemoteFile()` returns the file info of a synchronized Cloud
  file matching given local file name. No additional file listing is requested, so the
  data directory synchronization is not disturbed
- `RApplication` keeps the cloud file manager and provides it through
  `getCloudFileManager()`

---

## Version 1.0.0

### Improvements

#### AI assistant

- Abstract AI chat widget for embedding AI conversations in the application
- AI agent settings widget with configurable model parameters including temperature
- AI agent configuration with file tools and extended agent settings

#### Certificate management

- Automatic client certificate renewal
- Configurable days-to-expiry warning threshold
- Improved CSR creation with predefined O and OU subject fields
- Keystore and truststore paths replaced with dedicated configuration objects

#### Cloud file manager

- File manager improvements: sorting by filename, cache file, and auto data sync
- GUI support for file-replace functionality
- Cloud user registration
- Sync to cloud disabled by default
- Refresh button always enabled; removed background refresh timer

#### Output and logging

- Qt debug log level support added
- Timestamps printed in output window
- Qt library information printed on startup

#### User interface

- Color scheme support; obsolete themes removed
- Custom progress dialog
- Configurable software update check
- Report sender
- Help viewer reads content based on file extension; defaults to Markdown
- Register user button made more visually distinguishable
- Replaced `QDialog::exec()` with asynchronous alternatives

### Bug fixes

- Crash when reverting settings to defaults
- Default value not being applied on reset to defaults
- Software update check radio button showing wrong status
- Default format not being set correctly
- Incorrect signal blocking in cloud session widget when identity becomes available
