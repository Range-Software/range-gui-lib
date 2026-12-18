#include <QStyleFactory>
#include <QDir>
#include <QDirIterator>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QImageWriter>
#include <QStandardPaths>
#include <QGuiApplication>
#include <QStyleHints>

#include <rbl_logger.h>
#include <rbl_utils.h>

#include "rgl_application_settings.h"

const QString RApplicationSettings::Language::En::Code = "en";
const QString RApplicationSettings::Language::En::Name = "English";
const QString RApplicationSettings::Language::Uk::Code = "uk";
const QString RApplicationSettings::Language::Uk::Name = "Українська";
const QString RApplicationSettings::Language::Sk::Code = "sk";
const QString RApplicationSettings::Language::Sk::Name = "Slovensky";
const QString RApplicationSettings::Language::Cs::Code = "cs";
const QString RApplicationSettings::Language::Cs::Name = "Česky";
const QString RApplicationSettings::Language::De::Code = "de";
const QString RApplicationSettings::Language::De::Name = "Deutsch";
const QString RApplicationSettings::Language::It::Code = "it";
const QString RApplicationSettings::Language::It::Name = "Italiano";
const QString RApplicationSettings::Language::Fr::Code = "fr";
const QString RApplicationSettings::Language::Fr::Name = "Français";
const QString RApplicationSettings::Language::Es::Code = "es";
const QString RApplicationSettings::Language::Es::Name = "Español";
const QString RApplicationSettings::Language::Pl::Code = "pl";
const QString RApplicationSettings::Language::Pl::Name = "Polski";

const QString RApplicationSettings::cloudSessionFileName("cloudSession.json");
const QString RApplicationSettings::aiAgentSettingsFileName("aiAgentSettings.json");
const QString RApplicationSettings::logFileName("application.log");
const QString RApplicationSettings::historyFileName("history.log");
const QString RApplicationSettings::licenseFileName("LICENSE.txt");
const QString RApplicationSettings::privacyPolicyFileName("PRIVACY_POLICY.txt");
const QString RApplicationSettings::releaseNotesFileName("RELEASE_NOTES.txt");
const QString RApplicationSettings::opensslCnfFileName("openssl.cnf");

const QString RApplicationSettings::helpDirKey = "application/helpDir";
const QString RApplicationSettings::styleKey = "application/style";
const QString RApplicationSettings::colorSchemeKey = "application/colorScheme";
const QString RApplicationSettings::languageKey = "application/language";
const QString RApplicationSettings::formatKey = "application/format";
const QString RApplicationSettings::toolbarIconSizeKey = "application/toolbarIconSize";
const QString RApplicationSettings::dontUseNativeMenuBarKey = "application/dontUseNativeMenuBar";
const QString RApplicationSettings::cloudRefreshTimeoutKey = "cloud/refreshTimeout";
const QString RApplicationSettings::cloudSyncDataDirectoryKey = "cloud/syncDataDirectory";
const QString RApplicationSettings::cloudSyncDataCachePathKey = "cloud/syncDataCachePath";
const QString RApplicationSettings::cloudClientCertificateRenewKey = "cloud/ClientCertificateRenew";
const QString RApplicationSettings::cloudClientCertificateExpiryDaysKey = "cloud/ClientCertificateExpiryDays";
const QString RApplicationSettings::softwareSendUsageInfoKey = "cloud/softwareSendUsageInfo";
const QString RApplicationSettings::softwareCheckUpdatesKey = "cloud/softwareCheckUpdates";
const QString RApplicationSettings::aiDataSharingConsentKey = "ai/dataSharingConsent";
const QString RApplicationSettings::proxyTypeKey = "proxy/proxyType";
const QString RApplicationSettings::proxyHostKey = "proxy/proxyHost";
const QString RApplicationSettings::proxyPortKey = "proxy/proxyPort";
const QString RApplicationSettings::proxyUserKey = "proxy/proxyUser";
const QString RApplicationSettings::proxyPasswordKey = "proxy/proxyPassword";
const QString RApplicationSettings::userFullNameKey = "user/fullName";
const QString RApplicationSettings::userEmailKey = "user/email";
const QString RApplicationSettings::userTerritoryKey = "user/territory";
const QString RApplicationSettings::opensslToolPathKey = "tools/opensslToolPath";
const QString RApplicationSettings::opensslConfPathKey = "tools/opensslConfPath";

QSet<QString> RApplicationSettings::createdDirs;

RApplicationSettings::RApplicationSettings(QObject *parent)
    : QSettings(parent)
    , aiSupported(false)
{
    this->sync();
    this->storedVersion = RVersion(this->value("version").toString());
    this->setValue("version",QVariant(RVendor::version().toString()));
}

bool RApplicationSettings::isAiSupported() const
{
    return this->aiSupported;
}

