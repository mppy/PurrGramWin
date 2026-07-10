// This is the source code of PurrGram for Desktop.
//
// We do not and cannot prevent the use of our code,
// but be respectful and credit the original author.
//
// Copyright @Radolyn, 2026
#pragma once

#include "data/data_peer_id.h"

namespace PurrSecretRedactor {

// Detect sensitive content in a text string.
// Returns list of human-readable findings (empty = clean).
[[nodiscard]] QStringList scanText(const QString &text);

// Returns true if the user has disabled the redactor prompt
// (either globally or for a specific peer).
[[nodiscard]] bool isDisabledForPeer(PeerId peerId);
[[nodiscard]] bool isDisabledGlobally();

// Persist user's "don't ask again" choice.
void setDisabledForPeer(PeerId peerId, bool disabled);
void setDisabledGlobally(bool disabled);

} // namespace PurrSecretRedactor
