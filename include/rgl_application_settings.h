#ifndef RGL_APPLICATION_SETTINGS_H
#define RGL_APPLICATION_SETTINGS_H

#include <QSettings>
#include <QString>
#include <QSet>
#include <QLocale>

#include <rbl_version.h>
#include <rcl_http_proxy_settings.h>

class RApplicationSettings : public QSettings
{

    Q_OBJECT

    public:

        struct Language
        {
            struct En
            {
                static const QString Code;
                static const QString Name;
            };
            struct Uk
            {
                static const QString Code;
                static const QString Name;
            };
            struct Sk
            {
                static const QString Code;
                static const QString Name;
            };
            struct Cs
            {
                static const QString Code;
                static const QString Name;
            };
            struct De
            {
                static const QString Code;
                static const QString Name;
            };
            struct It
            {
                static const QString Code;
                static const QString Name;
            };
            struct Fr
            {
                static const QString Code;
                static const QString Name;
            };
            struct Es
            {
                static const QString Code;
                static const QString Name;
            };
            struct Pl
            {
                static const QString Code;
                static const QString Name;
            };
        };

        enum Format
        {
            System = 0,
            Language,
            C,
            nFormats
        };

    protected:

        //! Cloud session file name without path.
        static const QString cloudSessionFileName;
        //! AI agent settings file name without path.
        static const QString aiAgentSettingsFileName;
        //! Log file name without path.
        static const QString logFileName;
        //! Action history file name without path.
        static const QString historyFileName;
        //! License file name without path.
        static const QString licenseFileName;
        //! Privacy policy file name without path.
        static const QString privacyPolicyFileName;
        //! Release notes file name without path.
        static const QString releaseNotesFileName;
        //! OpenSSL configuration file name without path.
        static const QString opensslCnfFileName;

        static const QString helpDirKey;
        static const QString styleKey;
        static const QString colorSchemeKey;
        static const QString languageKey;
        static const QString formatKey;
        static const QString toolbarIconSizeKey;
        static const QString dontUseNativeMenuBarKey;
        static const QString cloudRefreshTimeoutKey;
        static const QString cloudSyncDataDirectoryKey;
        static const QString cloudSyncDataCachePathKey;
        static const QString cloudClientCertificateRenewKey;
        static const QString cloudClientCertificateExpiryDaysKey;
        static const QString softwareSendUsageInfoKey;
        static const QString softwareCheckUpdatesKey;
        static const QString aiDataSharingConsentKey;
        static const QString proxyTypeKey;
        static const QString proxyHostKey;
        static const QString proxyPortKey;
        static const QString proxyUserKey;
        static const QString proxyPasswordKey;
        static const QString userFullNameKey;
        static const QString userEmailKey;
        static const QString userTerritoryKey;
        static const QString opensslToolPathKey;
        static const QString opensslConfPathKey;

        //! Directories created during this session.
        static QSet<QString> createdDirs;

        //! Application path.
        QString applicationDirPath;
        //! Stored version.
        RVersion storedVersion;
        //! Application implements AI services (not stored, declared by the application).
        bool aiSupported;

    public:

        //! Constructor.
        explicit RApplicationSettings(QObject *parent = nullptr);

        //! Return true if the application implements AI services.
        bool isAiSupported() const;

        //! Declare whether the application implements AI services.
        //! Without it the AI settings are not shown and AI agent settings are neither read nor stored.
        void setAiSupported(bool aiSupported);

        //! Set application path.
        void setDirApplicationPath(const QString &applicationDirPath);

        //! Return cloud session file name.
        QString getCloudSessionFileName() const;

        //! Return AI agent settings file name.
        QString getAiAgentSettingsFileName() const;

        //! Return log file name.
        QString getLogFileName() const;

        //! Return action history file name.
        QString getHistoryFileName() const;

        //! Return document file name.
        QString findDocFileName(const QString baseName) const;

        //! Return license file name.
        QString findLicenseFileName() const;

        //! Return privacy policy file name.
        QString findPrivacyPolicyFileName() const;

        //! Return release notes file name.
        QString findReleaseNotesFileName() const;

        //! Return openssl.cnf file name.
        QString findOpensslConfPath() const;

        //! Return resources/doc directory path.
        QString findDocDir() const;

        //! Return resources/etc directory path.
        QString findEtcDir() const;

        //! Return help directory path.
        QString findHelpDir() const;

        //! Return pixmaps directory path.
        QString findPixmapsDir() const;

        //! Return const reference to stored version.
        const RVersion &getStoredVersion() const;

        //! Return supported image formats (extensions).
        static QStringList getSupportedImageFormats();

        //! Return supported video formats (extensions).
        static QStringList getSupportedVideoFormats();

        //! Return supported document formats (extensions).
        static QStringList getSupportedDocumentFormats();

        //! Return and construct directory path.
        static QString getDir(const QString &topDir, const QString &subDir);

        //! Check if given directory was created during this session.
        static bool isDirCreated(const QString &dirPath);