void RApplicationSettings::setAiSupported(bool aiSupported)
{
    this->aiSupported = aiSupported;
}

void RApplicationSettings::setDirApplicationPath(const QString &applicationPath)
{
    this->applicationDirPath = applicationPath;
}

QString RApplicationSettings::getCloudSessionFileName() const
{
    return this->getSessionDir() + QDir::separator() + RApplicationSettings::cloudSessionFileName;
}

QString RApplicationSettings::getAiAgentSettingsFileName() const
{
    return this->getSessionDir() + QDir::separator() + RApplicationSettings::aiAgentSettingsFileName;
}

QString RApplicationSettings::getLogFileName() const
{
    return this->getLogDir() + QDir::separator() + RApplicationSettings::logFileName;
}

QString RApplicationSettings::getHistoryFileName() const
{
    return this->getLogDir() + QDir::separator() + RApplicationSettings::historyFileName;
}

QString RApplicationSettings::findDocFileName(const QString baseName) const
{
    QDir dir(this->findDocDir());
    return dir.filePath(baseName);
}

QString RApplicationSettings::findLicenseFileName() const
{
    return this->findDocFileName(RApplicationSettings::licenseFileName);
}

QString RApplicationSettings::findPrivacyPolicyFileName() const
{
    return this->findDocFileName(RApplicationSettings::privacyPolicyFileName);
}

QString RApplicationSettings::findReleaseNotesFileName() const
{
    return this->findDocFileName(RApplicationSettings::releaseNotesFileName);
}

QString RApplicationSettings::findOpensslConfPath() const
{
    QDir dir(this->findEtcDir());
    return dir.filePath(RApplicationSettings::opensslCnfFileName);
}

QString RApplicationSettings::findDocDir() const
{
    QDir dir(this->applicationDirPath);
    dir.cdUp();
#ifdef Q_OS_DARWIN
    dir.cd("Resources");
#endif
    return dir.filePath("doc");
}

QString RApplicationSettings::findEtcDir() const
{
    QDir dir(this->applicationDirPath);
    dir.cdUp();
#ifdef Q_OS_DARWIN
    dir.cd("Resources");
#endif
    return dir.filePath("etc");
}

QString RApplicationSettings::findHelpDir() const
{
    QDir dir(this->applicationDirPath);
    dir.cdUp();
#ifdef Q_OS_DARWIN
    dir.cd("Resources");
#endif
    return dir.filePath("help");
}

QString RApplicationSettings::findPixmapsDir() const
{
    QDir dir(this->applicationDirPath);
    dir.cdUp();
#ifdef Q_OS_DARWIN
    dir.cd("Resources");
#endif
    return dir.filePath("pixmaps");
}

const RVersion &RApplicationSettings::getStoredVersion() const
{
    return this->storedVersion;
}

QStringList RApplicationSettings::getSupportedImageFormats()
{
    QStringList formats;

    QList<QByteArray> supportedFormats = QImageWriter::supportedImageFormats();
    for (const QByteArray &format : std::as_const(supportedFormats))
    {
        formats.append(format.toLower());
    }

    return formats;
}

QStringList RApplicationSettings::getSupportedVideoFormats()
{
    QStringList formats;

    formats.append("3gp2");
    formats.append("3gpp");
    formats.append("avi");
    formats.append("m2ts");
    formats.append("m4v");
    formats.append("mkv");
    formats.append("mov");
    formats.append("mp4");
    formats.append("mpg");

    formats.sort();

    return formats;
}

QStringList RApplicationSettings::getSupportedDocumentFormats()
{
    QStringList formats;

    formats.append("txt");
    formats.append("log");
    formats.append("pdf");
    formats.append("odt");
    formats.append("md");
    formats.append("html");

    return formats;
}

QString RApplicationSettings::getDir(const QString &topDir, const QString &subDir)
{
    QDir dir(topDir);

    if (!dir.exists(subDir))
    {
        QString fullPath(dir.filePath(subDir));
        RLogger::info("Creating directory \'%s\'\n",fullPath.toUtf8().constData());
        if (!dir.mkpath(fullPath))
        {
            RLogger::error("Failed to create a directory \'%s\'\n",fullPath.toUtf8().constData());
        }
        else
        {
            RApplicationSettings::createdDirs.insert(QDir::cleanPath(QDir(fullPath).absolutePath()));
        }
    }
    if (!dir.cd(subDir))
    {
        RLogger::error("Failed to change to a sub-directory \'%s\' in \'%s\'\n",
                  subDir.toUtf8().constData(),
                  dir.path().toUtf8().constData());
    }

    return dir.path();
}

bool RApplicationSettings::isDirCreated(const QString &dirPath)
{
    return RApplicationSettings::createdDirs.contains(QDir::cleanPath(QDir(dirPath).absolutePath()));
}

