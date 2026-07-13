// This is the source code of PurrGram for Desktop.
//
// We do not and cannot prevent the use of our code,
// but be respectful and credit the original author.
//
// Copyright @Radolyn, 2026
#include "purr/features/stacktrace_detector/purr_stacktrace_detector.h"

#include <QRegularExpression>
#include <QFileInfo>
#include <QProcess>
#include <QDesktopServices>
#include <QUrl>
#include <QDir>
#include <QDirIterator>
#include <QSet>
#include <QFileInfo>
#include <QGuiApplication>
#include <QClipboard>

namespace PurrStacktraceDetector {

// file.ext:line — optional Windows drive prefix, relative or absolute paths.
static const QRegularExpression kPattern(
	QStringLiteral(
		"\\b((?:[a-zA-Z]:)?[a-zA-Z0-9_\\-./\\\\]+\\.(?:cpp|h|hpp|c|cc|cxx|py|js|ts|tsx|jsx|"
		"rs|go|java|kt|swift|rb|php|cs|lua|sh|bash|yaml|yml|json|xml|md)):(\\d{1,6})\\b"),
	QRegularExpression::CaseInsensitiveOption);

QList<StacktraceMatch> detect(const QString &text) {
	QList<StacktraceMatch> result;
	if (text.trimmed().isEmpty()) {
		return result;
	}
	QSet<QString> seen;
	auto it = kPattern.globalMatch(text);
	while (it.hasNext()) {
		const auto match = it.next();
		StacktraceMatch m;
		m.raw = match.captured(0);
		m.filePath = match.captured(1).trimmed();
		m.fileName = QFileInfo(m.filePath).fileName();
		m.line = match.captured(2).toInt();
		// dedupe by filePath+line
		const auto key = m.filePath + u":"_q + QString::number(m.line);
		if (!seen.contains(key)) {
			seen.insert(key);
			result.append(m);
		}
	}
	return result;
}

namespace {

QString findExecutable(const QStringList &paths) {
	for (const auto &p : paths) {
		QFileInfo info(p);
		if (info.exists() && info.isExecutable()) {
			return p;
		}
	}
	return {};
}

} // namespace

QList<IdeInfo> availableIdes() {
	QList<IdeInfo> ides;

	// VS Code (user install, system install, Insiders)
	auto vscode = findExecutable({
		u"C:/Users/"_q + qgetenv("USERNAME") + u"/AppData/Local/Programs/Microsoft VS Code/bin/code.cmd"_q,
		u"C:/Program Files/Microsoft VS Code/bin/code.cmd"_q,
		u"C:/Program Files (x86)/Microsoft VS Code/bin/code.cmd"_q,
		u"C:/Users/"_q + qgetenv("USERNAME") + u"/AppData/Local/Programs/Microsoft VS Code Insiders/bin/code-cmd.cmd"_q,
	});
	if (!vscode.isEmpty()) {
		IdeInfo info;
		info.name = u"VS Code"_q;
		info.command = vscode;
		info.args = QStringList{ u"--goto"_q };
		ides.append(info);
	}

	// Visual Studio (devenv)
	auto devenv = findExecutable({
		u"C:/Program Files/Microsoft Visual Studio/18/Community/Common7/IDE/devenv.exe"_q,
		u"C:/Program Files/Microsoft Visual Studio/17/Community/Common7/IDE/devenv.exe"_q,
		u"C:/Program Files/Microsoft Visual Studio/2022/Community/Common7/IDE/devenv.exe"_q,
		u"C:/Program Files (x86)/Microsoft Visual Studio/2019/Community/Common7/IDE/devenv.exe"_q,
	});
	if (!devenv.isEmpty()) {
		IdeInfo info;
		info.name = u"Visual Studio"_q;
		info.command = devenv;
		info.args = QStringList{ u"/Edit"_q };
		ides.append(info);
	}

	// Notepad++
	auto npp = findExecutable({
		u"C:/Program Files/Notepad++/notepad++.exe"_q,
		u"C:/Program Files (x86)/Notepad++/notepad++.exe"_q,
	});
	if (!npp.isEmpty()) {
		IdeInfo info;
		info.name = u"Notepad++"_q;
		info.command = npp;
		info.args = QStringList{ u"-n"_q };
		ides.append(info);
	}

	return ides;
}

bool openInIde(const IdeInfo &ide, const QString &filePath, int line) {
	if (ide.command.isEmpty() || filePath.isEmpty()) {
		return false;
	}
	QStringList args = ide.args;
	args.append(filePath);
	// VS Code: --goto file:line:col
	// VS: /Edit file then line not supported via CLI well, just open file
	// Notepad++: -n[line]
	if (ide.name == u"VS Code"_q) {
		// Replace last arg (file) with file:line
		args[args.size() - 1] = filePath + u":"_q + QString::number(line);
	} else if (ide.name == u"Notepad++"_q) {
		args.append(u"-"_q + QString::number(line));
	}
	return QProcess::startDetached(ide.command, args);
}

QString openInDefaultIde(const QString &filePath, int line) {
	const auto ides = availableIdes();
	if (ides.isEmpty()) {
		// Fallback: system default app for the file
		const auto url = QUrl::fromLocalFile(filePath);
		if (QDesktopServices::openUrl(url)) {
			return u"System default"_q;
		}
		return {};
	}
	const auto &ide = ides.first();
	if (openInIde(ide, filePath, line)) {
		return ide.name;
	}
	return {};
}

// Resolve a relative path by searching within workspaceRoot recursively.
QString resolveInWorkspace(const QString &relativePath, const QString &workspaceRoot) {
	if (workspaceRoot.isEmpty() || relativePath.isEmpty()) {
		return {};
	}
	const auto info = QFileInfo(relativePath);
	const auto fileName = info.fileName();
	if (fileName.isEmpty()) {
		return {};
	}
	// Search recursively for file with matching name.
	// If relativePath has subdirs, match full relative path; else just filename.
	QDirIterator it(workspaceRoot, QStringList() << fileName, QDir::Files, QDirIterator::Subdirectories);
	while (it.hasNext()) {
		const auto candidate = it.next();
		const auto candidateInfo = QFileInfo(candidate);
		// If relativePath is just a filename, match by filename.
		if (info.path().isEmpty() || info.path() == ".") {
			if (candidateInfo.fileName() == fileName) {
				return QDir::toNativeSeparators(candidate);
			}
		} else {
			// Match by suffix (relativePath ends with candidate's path relative to root)
			const auto rel = QDir(workspaceRoot).relativeFilePath(candidate);
			if (rel.endsWith(relativePath, Qt::CaseInsensitive)) {
				return QDir::toNativeSeparators(candidate);
			}
		}
	}
	return {};
}

QString openMatch(const QString &filePath, int line, const QString &workspaceRoot) {
	if (filePath.isEmpty()) {
		return {};
	}
	const auto info = QFileInfo(filePath);
	// Case 1: absolute path that exists
	if (info.isAbsolute() && info.exists()) {
		const auto ide = openInDefaultIde(filePath, line);
		return ide.isEmpty() ? u"System default"_q : ide;
	}
	// Case 2: relative path + workspaceRoot configured
	if (!workspaceRoot.isEmpty()) {
		const auto resolved = resolveInWorkspace(filePath, workspaceRoot);
		if (!resolved.isEmpty()) {
			const auto ide = openInDefaultIde(resolved, line);
			return ide.isEmpty() ? u"System default"_q : ide;
		}
	}
	// Case 3: fallback — copy "file:line" to clipboard
	const auto clip = filePath + u":"_q + QString::number(line);
	QGuiApplication::clipboard()->setText(clip);
	return u"Clipboard"_q;
}

} // namespace PurrStacktraceDetector
