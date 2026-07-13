// This is the source code of PurrGram for Desktop.
//
// We do not and cannot prevent the use of our code,
// but be respectful and credit the original author.
//
// Copyright @Radolyn, 2026
#pragma once

#include <QString>
#include <QStringList>
#include <QList>

namespace PurrStacktraceDetector {

struct StacktraceMatch {
	QString filePath;
	QString fileName;
	int line = 0;
	QString raw; // original matched text, e.g. "main.cpp:42"
};

// Detect file:line patterns in text.
// Supported extensions: .cpp .h .hpp .c .cc .cxx .py .js .ts .tsx .jsx
//   .rs .go .java .kt .swift .rb .php .cs .lua .sh .bash .yaml .yml .json .xml .md
// Pattern: filename.ext:line  or  path/to/file.ext:line
[[nodiscard]] QList<StacktraceMatch> detect(const QString &text);

// Get list of available IDEs on this system (VS Code, VS, etc).
struct IdeInfo {
	QString name;       // "VS Code", "Visual Studio"
	QString command;    // executable path
	QStringList args;   // base args
};
[[nodiscard]] QList<IdeInfo> availableIdes();

// Open file:line in given IDE. Returns true on success.
bool openInIde(const IdeInfo &ide, const QString &filePath, int line);

// Open file:line in default IDE (first available).
// Returns name of IDE used, or empty string on failure.
QString openInDefaultIde(const QString &filePath, int line);

// Resolve a relative file path by searching within workspaceRoot.
// Returns absolute path if found, empty string otherwise.
[[nodiscard]] QString resolveInWorkspace(
	const QString &relativePath,
	const QString &workspaceRoot);

// Open a stacktrace match in IDE.
// If filePath is absolute -> open directly.
// If relative + workspaceRoot configured -> search workspace, open if found.
// If relative + not found -> copy "file:line" to clipboard, return "Clipboard".
// Returns IDE name, "Clipboard", or empty on failure.
QString openMatch(
	const QString &filePath,
	int line,
	const QString &workspaceRoot);

// Resolve a relative file path by searching within workspaceRoot.
// Returns absolute path if found, empty string otherwise.
[[nodiscard]] QString resolveInWorkspace(
	const QString &relativePath,
	const QString &workspaceRoot);

// Open a stacktrace match in IDE.
// If filePath is absolute → open directly.
// If relative + workspaceRoot configured → search workspace, open if found.
// If relative + not found → copy "file:line" to clipboard, return "Clipboard".
// Returns IDE name, "Clipboard", or empty on failure.
QString openMatch(
	const QString &filePath,
	int line,
	const QString &workspaceRoot);

} // namespace PurrStacktraceDetector