QString RApplicationSettings::getHelpDir() const
{
    return this->value(RApplicationSettings::helpDirKey,this->findHelpDir()).toString();
}

void RApplicationSettings::setHelpDir(const QString &helpDir)
{
    this->setValue(RApplicationSettings::helpDirKey, helpDir);
}

QString RApplicationSettings::getStyle() const
{
    return this->value(RApplicationSettings::styleKey,RApplicationSettings::getDefaultStyle()).toString();
}

void RApplicationSettings::setStyle(const QString &style)
{
    QString newStyle = RApplicationSettings::getStyles().contains(style) ? style : RApplicationSettings::getDefaultStyle();
    this->setValue(RApplicationSettings::styleKey, newStyle);
    emit this->styleChanged(newStyle);
}

Qt::ColorScheme RApplicationSettings::getColorScheme() const
{
    return Qt::ColorScheme(this->value(RApplicationSettings::colorSchemeKey,int(RApplicationSettings::getDefaultColorScheme())).toInt());
}

void RApplicationSettings::setColorScheme(Qt::ColorScheme colorScheme)
{
    this->setValue(RApplicationSettings::colorSchemeKey,int(colorScheme));
    emit this->colorSchemeChanged(colorScheme);
}

QString RApplicationSettings::getLanguageCode() const
{
    return this->value(RApplicationSettings::languageKey,RApplicationSettings::getDefaultLanguageCode()).toString();
}

void RApplicationSettings::setLanguageCode(const QString &languageCode)
{
    QString newLanguageCode = RApplicationSettings::getLanguageCodes().contains(languageCode) ? languageCode : RApplicationSettings::getDefaultLanguageCode();
    this->setValue(RApplicationSettings::languageKey, newLanguageCode);
    emit this->languageChanged(newLanguageCode);
}

RApplicationSettings::Format RApplicationSettings::getFormat() const
{
    QString defaultFormatCode = RApplicationSettings::formatToCode(RApplicationSettings::getDefaultFormat());
    return RApplicationSettings::codeToFormat(this->value(RApplicationSettings::formatKey,defaultFormatCode).toString());
}

void RApplicationSettings::setFormat(Format newFormat)
{
    this->setValue(RApplicationSettings::formatKey, RApplicationSettings::formatToCode(newFormat));
    emit this->formatChanged(newFormat);
}

int RApplicationSettings::getToolbarIconSize() const
{
    return this->value(RApplicationSettings::toolbarIconSizeKey,RApplicationSettings::getDefaultToolbarIconSize()).toInt();
}

void RApplicationSettings::setToolbarIconSize(int toolbarIconSize)
{
    this->setValue(RApplicationSettings::toolbarIconSizeKey, toolbarIconSize);
    emit this->toolbarIconSizeChanged(toolbarIconSize);
}

bool RApplicationSettings::getDontUseNativeMenuBar() const
{
    if (!RApplicationSettings::isNativeMenuBarSupported())
    {
        return false;
    }
    return this->value(RApplicationSettings::dontUseNativeMenuBarKey,RApplicationSettings::getDefaultDontUseNativeMenuBar()).toBool();
}

void RApplicationSettings::setDontUseNativeMenuBar(bool dontUseNativeMenuBar)
{
    if (!RApplicationSettings::isNativeMenuBarSupported())
    {
        return;
    }
    this->setValue(RApplicationSettings::dontUseNativeMenuBarKey, dontUseNativeMenuBar);
    emit this->dontUseNativeMenuBarChanged(dontUseNativeMenuBar);
}

bool RApplicationSettings::isNativeMenuBarSupported()
{
#ifdef Q_OS_DARWIN
    return true;
#else
    return false;
#endif
}

uint RApplicationSettings::getCloudRefreshTimeout() const
{
    return this->value(RApplicationSettings::cloudRefreshTimeoutKey,RApplicationSettings::getDefaultCloudRefreshTimeout()).toUInt();
}

void RApplicationSettings::setCloudRefreshTimeout(uint cloudRefreshTimeout)
{
    this->setValue(RApplicationSettings::cloudRefreshTimeoutKey, cloudRefreshTimeout);
    emit this->cloudRefreshTimeoutChanged(cloudRefreshTimeout);
}

bool RApplicationSettings::getCloudSyncDataDirectory() const
{
    return this->value(RApplicationSettings::cloudSyncDataDirectoryKey,RApplicationSettings::getDefaultCloudSyncDataDirectory()).toBool();
}

void RApplicationSettings::setCloudSyncDataDirectory(bool cloudSyncDataDirectory)
{
    this->setValue(RApplicationSettings::cloudSyncDataDirectoryKey, cloudSyncDataDirectory);
    emit this->cloudSyncDataDirectoryChanged(cloudSyncDataDirectory);
}