        //! Return const reference to help directory.
        QString getHelpDir() const;

        //! Set new help directory.
        void setHelpDir(const QString &helpDir);

        //! Return style.
        QString getStyle() const;

        //! Set style.
        void setStyle(const QString &style);

        //! Return color scheme.
        Qt::ColorScheme getColorScheme() const;

        //! Set color scheme.
        void setColorScheme(Qt::ColorScheme colorScheme);

        //! Return language code.
        QString getLanguageCode() const;

        //! Set language code.
        void setLanguageCode(const QString &languageCode);

        //! Return format.
        Format getFormat() const;

        //! Set new format.
        void setFormat(Format newFormat);

        //! Return toolbar icon size.
        int getToolbarIconSize() const;

        //! Set toolbar icon size.
        void setToolbarIconSize(int toolbarIconSize);

        //! Return whether the native (system) menubar should be disabled.
        //! Applies only on macOS - on other platforms it is always false.
        bool getDontUseNativeMenuBar() const;

        //! Set whether the native (system) menubar should be disabled.
        //! Applies only on macOS - on other platforms it has no effect.
        void setDontUseNativeMenuBar(bool dontUseNativeMenuBar);

        //! Return whether the native menubar setting is supported on this platform.
        static bool isNativeMenuBarSupported();

        //! Return cloud refresh timeout.
        uint getCloudRefreshTimeout() const;

        //! Set cloud refresh timeout.
        void setCloudRefreshTimeout(uint cloudRefreshTimeout);

        //! Return cloud sync data directory.
        bool getCloudSyncDataDirectory() const;

        //! Set cloud sync data directory.
        void setCloudSyncDataDirectory(bool cloudSyncDataDirectory);

        //! Return cloud sync cache path.
        QString getCloudSyncDataCachePath() const;

        //! Set cloud sync cache path.
        void setCloudSyncDataCachePath(const QString &cloudSyncDataCachePath);

        //! Return cloud renew client certificate.
        bool getCloudClientCertificateRenew() const;

        //! Set cloud renew client certificate.
        void setCloudClientCertificateRenew(bool cloudClientCertificateRenew);

        //! Return number of days when to warn about expiration of cloud client certificate.
        uint getCloudClientCertificateExpiryDays() const;

        //! Set number of days when to warn about expiration of cloud client certificate.
        void setCloudClientCertificateExpiryDays(uint cloudClientCertificateExpiryDays);

        //! Return software send usage information.
        uint getSoftwareSendUsageInfo() const;

        //! Set software send usage information.
        void setSoftwareSendUsageInfo(bool cloudSendUsageInfo);

        //! Return whether the user agreed to share data with the given AI service.
        bool getAiDataSharingConsent(const QString &serviceId) const;

        //! Set whether the user agreed to share data with the given AI service.
        void setAiDataSharingConsent(const QString &serviceId, bool consent);

        //! Return true if the user agreed to share data with at least one AI service.
        bool hasAiDataSharingConsent() const;

        //! Withdraw all permissions to share data with AI services.
        void clearAiDataSharingConsent();

        //! Return whether to check for software updates.
        bool getSoftwareCheckUpdates() const;

        //! Set to check for software updates.
        void setSoftwareCheckUpdates(bool checkSoftwareUpdates);

        //! Return proxy settings.
        RHttpProxySettings getProxySettings() const;

        //! Set new proxy settings.
        void setProxySettings(const RHttpProxySettings &proxySettings);

        //! Return user full name.
        QString getUserFullName() const;

        //! Set user full name.
        void setUserFullName(const QString &userFullName);

        //! Return user email.
        QString getUserEmail() const;

        //! Set user email.
        void setUserEmail(const QString &userEmail);

        //! Return user territory.
        QString getUserTerritory() const;

        //! Set user territory.
        void setUserTerritory(const QString &userTerritory);

        //! Return path to OpenSSL tool.
        QString getOpensslToolPath() const;

        //! Set path to OpenSSL tool.
        void setOpensslToolPath(const QString &opensslToolPath);

        //! Return path to OpenSSL configuration file.
        QString getOpensslConfPath() const;

        //! Set path to OpenSSL configuration file.
        void setOpensslConfPath(const QString &opensslConfPath);

        //! Return users home directory path.
        static QString getHomeDir();

        //! Return true if application runs inside a sandbox (Mac App Store).
        static bool isSandboxed();

        //! Return users application home directory path.
        //! Sandboxed application uses Application Support directory inside its
        //! container instead of the users Documents directory.
        static QString getAppHomeDir();

        //! Return users application data directory path.
        static QString getAppDataDir(const QString &subDir);

        //! Return users application local (device specific) directory path.
        //! Unlike application home directory (users Documents) it is never synchronized
        //! across devices (e.g. iCloud), therefore it holds device specific state.
        static QString getAppLocalDir();

        //! Return users application local (device specific) data directory path.
        static QString getAppLocalDataDir(const QString &subDir);

        //! Return users data directory path.
        static QString getDataDir();

