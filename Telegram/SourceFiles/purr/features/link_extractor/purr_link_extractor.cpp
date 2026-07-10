// This is the source code of PurrGram for Desktop.
//
// We do not and cannot prevent the use of our code,
// but be respectful and credit the original author.
//
// Copyright @Radolyn, 2026
#include "purr/features/link_extractor/purr_link_extractor.h"

#include <QRegularExpression>
#include <QSet>

namespace PurrLinkExtractor {

QStringList ExtractedLinks::all() const {
	QStringList result;
	result.append(urls);
	result.append(emails);
	result.append(evmAddresses);
	result.append(solanaAddresses);
	result.append(txHashes);
	result.append(solTxSignatures);
	result.append(phoneNumbers);
	return result;
}

// URL: http(s):// or telegram.me or t.me
static const QRegularExpression kUrlPattern(
	QStringLiteral(
		"\\b(?:https?://|telegram\\.me/|t\\.me/|www\\.)[\\w\\-._~:/?#\\[\\]@!$&'()*+,;=%]+"),
	QRegularExpression::CaseInsensitiveOption);

// Email
static const QRegularExpression kEmailPattern(
	QStringLiteral("\\b[a-zA-Z0-9._%+\\-]+@[a-zA-Z0-9.\\-]+\\.[a-zA-Z]{2,}\\b"));

// EVM address: 0x + 40 hex
static const QRegularExpression kEvmAddressPattern(
	QStringLiteral("\\b0x[0-9a-fA-F]{40}\\b"));

// EVM tx hash: 0x + 64 hex
static const QRegularExpression kEvmTxHashPattern(
	QStringLiteral("\\b0x[0-9a-fA-F]{64}\\b"));

// Solana address: 32-44 base58
static const QRegularExpression kSolanaAddressPattern(
	QStringLiteral("\\b[1-9A-HJ-NP-Za-km-z]{32,44}\\b"));

// Solana tx signature: 88 base58
static const QRegularExpression kSolTxSignaturePattern(
	QStringLiteral("\\b[1-9A-HJ-NP-Za-km-z]{88}\\b"));

// Phone: +XX with 7-15 digits
static const QRegularExpression kPhonePattern(
	QStringLiteral("\\+\\d{1,3}[\\s\\-]?\\(?\\d{1,4}\\)?[\\s\\-]?\\d{3,4}[\\s\\-]?\\d{3,4}"));

namespace {

QStringList dedupe(const QStringList &input) {
	QStringList result;
	QSet<QString> seen;
	for (const auto &s : input) {
		if (!seen.contains(s)) {
			seen.insert(s);
			result.append(s);
		}
	}
	return result;
}

QStringList extractAll(const QString &text, const QRegularExpression &re) {
	QStringList result;
	auto it = re.globalMatch(text);
	while (it.hasNext()) {
		const auto match = it.next();
		result.append(match.captured(0).trimmed());
	}
	return dedupe(result);
}

} // namespace

ExtractedLinks extract(const QString &text) {
	ExtractedLinks result;
	if (text.trimmed().isEmpty()) {
		return result;
	}

	result.urls = extractAll(text, kUrlPattern);
	result.emails = extractAll(text, kEmailPattern);
	// Tx hash is 0x+64, address is 0x+40 — extract tx first, then filter addresses to exclude tx hashes
	const auto txHashes = extractAll(text, kEvmTxHashPattern);
	result.txHashes = txHashes;
	const auto allEvm = extractAll(text, kEvmAddressPattern);
	QStringList evmAddresses;
	for (const auto &addr : allEvm) {
		if (!txHashes.contains(addr)) {
			evmAddresses.append(addr);
		}
	}
	result.evmAddresses = dedupe(evmAddresses);
	// Solana tx signature (88 chars) first, then addresses (32-44) excluding signatures
	const auto solTx = extractAll(text, kSolTxSignaturePattern);
	result.solTxSignatures = solTx;
	const auto allSol = extractAll(text, kSolanaAddressPattern);
	QStringList solAddresses;
	for (const auto &addr : allSol) {
		if (!solTx.contains(addr) && addr.length() <= 44) {
			solAddresses.append(addr);
		}
	}
	result.solanaAddresses = dedupe(solAddresses);
	result.phoneNumbers = extractAll(text, kPhonePattern);
	return result;
}

QString formatForClipboard(const ExtractedLinks &links) {
	if (links.isEmpty()) {
		return {};
	}
	QString out;
	if (!links.urls.isEmpty()) {
		out += u"URLs:\n"_q;
		for (const auto &u : links.urls) {
			out += u"  "_q + u + u"\n"_q;
		}
	}
	if (!links.emails.isEmpty()) {
		out += u"\nEmails:\n"_q;
		for (const auto &e : links.emails) {
			out += u"  "_q + e + u"\n"_q;
		}
	}
	if (!links.evmAddresses.isEmpty()) {
		out += u"\nEVM addresses:\n"_q;
		for (const auto &a : links.evmAddresses) {
			out += u"  "_q + a + u"\n"_q;
		}
	}
	if (!links.solanaAddresses.isEmpty()) {
		out += u"\nSolana addresses:\n"_q;
		for (const auto &a : links.solanaAddresses) {
			out += u"  "_q + a + u"\n"_q;
		}
	}
	if (!links.txHashes.isEmpty()) {
		out += u"\nEVM tx hashes:\n"_q;
		for (const auto &h : links.txHashes) {
			out += u"  "_q + h + u"\n"_q;
		}
	}
	if (!links.solTxSignatures.isEmpty()) {
		out += u"\nSolana tx signatures:\n"_q;
		for (const auto &s : links.solTxSignatures) {
			out += u"  "_q + s + u"\n"_q;
		}
	}
	if (!links.phoneNumbers.isEmpty()) {
		out += u"\nPhone numbers:\n"_q;
		for (const auto &p : links.phoneNumbers) {
			out += u"  "_q + p + u"\n"_q;
		}
	}
	return out;
}

} // namespace PurrLinkExtractor