QString RApplicationSettings::getCloudSyncDataCachePath() const
{
    return this->value(RApplicationSettings::cloudSyncDataCachePathKey,RApplicationSettings::getDefaultCloudSyncDataCachePath()).toString();
}

void RApplicationSettings::setCloudSyncDataCachePath(const QString &cloudSyncDataCachePath)
{
    this->setValue(RApplicationSettings::cloudSyncDataCachePathKey, cloudSyncDataCachePath);
    emit this->cloudSyncDataCachePathChanged(cloudSyncDataCachePath);
}

bool RApplicationSettings::getCloudClientCertificateRenew() const
{
    return this->value(RApplicationSettings::cloudClientCertificateRenewKey,RApplicationSettings::getDefaultCloudClientCertificateRenew()).toBool();
}

void RApplicationSettings::setCloudClientCertificateRenew(bool cloudClientCertificateRenew)
{
    this->setValue(RApplicationSettings::cloudClientCertificateRenewKey, cloudClientCertificateRenew);
    emit this->cloudClientCertificateRenewChanged(cloudClientCertificateRenew);
}

uint RApplicationSettings::getCloudClientCertificateExpiryDays() const
{
    return this->value(RApplicationSettings::cloudClientCertificateExpiryDaysKey,RApplicationSettings::getDefaultCloudClientCertificateExpiryDays()).toUInt();
}

void RApplicationSettings::setCloudClientCertificateExpiryDays(uint cloudClientCertificateExpiryDays)
{
    this->setValue(RApplicationSettings::cloudClientCertificateExpiryDaysKey, cloudClientCertificateExpiryDays);
    emit this->cloudClientCertificateExpiryDaysChanged(cloudClientCertificateExpiryDays);
}

uint RApplicationSettings::getSoftwareSendUsageInfo() const
{
    return this->value(RApplicationSettings::softwareSendUsageInfoKey,RApplicationSettings::getDefaultSoftwareSendUsageInfo()).toBool();
}

void RApplicationSettings::setSoftwareSendUsageInfo(bool cloudSendUsageInfo)
{
    this->setValue(RApplicationSettings::softwareSendUsageInfoKey, cloudSendUsageInfo);
    emit this->cloudSendUsageInfoChanged(cloudSendUsageInfo);
}

bool RApplicationSettings::getAiDataSharingConsent(const QString &serviceId) const
{
    return this->value(RApplicationSettings::aiDataSharingConsentKey + "/" + serviceId,false).toBool();
}

void RApplicationSettings::setAiDataSharingConsent(const QString &serviceId, bool consent)
{
    this->setValue(RApplicationSettings::aiDataSharingConsentKey + "/" + serviceId, consent);
}

bool RApplicationSettings::hasAiDataSharingConsent() const
{
    const QString prefix = RApplicationSettings::aiDataSharingConsentKey + "/";
    for (const QString &key : this->allKeys())
    {
        if (key.startsWith(prefix) && this->value(key).toBool())
        {
            return true;
        }
    }
    return false;
}

void RApplicationSettings::clearAiDataSharingConsent()
{
    this->remove(RApplicationSettings::aiDataSharingConsentKey);
}

bool RApplicationSettings::getSoftwareCheckUpdates() const
{
    return this->value(RApplicationSettings::softwareCheckUpdatesKey,RApplicationSettings::getDefaultSoftwareCheckUpdates()).toBool();
}

void RApplicationSettings::setSoftwareCheckUpdates(bool checkSoftwareUpdates)
{
    this->setValue(RApplicationSettings::softwareCheckUpdatesKey, checkSoftwareUpdates);
    emit this->cloudSendUsageInfoChanged(checkSoftwareUpdates);
}

RHttpProxySettings RApplicationSettings::getProxySettings() const
{
    RHttpProxySettings proxySettings;

    proxySettings.setType(RHttpProxySettings::Type(this->value(RApplicationSettings::proxyTypeKey,RHttpProxySettings::SystemProxy).toInt()));
    proxySettings.setHost(this->value(RApplicationSettings::proxyHostKey,QString()).toString());
    proxySettings.setPort(this->value(RApplicationSettings::proxyPortKey,80).toUInt());
    proxySettings.setUser(this->value(RApplicationSettings::proxyUserKey,QString()).toString());
    proxySettings.setPassword(this->value(RApplicationSettings::proxyPasswordKey,QString()).toString());

    return proxySettings;
}

void RApplicationSettings::setProxySettings(const RHttpProxySettings &proxySettings)
{
    this->setValue(RApplicationSettings::proxyTypeKey, proxySettings.getType());
    this->setValue(RApplicationSettings::proxyHostKey, proxySettings.getHost());
    this->setValue(RApplicationSettings::proxyPortKey, proxySettings.getPort());
    this->setValue(RApplicationSettings::proxyUserKey, proxySettings.getUser());
    this->setValue(RApplicationSettings::proxyPasswordKey, proxySettings.getPassword());
    emit this->proxySettingsChanged(proxySettings);
}

