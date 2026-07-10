// This is the source code of PurrGram for Desktop.
//
// We do not and cannot prevent the use of our code,
// but be respectful and credit the original author.
//
// Copyright @Radolyn, 2026
#pragma once

class QString;
class QStringList;

namespace PurrLinkExtractor {

struct ExtractedLinks {
	QStringList urls;
	QStringList emails;
	QStringList evmAddresses;
	QStringList solanaAddresses;
	QStringList phoneNumbers;
	QStringList txHashes; // EVM tx hash: 0x + 64 hex
	QStringList solTxSignatures; // Solana: 88 base58

	[[nodiscard]] bool isEmpty() const {
		return urls.isEmpty()
			&& emails.isEmpty()
			&& evmAddresses.isEmpty()
			&& solanaAddresses.isEmpty()
			&& phoneNumbers.isEmpty()
			&& txHashes.isEmpty()
			&& solTxSignatures.isEmpty();
	}

	[[nodiscard]] int totalCount() const {
		return urls.size()
			+ emails.size()
			+ evmAddresses.size()
			+ solanaAddresses.size()
			+ phoneNumbers.size()
			+ txHashes.size()
			+ solTxSignatures.size();
	}

	[[nodiscard]] QStringList all() const;
};

// Extract all links/addresses from text.
[[nodiscard]] ExtractedLinks extract(const QString &text);

// Format extracted links into a single text block for clipboard.
[[nodiscard]] QString formatForClipboard(const ExtractedLinks &links);

} // namespace PurrLinkExtractor