        //! Return users cert directory path.
        static QString getCertDir();

        //! Return users document directory path.
        static QString getDocDir();

        //! Return users etc directory path.
        static QString getEtcDir();

        //! Return users log directory path.
        static QString getLogDir();

        //! Return users temporary directory path.
        static QString getTmpDir();

        //! Return users session directory path.
        static QString getSessionDir();

        //! Move device specific directories (certificates and sessions) out of the application home directory.
        //! Earlier versions kept them in the application home directory in users Documents, which may be
        //! synchronized across devices (e.g. iCloud). If the local directory is empty, files from the old
        //! location are copied there and paths to the old certificate directory stored in session files are
        //! changed to the new one. Old files are left in place, other devices may still use them.
        static void migrateLocalDataDirs();

        //! Return list of styles.
        static QStringList getStyles();

        //! Return list of color schemes.
        static QList<Qt::ColorScheme> getColorSchemes();

        //! Return list of language codes.
        static QStringList getLanguageCodes();

        //! Return list of language names.
        static QStringList getLanguageNames();

        //! Convert language name to code.
        static QString languageNameToCode(const QString &languageName);

        //! Convert language code to QLocale::Language.
        static QLocale::Language languageCodeToLanguage(const QString &languageCode);

        //! Convert format to code.
        static Format codeToFormat(const QString &code);

        //! Convert format to code.
        static QString formatToCode(Format format);

        //! Convert format to name.
        static QString formatToName(Format format);

        //! Return default style.
        static QString getDefaultStyle();

        //! Return default color scheme.
        static Qt::ColorScheme getDefaultColorScheme();

        //! Return default language code.
        static QString getDefaultLanguageCode();

        //! Return default format.
        static Format getDefaultFormat();

        //! Return default toolbar icon size.
        static int getDefaultToolbarIconSize();

        //! Return default value for disabling the native menubar.
        static bool getDefaultDontUseNativeMenuBar();

        //! Return default cloud refresh timeout.
        static uint getDefaultCloudRefreshTimeout();

        //! Return default cloud sync data directory.
        static bool getDefaultCloudSyncDataDirectory();

        //! Return default cloud sync data cache path.
        static QString getDefaultCloudSyncDataCachePath();

        //! Return default cloud renew client certificate.
        static bool getDefaultCloudClientCertificateRenew();

        //! Return default number of days when to warn about expiration of cloud client certificate.
        static uint getDefaultCloudClientCertificateExpiryDays();

        //! Return default cloud send usage information.
        static bool getDefaultSoftwareSendUsageInfo();

        //! Return default scheck for software updates.
        static bool getDefaultSoftwareCheckUpdates();

        //! Return default user territory.
        static const QString getDefaultUserTerritory();

        //! Return default private key path.
        static const QString getDefaultPrivateKeyPath();

        //! Return default csr path.
        static const QString getDefaultCsrPath();

        //! Return default certificate path.
        static const QString getDefaultCertificatePath();

        //! Return default CA certificate path.
        static const QString getDefaultCaCertificatePath();

        //! Return default OpenSSL tool path.
        static const QString getDefaultOpensslToolPath();

        //! Return default background color for style.
        static QColor getDefaultBackgroundColor(const QString &style);

        //! Build filename containing timespamp (path/file.ext -> path/file-timestamp.ext)
        static QString buildFilePathWithTimestamp(const QString &filePath, const QDateTime &dateTime);

    signals:

        //! Style has changed.
        void styleChanged(const QString &style);

        //! Color scheme has changed.
        void colorSchemeChanged(Qt::ColorScheme colorScheme);

        //! Language has changed.
        void languageChanged(const QString &language);

        //! Format has changed.
        void formatChanged(const RApplicationSettings::Format &format);

        //! Toolbar icon size has changed.
        void toolbarIconSizeChanged(int toolbarIconSize);

        //! Native menubar usage has changed.
        void dontUseNativeMenuBarChanged(bool dontUseNativeMenuBar);

        //! Proxy settings has changed.
        void proxySettingsChanged(RHttpProxySettings proxySettings);

        //! Cloud refresh timeout has changed.
        void cloudRefreshTimeoutChanged(uint cloudRefreshTimeout);

        //! Cloud sync data directory has changed.
        void cloudSyncDataDirectoryChanged(bool cloudSyncDataDirectory);

        //! Cloud sync data directory has changed.
        void cloudSyncDataCachePathChanged(const QString &cloudSyncDataCachePath);

        //! Cloud renew client certificate changed.
        void cloudClientCertificateRenewChanged(bool cloudClientCertificateRenew);

        //! Number of days when to warn about expiration of cloud client certificate changed.
        void cloudClientCertificateExpiryDaysChanged(bool cloudClientCertificateExpiryDays);

        //! Cloud send usage information has changed.
        void cloudSendUsageInfoChanged(bool cloudSenfUsageInfoChanged);

};

#endif /* RGL_APPLICATION_SETTINGS_H */