QString RApplicationSettings::getUserFullName() const
{
    return this->value(RApplicationSettings::userFullNameKey,QString()).toString();
}

void RApplicationSettings::setUserFullName(const QString &userFullName)
{
    this->setValue(RApplicationSettings::userFullNameKey, userFullName);
}

QString RApplicationSettings::getUserEmail() const
{
    return this->value(RApplicationSettings::userEmailKey,QString()).toString();
}

void RApplicationSettings::setUserEmail(const QString &userEmail)
{
    this->setValue(RApplicationSettings::userEmailKey, userEmail);
}

QString RApplicationSettings::getUserTerritory() const
{
    return this->value(RApplicationSettings::userTerritoryKey,RApplicationSettings::getDefaultUserTerritory()).toString();
}

void RApplicationSettings::setUserTerritory(const QString &userTerritory)
{
    this->setValue(RApplicationSettings::userTerritoryKey, userTerritory);
}

QString RApplicationSettings::getOpensslToolPath() const
{
    return this->value(RApplicationSettings::opensslToolPathKey,RApplicationSettings::getDefaultOpensslToolPath()).toString();
}

void RApplicationSettings::setOpensslToolPath(const QString &opensslToolPath)
{
    this->setValue(RApplicationSettings::opensslToolPathKey, opensslToolPath);
}

QString RApplicationSettings::getOpensslConfPath() const
{
    return this->value(RApplicationSettings::opensslConfPathKey,RApplicationSettings::findOpensslConfPath()).toString();
}

void RApplicationSettings::setOpensslConfPath(const QString &opensslConfPath)
{
    this->setValue(RApplicationSettings::opensslConfPathKey, opensslConfPath);
}

QString RApplicationSettings::getHomeDir()
{
    return QStandardPaths::writableLocation(QStandardPaths::HomeLocation);
}

bool RApplicationSettings::isSandboxed()
{
#ifdef Q_OS_DARWIN
    // Set by macOS for every process running inside an App Sandbox container.
    return qEnvironmentVariableIsSet("APP_SANDBOX_CONTAINER_ID");
#else
    return false;
#endif
}

QString RApplicationSettings::getAppHomeDir()
{
    // Sandboxed application has no write access to the user's Documents directory
    // (the container's Documents is only a link to it), therefore the application
    // home directory is placed into Application Support inside the container.
    QStandardPaths::StandardLocation topLocation = RApplicationSettings::isSandboxed()
                                                   ? QStandardPaths::GenericDataLocation
                                                   : QStandardPaths::DocumentsLocation;
    return RApplicationSettings::getDir(RApplicationSettings::getDir(QStandardPaths::writableLocation(topLocation),RVendor::familyName()),RVendor::shortName());
}

QString RApplicationSettings::getAppDataDir(const QString &subDir)
{
    return RApplicationSettings::getDir(RApplicationSettings::getAppHomeDir(),subDir);
}

QString RApplicationSettings::getAppLocalDir()
{
    if (RApplicationSettings::isSandboxed())
    {
        // Sandboxed application home directory is already local (Application Support inside the container).
        return RApplicationSettings::getAppHomeDir();
    }
    return RApplicationSettings::getDir(RApplicationSettings::getDir(QStandardPaths::writableLocation(QStandardPaths::GenericDataLocation),RVendor::familyName()),RVendor::shortName());
}

QString RApplicationSettings::getAppLocalDataDir(const QString &subDir)
{
    return RApplicationSettings::getDir(RApplicationSettings::getAppLocalDir(),subDir);
}

QString RApplicationSettings::getDataDir()
{
    return RApplicationSettings::getAppDataDir("data");
}

QString RApplicationSettings::getCertDir()
{
    // Private keys and certificates belong to this device only.
    return RApplicationSettings::getAppLocalDataDir("cert");
}

QString RApplicationSettings::getDocDir()
{
    return RApplicationSettings::getAppDataDir("doc");
}

QString RApplicationSettings::getEtcDir()
{
    return RApplicationSettings::getAppDataDir("etc");
}

QString RApplicationSettings::getLogDir()
{
    // Logs describe this device only.
    return RApplicationSettings::getAppLocalDataDir("log");
}

QString RApplicationSettings::getTmpDir()
{
    // Temporary files (lock file, cloud sync cache, ...) describe this device only.
    return RApplicationSettings::getAppLocalDataDir("tmp");
}

QString RApplicationSettings::getSessionDir()
{
    // Sessions refer to private keys and certificates of this device.
    return RApplicationSettings::getAppLocalDataDir("session");
}

//! Replace old directory prefix in all string values of given JSON value.
static QJsonValue replaceJsonPathPrefix(const QJsonValue &value, const QString &oldPrefix, const QString &newPrefix, bool &changed)
{
    if (value.isString())
    {
        QString path = value.toString();
        if (path == oldPrefix || path.startsWith(oldPrefix + QLatin1Char('/')))
        {
            changed = true;
            return QJsonValue(newPrefix + path.mid(oldPrefix.length()));
        }
        return value;
    }
    if (value.isObject())
    {
        QJsonObject object = value.toObject();
        for (auto it = object.begin(); it != object.end(); ++it)
        {
            it.value() = replaceJsonPathPrefix(it.value(),oldPrefix,newPrefix,changed);
        }
        return object;
    }
    if (value.isArray())
    {
        QJsonArray array = value.toArray();
        for (qsizetype i = 0; i < array.size(); i++)
        {
            array[i] = replaceJsonPathPrefix(array.at(i),oldPrefix,newPrefix,changed);
        }
        return array;
    }
    return value;
}

//! Copy all files from old directory to new one if new one is empty.
//! Return true if files were copied.
static bool copyDirIfEmpty(const QString &oldDirPath, const QString &newDirPath)
{
    QDir oldDir(oldDirPath);
    QDir newDir(newDirPath);

    if (!oldDir.exists() || oldDir.isEmpty() || !newDir.isEmpty())
    {
        return false;
    }

    RLogger::info("Copying directory \'%s\' to \'%s\'\n",oldDirPath.toUtf8().constData(),newDirPath.toUtf8().constData());

    QDirIterator it(oldDirPath,QDir::Files | QDir::Hidden | QDir::NoDotAndDotDot,QDirIterator::Subdirectories);
    while (it.hasNext())
    {
        QString oldFilePath = it.next();
        QString newFilePath = newDir.absoluteFilePath(oldDir.relativeFilePath(oldFilePath));

        if (!QDir().mkpath(QFileInfo(newFilePath).absolutePath()))
        {
            RLogger::error("Failed to create a directory \'%s\'\n",QFileInfo(newFilePath).absolutePath().toUtf8().constData());
            continue;
        }
        if (!QFile::copy(oldFilePath,newFilePath))
        {
            RLogger::error("Failed to copy file \'%s\' to \'%s\'\n",oldFilePath.toUtf8().constData(),newFilePath.toUtf8().constData());
            continue;
        }
        // Keep permissions (private keys must stay readable by the owner only).
        QFile::setPermissions(newFilePath,QFile::permissions(oldFilePath));
    }
    return true;
}

void RApplicationSettings::migrateLocalDataDirs()
{
    QString homeDir = QDir::cleanPath(RApplicationSettings::getAppHomeDir());
    QString localDir = QDir::cleanPath(RApplicationSettings::getAppLocalDir());

    QString newCertDir = QDir::cleanPath(RApplicationSettings::getCertDir());
    QString newSessionDir = QDir::cleanPath(RApplicationSettings::getSessionDir());

    // Certificates and sessions are readable by the owner only.
    const QFile::Permissions ownerOnly = QFile::ReadOwner | QFile::WriteOwner | QFile::ExeOwner;
    QFile::setPermissions(newCertDir,ownerOnly);
    QFile::setPermissions(newSessionDir,ownerOnly);

    if (homeDir == localDir)
    {
        // Application home directory is already local (sandboxed application).
        return;
    }

    // Do not create old directories - only existing ones are migrated.
    QString oldCertDir = QDir(homeDir).absoluteFilePath("cert");
    QString oldSessionDir = QDir(homeDir).absoluteFilePath("session");

    copyDirIfEmpty(oldCertDir,newCertDir);

    if (copyDirIfEmpty(oldSessionDir,newSessionDir))
    {
        // Session files refer to certificates in the old directory.
        QDirIterator it(newSessionDir,{"*.json"},QDir::Files,QDirIterator::Subdirectories);
        while (it.hasNext())
        {
            QString filePath = it.next();
            QFile file(filePath);
            if (!file.open(QIODevice::ReadOnly))
            {
                continue;
            }
            QJsonParseError parseError;
            QJsonDocument document = QJsonDocument::fromJson(file.readAll(),&parseError);
            file.close();
            if (parseError.error != QJsonParseError::NoError)
            {
                continue;
            }

            bool changed = false;
            QJsonValue value = replaceJsonPathPrefix(document.isArray() ? QJsonValue(document.array()) : QJsonValue(document.object()),oldCertDir,newCertDir,changed);
            if (!changed)
            {
                continue;
            }

            QFile::Permissions permissions = file.permissions();
            if (!file.open(QIODevice::WriteOnly | QIODevice::Truncate))
            {
                RLogger::error("Failed to update certificate paths in session file \'%s\'\n",filePath.toUtf8().constData());
                continue;
            }
            file.write(value.isArray() ? QJsonDocument(value.toArray()).toJson() : QJsonDocument(value.toObject()).toJson());
            file.close();
            file.setPermissions(permissions);
            RLogger::info("Certificate paths in session file \'%s\' were moved to \'%s\'\n",filePath.toUtf8().constData(),newCertDir.toUtf8().constData());
        }
    }
}

QStringList RApplicationSettings::getStyles()
{
    QStringList styles = QStyleFactory::keys();
    // styles.append(RApplicationSettings::Style::FusionDark);
    // styles.append(RApplicationSettings::Style::FusionRange);
    // styles.append(RApplicationSettings::Style::WindowsDark);
    styles.sort();
    return styles;
}

QList<Qt::ColorScheme> RApplicationSettings::getColorSchemes()
{
    QList<Qt::ColorScheme> colorSchemes;
    colorSchemes.append(Qt::ColorScheme::Unknown);
    colorSchemes.append(Qt::ColorScheme::Light);
    colorSchemes.append(Qt::ColorScheme::Dark);
    return colorSchemes;
}

QStringList RApplicationSettings::getLanguageCodes()
{
    QStringList languageCodes;
    languageCodes.append(RApplicationSettings::Language::Cs::Code);
    languageCodes.append(RApplicationSettings::Language::De::Code);
    languageCodes.append(RApplicationSettings::Language::En::Code);
    languageCodes.append(RApplicationSettings::Language::Es::Code);
    languageCodes.append(RApplicationSettings::Language::Fr::Code);
    languageCodes.append(RApplicationSettings::Language::It::Code);
    languageCodes.append(RApplicationSettings::Language::Pl::Code);
    languageCodes.append(RApplicationSettings::Language::Sk::Code);
    languageCodes.append(RApplicationSettings::Language::Uk::Code);
    return languageCodes;
}

QStringList RApplicationSettings::getLanguageNames()
{
    QStringList languageNames;
    languageNames.append(RApplicationSettings::Language::Cs::Name);
    languageNames.append(RApplicationSettings::Language::De::Name);
    languageNames.append(RApplicationSettings::Language::En::Name);
    languageNames.append(RApplicationSettings::Language::Es::Name);
    languageNames.append(RApplicationSettings::Language::Fr::Name);
    languageNames.append(RApplicationSettings::Language::It::Name);
    languageNames.append(RApplicationSettings::Language::Pl::Name);
    languageNames.append(RApplicationSettings::Language::Sk::Name);
    languageNames.append(RApplicationSettings::Language::Uk::Name);
    return languageNames;
}

QString RApplicationSettings::languageNameToCode(const QString &languageName)
{
    if (languageName == RApplicationSettings::Language::En::Name)
    {
        return RApplicationSettings::Language::En::Code;
    }
    else if (languageName == RApplicationSettings::Language::Uk::Name)
    {
        return RApplicationSettings::Language::Uk::Code;
    }
    else if (languageName == RApplicationSettings::Language::Sk::Name)
    {
        return RApplicationSettings::Language::Sk::Code;
    }
    else if (languageName == RApplicationSettings::Language::Cs::Name)
    {
        return RApplicationSettings::Language::Cs::Code;
    }
    else if (languageName == RApplicationSettings::Language::De::Name)
    {
        return RApplicationSettings::Language::De::Code;
    }
    else if (languageName == RApplicationSettings::Language::It::Name)
    {
        return RApplicationSettings::Language::It::Code;
    }
    else if (languageName == RApplicationSettings::Language::Fr::Name)
    {
        return RApplicationSettings::Language::Fr::Code;
    }
    else if (languageName == RApplicationSettings::Language::Es::Name)
    {
        return RApplicationSettings::Language::Es::Code;
    }
    else if (languageName == RApplicationSettings::Language::Pl::Name)
    {
        return RApplicationSettings::Language::Pl::Code;
    }
    return RApplicationSettings::getDefaultLanguageCode();
}

QLocale::Language RApplicationSettings::languageCodeToLanguage(const QString &languageCode)
{
    if (languageCode == RApplicationSettings::Language::En::Code)
    {
        return QLocale::C;
    }
    else if (languageCode == RApplicationSettings::Language::Uk::Code)
    {
        return QLocale::Ukrainian;
    }
    else if (languageCode == RApplicationSettings::Language::Sk::Code)
    {
        return QLocale::Slovak;
    }
    else if (languageCode == RApplicationSettings::Language::Cs::Code)
    {
        return QLocale::Czech;
    }
    else if (languageCode == RApplicationSettings::Language::De::Code)
    {
        return QLocale::German;
    }
    else if (languageCode == RApplicationSettings::Language::It::Code)
    {
        return QLocale::Italian;
    }
    else if (languageCode == RApplicationSettings::Language::Fr::Code)
    {
        return QLocale::French;
    }
    else if (languageCode == RApplicationSettings::Language::Es::Code)
    {
        return QLocale::Spanish;
    }
    else if (languageCode == RApplicationSettings::Language::Pl::Code)
    {
        return QLocale::Polish;
    }
    return QLocale::C;
}

RApplicationSettings::Format RApplicationSettings::codeToFormat(const QString &code)
{
    if (code == "language")
    {
        return Format::Language;
    }
    else if (code == "posix")
    {
        return Format::C;
    }
    else
    {
        return Format::System;
    }
}

QString RApplicationSettings::formatToCode(Format format)
{
    switch (format)
    {
        case Language: return "language";
        case C: return "posix";
        case System:
        default:  return "system";
    }
}

QString RApplicationSettings::formatToName(Format format)
{
    switch (format)
    {
        case Language: return tr("Language");
        case C: return tr("POSIX");
        case System:
        default:  return tr("System");
    }
}

QString RApplicationSettings::getDefaultStyle()
{
    return RApplicationSettings::getStyles().at(0);
}

Qt::ColorScheme RApplicationSettings::getDefaultColorScheme()
{
    return Qt::ColorScheme::Unknown;
}

QString RApplicationSettings::getDefaultLanguageCode()
{
    return RApplicationSettings::getLanguageCodes().at(0);
}

RApplicationSettings::Format RApplicationSettings::getDefaultFormat()
{
    return RApplicationSettings::Format::System;
}

int RApplicationSettings::getDefaultToolbarIconSize()
{
    return 32;
}

bool RApplicationSettings::getDefaultDontUseNativeMenuBar()
{
    return false;
}

uint RApplicationSettings::getDefaultCloudRefreshTimeout()
{
    return 60000;
}

bool RApplicationSettings::getDefaultCloudSyncDataDirectory()
{
    return false;
}

QString RApplicationSettings::getDefaultCloudSyncDataCachePath()
{
    QDir tmpDir(RApplicationSettings::getTmpDir());
    return tmpDir.absoluteFilePath("cloud-sync-cache.json");
}

bool RApplicationSettings::getDefaultCloudClientCertificateRenew()
{
    return false;
}

uint RApplicationSettings::getDefaultCloudClientCertificateExpiryDays()
{
    return 30;
}

bool RApplicationSettings::getDefaultSoftwareSendUsageInfo()
{
#ifdef STORE_BUILD
    // Store guidelines require consent before any data is collected, therefore
    // the usage information is sent only after the user has turned it on.
    return false;
#else
    return true;
#endif
}

bool RApplicationSettings::getDefaultSoftwareCheckUpdates()
{
    return true;
}

const QString RApplicationSettings::getDefaultUserTerritory()
{
    return QLocale::territoryToCode(QLocale::system().territory()).toUpper();
}

const QString RApplicationSettings::getDefaultPrivateKeyPath()
{
    QDir certDir(RApplicationSettings::getCertDir());
    return certDir.absoluteFilePath("private-key.pem");
}

const QString RApplicationSettings::getDefaultCsrPath()
{
    QDir certDir(RApplicationSettings::getCertDir());
    return certDir.absoluteFilePath("csr.pem");
}

const QString RApplicationSettings::getDefaultCertificatePath()
{
    QDir certDir(RApplicationSettings::getCertDir());
    return certDir.absoluteFilePath("certificate.pem");
}

const QString RApplicationSettings::getDefaultCaCertificatePath()
{
    QDir certDir(RApplicationSettings::getCertDir());
    return certDir.absoluteFilePath("ca-certificate.pem");
}

const QString RApplicationSettings::getDefaultOpensslToolPath()
{
    QStringList appLocations = QStandardPaths::standardLocations(QStandardPaths::ApplicationsLocation);
    appLocations.append(QCoreApplication::applicationDirPath());
    QString executable = QStandardPaths::findExecutable("openssl",appLocations);
    if (executable.isEmpty())
    {
        executable = QStandardPaths::findExecutable("openssl");
    }
    return executable;
}

QColor RApplicationSettings::getDefaultBackgroundColor(const QString &style)
{
    if (QGuiApplication::styleHints()->colorScheme() == Qt::ColorScheme::Dark)
    {
        return QColor(53,53,53);
    }
    else
    {
        return QColor(34,68,102);
    }
}

QString RApplicationSettings::buildFilePathWithTimestamp(const QString &filePath, const QDateTime &dateTime)
{
    QString timeStamp = dateTime.toString("yyyyMMdd_hhmmss");
    QFileInfo fileInfo(filePath);
    QDir fileDir(fileInfo.absolutePath());
    return fileDir.absoluteFilePath(QString("%1-%2.%3").arg(timeStamp,fileInfo.baseName(),fileInfo.completeSuffix()));
}
