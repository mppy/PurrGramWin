// This is the source code of PurrGram for Desktop.
//
// We do not and cannot prevent the use of our code,
// but be respectful and credit the original author.
//
// Copyright @Radolyn, 2026
#include "purr/features/secret_redactor/purr_secret_redactor.h"

#include "purr/purr_settings.h"

#include <QRegularExpression>

namespace PurrSecretRedactor {

// BIP-39 mnemonic seed phrase word list (subset — enough to detect)
// Full list would be 2048 words; we detect by pattern: 12/15/18/21/24 words
// separated by spaces, all lowercase letters 3-8 chars.
static const QRegularExpression kSeedPhrasePattern(
	QStringLiteral(
		"\\b(?:abandon|ability|able|about|above|absent|absorb|abstract|absurd|abuse|access|accident|account|accuse|achieve|acid|acoustic|acquire|across|act|action|actor|actress|actual|adapt|add|addict|address|adjust|admit|adult|advance|advice|aerobic|affair|afford|afraid|again|age|agent|agree|ahead|aim|air|airport|aisle|alarm|album|alcohol|alert|alien|all|alley|allow|almost|alone|alpha|already|also|alter|always|amateur|amazing|among|amount|amused|analyst|anchor|ancient|anger|angle|angry|animal|ankle|announce|annual|another|answer|antenna|antique|anxiety|any|apart|apology|appear|apple|approve|april|arch|arctic|area|arena|argue|arm|armed|armor|army|around|arrange|arrest|arrive|arrow|art|artefact|artist|artwork|ask|aspect|assault|asset|assist|assume|asthma|athlete|atom|attack|attend|attitude|attract|auction|audit|august|aunt|author|auto|autumn|average|avocado|avoid|awake|aware|away|awesome|awful|awkward|axis|baby|bachelor|bacon|badge|bag|balance|balcony|ball|bamboo|banana|banner|bar|barely|bargain|barrel|base|basic|basket|battle|beach|bean|beauty|because|become|beef|before|begin|behave|behind|believe|below|belt|bench|benefit|best|betray|better|between|beyond|bicycle|bid|bike|bind|biology|bird|birth|bitter|black|blade|blame|blanket|blast|bleak|bless|blind|blood|blossom|blouse|blue|blur|blush|board|boat|body|boil|bomb|bone|bonus|book|boost|border|boring|borrow|boss|bottom|bounce|box|boy|bracket|brain|brand|brass|brave|bread|breeze|brick|bridge|brief|bright|bring|brisk|broccoli|broken|bronze|broom|brother|brown|brush|bubble|buddy|budget|buffalo|build|bulb|bulk|bullet|bundle|bunker|burden|burger|burst|bus|business|busy|butter|buyer|buzz|cabbage|cabin|cable|cactus|cage|cake|call|calm|camera|camp|can|canal|cancel|candy|cannon|canoe|canvas|canyon|capable|capital|captain|car|carbon|card|cargo|carpet|carry|cart|case|cash|casino|castle|casual|cat|catalog|catch|category|cattle|caught|cause|caution|cave|ceiling|celery|cement|census|century|cereal|certain|chair|chalk|champion|change|chaos|chapter|charge|chase|chat|cheap|check|cheese|chef|cherry|chest|chicken|chief|child|chimney|choice|choose|chronic|chuckle|chunk|churn|cigar|cinnamon|circle|citizen|city|civil|claim|clap|clarify|claw|clay|clean|clerk|clever|click|client|cliff|climb|clinic|clip|clock|clog|close|cloth|cloud|clown|club|clump|cluster|clutch|coach|coast|coconut|code|coffee|coil|coin|collect|color|column|combine|come|comfort|comic|common|company|concert|conduct|confirm|congress|connect|consider|control|convince|cook|cool|copper|copy|coral|core|corn|correct|cost|cotton|couch|country|couple|course|cousin|cover|coyote|crack|cradle|craft|cram|crane|crash|crater|crawl|crazy|cream|credit|creek|crew|cricket|crime|crisp|critic|crop|cross|crouch|crowd|crucial|cruel|cruise|crumble|crunch|crush|cry|crystal|cube|culture|cup|cupboard|curious|current|curtain|curve|cushion|custom|cute|cycle|dad|damage|damp|dance|danger|daring|dash|daughter|dawn|day|deal|debate|debris|decade|december|decide|decline|decorate|decrease|deer|defense|define|defy|degree|delay|deliver|demand|demise|denial|dentist|deny|depart|depend|deposit|depth|deputy|derive|describe|desert|design|desk|despair|destroy|detail|detect|develop|device|devote|diagram|dial|diamond|diary|dice|diesel|differ|digest|digital|dignity|dilemma|dinner|dinosaur|direct|dirt|disagree|discover|disease|dish|dismiss|disorder|display|distance|divert|divide|divorce|dizzy|doctor|document|dog|doll|dolphin|domain|donate|donkey|donor|door|dose|double|dove|draft|dragon|drama|drastic|draw|dream|dress|drift|drill|drink|drip|drive|drop|drum|dry|duck|dumb|dune|during|dust|dutch|duty|dwarf|dynamic|eager|eagle|early|earn|earth|easily|east|easy|echo|ecology|economy|edge|edit|educate|effort|egg|eight|either|elbow|elder|electric|elegant|element|elephant|elevator|elite|else|embark|embody|emerge|emotion|employ|empower|empty|enable|enact|end|endless|endorse|enemy|energy|enforce|engage|engine|enhance|enjoy|enlist|enough|enrich|enroll|ensure|enter|entire|entry|envelope|episode|equal|equip|era|erase|erode|erosion|error|erupt|escape|essay|essence|estate|eternal|ethics|evidence|evil|evoke|evolve|exact|example|excess|exchange|excite|exclude|excuse|execute|exercise|exhaust|exhibit|exile|exist|exit|exotic|expand|expect|expire|explain|expose|express|extend|extra|eye|eyebrow|fabric|face|faculty|fade|faint|faith|fall|false|fame|family|famous|fan|fancy|fantasy|farm|fashion|fat|fatal|father|fatigue|fault|favorite|feature|february|federal|fee|feed|feel|female|fence|festival|fetch|fever|few|fiber|fiction|field|figure|file|film|filter|final|find|fine|finger|finish|fire|firm|first|fiscal|fish|fit|fitness|fix|flag|flame|flash|flat|flavor|flee|flight|flip|float|flock|floor|flower|fluid|flush|fly|foam|focus|fog|foil|fold|follow|food|foot|force|forest|forget|fork|fortune|forum|forward|fossil|foster|found|fox|fragile|frame|frequent|fresh|friend|fringe|frog|front|frost|frown|frozen|fruit|fuel|fun|funny|furnace|fury|future|gadget|gain|galaxy|gallery|game|gap|garage|garbage|garden|garlic|garment|gas|gasp|gate|gather|gauge|gaze|general|genius|genre|gentle|genuine|gesture|ghost|giant|gift|giggle|giraffe|girl|give|glad|glance|glare|glass|glide|glimpse|globe|gloom|glory|glove|glow|glue|goat|goddess|gold|good|goose|gorilla|gospel|gossip|govern|grab|grace|grain|grant|grape|grass|gravity|great|green|grid|grief|grit|grocery|group|grow|grunt|guard|guess|guide|guilt|guitar|gun|gym|habit|hair|half|hammer|hamster|hand|happy|harbor|harsh|harvest|hat|have|hawk|hazard|head|health|heart|heavy|hedgehog|height|hello|helmet|help|hen|hero|hidden|high|hill|hint|hip|hire|history|hobby|hockey|hold|hole|holiday|hollow|home|honey|hood|hope|horn|horror|horse|hospital|host|hostel|hotel|hour|hover|hub|huge|human|humble|humor|hundred|hungry|hunt|hurdle|hurry|hurt|husband|hybrid|ice|icon|idea|identify|idle|ignore|ill|illegal|illness|image|imagine|immense|impact|import|impose|improve|impulse|inch|include|income|increase|index|indicate|indoor|industry|infant|inflict|inform|inhale|inherit|initial|inject|injury|inland|inner|inquire|insane|insect|inside|inspire|install|intact|interest|into|introduce|invade|invent|invest|invite|involve|iron|island|isolate|issue|item|itself|jacket|jaguar|jar|jazz|jealous|jeans|jelly|jewel|job|join|joke|journey|joy|judge|juice|jump|jungle|junior|junk|just|kangaroo|keen|keep|ketchup|key|kick|kid|kidney|kind|kingdom|kiss|kit|kitchen|kite|kitten|kiwi|knee|knife|knock|know|lab|label|labor|ladder|lady|lake|lamp|language|laptop|large|later|latin|laugh|laundry|lava|law|lawn|lawsuit|lawyer|lay|layer|lazy|lead|leaf|league|learn|leather|leave|left|leg|legal|legend|leisure|lemon|lend|length|lens|leopard|lesson|letter|level|liar|liberty|library|license|life|lift|light|like|limb|limit|link|lion|liquid|list|little|live|lizard|load|lobster|local|lock|logic|lonely|long|loop|lottery|loud|lounge|love|loyal|lucky|lumber|lunar|lunch|luxury|lyrics|machine|mad|magic|magnet|maid|mail|main|major|make|mammal|man|manage|mandate|mango|mansion|manual|maple|marble|march|marginal|marine|market|marriage|mask|mass|master|match|material|math|matter|maximum|maze|meadow|mean|meat|while|mechanic|medal|media|melody|melt|member|memory|mention|menu|mercy|merge|merit|merry|mess|message|metal|method|middle|midnight|milk|million|mimic|mind|minimum|minor|minute|miracle|mirror|misery|miss|mistake|mix|mixed|mixture|mobile|model|modify|mom|moment|monitor|monkey|monster|month|moon|moral|more|morning|mother|motion|motivate|motor|mountain|mouse|move|movie|much|muffin|mule|multiply|muscle|museum|music|must|mutual|myself|mystery|myth|naive|name|napkin|narrow|nasty|nation|nature|near|neck|need|negative|neglect|neither|nephew|nerve|nest|net|network|neutral|never|news|next|nice|night|noble|noise|nominee|noodle|normal|north|nose|notable|note|nothing|notice|novel|now|nuclear|number|nurse|nut|oak|obey|object|oblige|obscure|observe|obtain|obvious|occur|ocean|october|odor|off|offer|office|often|oil|okay|old|olive|olympic|omit|once|one|onion|online|only|open|opera|opinion|oppose|option|orange|orbit|orchard|order|ordinary|organ|orient|original|orphan|ostrich|other|outdoor|outer|output|outside|oval|oven|over|own|owner|oxygen|oyster|ozone|paddle|page|palace|pair|palm|panel|panic|panther|paper|parade|parent|park|parrot|party|pass|patch|path|patient|patrol|pattern|pause|pave|peace|peanut|pear|peasant|pelican|pen|penalty|pencil|people|pepper|perfect|permit|person|pet|phone|photo|phrase|physical|piano|picnic|picture|piece|pig|pigeon|pill|pilot|pioneer|pistol|pitch|pizza|place|planet|plastic|plate|play|please|pledge|plenty|plot|plug|plunge|poem|poet|point|polar|pole|police|policy|pond|pony|pool|popular|portion|position|possible|post|potato|pottery|poverty|powder|power|practice|praise|predict|prefer|prepare|present|pretty|prevent|price|pride|primary|print|priority|prison|private|prize|problem|process|produce|profit|program|project|promote|proof|property|prosper|protect|proud|provide|public|pudding|pull|pulp|pulse|pumpkin|punch|pupil|puppy|purchase|purity|purpose|purse|push|put|puzzle|pyramid|quality|quantum|quarter|question|quick|quit|quiz|quote|rabbit|raccoon|race|rack|radar|radio|rail|rain|raise|rally|ramp|ranch|random|range|rapid|rare|rate|rather|raven|raw|razor|ready|real|reason|rebel|rebuild|recall|receive|recipe|record|recycle|reduce|refer|reflect|reform|refuse|region|regret|regular|reject|relax|release|relief|rely|remain|remember|remind|remove|render|renew|rent|reopen|repair|repeat|replace|report|require|rescue|resemble|resist|resource|response|result|retail|retire|retreat|return|reunion|reveal|review|reward|rhythm|rib|ribbon|rice|rich|ride|ridge|rifle|right|rigid|ring|riot|ripple|risk|ritual|rival|river|road|roast|robot|robust|rocket|romance|roof|rookie|room|rose|rotate|rough|round|route|royal|rubber|rude|rug|rule|run|runway|rural|sad|saddle|sadness|safe|sail|salad|salmon|salon|salt|salute|same|sample|sand|satisfy|satoshi|sauce|sausage|save|scale|scan|scatter|scene|scheme|school|science|scope|score|scout|scrap|screen|script|scrub|sea|search|season|seat|second|secret|section|security|seed|seek|segment|select|sell|seminar|senior|sense|sentence|series|service|session|settle|setup|seven|shadow|shaft|shallow|share|shed|shell|sheriff|shield|shift|shine|ship|shiver|shock|shoe|shoot|shop|short|shoulder|shout|shove|shower|shrimp|shrug|shuffle|shy|side|siege|sight|sign|silent|silk|silly|silver|similar|simple|since|sing|siren|sister|situate|six|size|skate|sketch|ski|skill|skin|skirt|skull|slam|slap|sleet|slim|slot|slow|slush|small|smart|smile|smoke|smooth|snack|snake|snap|sniff|snow|soap|soccer|social|sock|soda|soft|solar|soldier|solid|solution|solve|someone|song|soon|sorry|sort|soul|sound|soup|source|south|space|spade|spark|spawn|speak|special|speed|spell|spend|sphere|spice|spider|spike|spin|spirit|spit|split|sponsor|spoon|sport|spot|spray|spread|spring|spy|square|squeeze|stability|staff|stage|stairs|stamp|stand|star|state|stay|steak|steel|stem|stereo|stick|stiff|still|sting|stock|stomach|stone|stool|story|stove|strategy|street|strike|strong|struggle|student|stuff|stumble|style|subject|submit|subway|success|such|sudden|suffer|sugar|suggest|suit|summer|sun|sunny|sunset|super|supply|supreme|sure|surf|surface|surge|surprise|surround|survey|suspect|sustain|swallow|swamp|swap|swarm|swear|sweater|sweep|sweet|swim|swing|switch|sword|symbol|symptom|syrup|system|table|tackle|tag|tail|talent|talk|tank|tape|target|task|taste|tattoo|taxi|teach|team|tell|ten|tenant|tennis|tent|term|test|text|thank|that|theme|then|theory|there|they|thing|this|thought|three|thrive|throw|thumb|thunder|ticket|tide|tiger|tilt|timber|time|tiny|tip|tired|tissue|title|toast|tobacco|today|toddler|toe|together|toilet|token|tomato|tomorrow|tone|tongue|tonight|tool|tooth|top|topic|topple|torch|tornado|tortoise|toss|total|tourist|toward|tower|town|toy|track|trade|traffic|tragic|train|transfer|trap|trash|travel|tray|treat|tree|trend|trial|tribe|trick|trigger|trim|trip|triumph|trolley|trophy|trouble|truly|trumpet|trust|truth|try|tube|tuition|tumble|tuna|tunnel|turkey|turn|turtle|twelve|twenty|twice|twin|twist|twitch|two|type|typical|ugly|umbrella|unable|unaware|uncle|uncover|under|undo|unfair|unfold|unhappy|uniform|unique|unit|universe|unknown|unlock|until|unusual|unveil|update|upgrade|uphold|upon|upper|upset|upstairs|urban|urge|usage|use|used|useful|useless|usual|utility|vacant|vacuum|vague|valid|valley|valve|van|vanish|vapor|various|vast|vault|vehicle|velvet|vendor|venture|venue|verb|verify|version|very|vessel|veteran|viable|vibrant|vicious|victory|video|view|village|vintage|violin|virtual|virus|visa|visit|visual|vital|vivid|vocal|voice|void|volcano|volume|vote|voyage|wage|wagon|wait|walk|wall|walnut|want|warfare|warm|warrior|wash|wasp|waste|water|wave|way|wealth|weapon|wear|weasel|weather|web|wedding|weekend|weird|welcome|west|wet|whale|what|wheat|wheel|when|where|whip|whisper|wide|width|wife|wild|will|win|window|wine|wing|wink|winner|winter|wire|wisdom|wise|wish|witness|wolf|woman|wonder|wood|wool|word|work|world|worry|worth|wrap|wreck|wrestle|wrist|write|wrong|yard|year|yellow|you|young|youth|zebra|zero|zone|zoo)\\b(?:\\s+(?:[a-z]{3,8})){11,23}")
);

// EVM private key: 64-char hex
static const QRegularExpression kEvmPrivateKey(
	QStringLiteral("\\b0x[0-9a-fA-F]{64}\\b|\\b[0-9a-fA-F]{64}\\b")
);

// Solana private key: 87-88 char base58
static const QRegularExpression kSolanaPrivateKey(
	QStringLiteral("\\b[1-9A-HJ-NP-Za-km-z]{87,88}\\b")
);

// EVM address: 0x + 40 hex
static const QRegularExpression kEvmAddress(
	QStringLiteral("\\b0x[0-9a-fA-F]{40}\\b")
);

// Common API key patterns
static const QRegularExpression kApiKeyOpenAI(
	QStringLiteral("\\bsk-[a-zA-Z0-9]{32,}\\b")
);
static const QRegularExpression kApiKeySlack(
	QStringLiteral("\\bxox[baprs]-[a-zA-Z0-9-]{10,}\\b")
);
static const QRegularExpression kApiKeyGitHub(
	QStringLiteral("\\bgh[pousr]_[a-zA-Z0-9]{36,}\\b")
);
static const QRegularExpression kApiKeyGeneric(
	QStringLiteral("\\b(?:Bearer|api[_-]?key|token|secret)\\s*[:=]\\s*[\"']?[a-zA-Z0-9_\\-]{20,}[\"']?", QRegularExpression::CaseInsensitiveOption)
);

// Phone number (international)
static const QRegularExpression kPhoneNumber(
	QStringLiteral("\\+\\d{1,3}[\\s\\-]?\\d{4,14}")
);

// Email
static const QRegularExpression kEmail(
	QStringLiteral("\\b[a-zA-Z0-9._%+\\-]+@[a-zA-Z0-9.\\-]+\\.[a-zA-Z]{2,}\\b")
);

QStringList scanText(const QString &text) {
	QStringList findings;

	if (text.trimmed().isEmpty()) {
		return findings;
	}

	// Seed phrase: detect 12-24 word sequence from BIP-39 wordlist
	const auto seedMatch = kSeedPhrasePattern.match(text);
	if (seedMatch.hasMatch()) {
		findings << QStringLiteral("Seed phrase (12-24 words)");
	}

	// EVM private key (64 hex chars) - only flag if standalone (not part of address 0x+40)
	const auto evmPrivMatch = kEvmPrivateKey.match(text);
	if (evmPrivMatch.hasMatch()) {
		// Filter out 0x+40 (which is address, not privkey) — only flag 64-char without 0x prefix
		const auto captured = evmPrivMatch.captured(0);
		if (!captured.startsWith(QStringLiteral("0x")) || captured.length() > 42) {
			findings << QStringLiteral("EVM private key (64 hex chars)");
		}
	}

	// Solana private key (87-88 base58 chars)
	const auto solMatch = kSolanaPrivateKey.match(text);
	if (solMatch.hasMatch()) {
		findings << QStringLiteral("Solana private key (base58)");
	}

	// EVM address — note: this is PUBLIC, not secret. Only flag as "info".
	// Skip if already flagged as private key (to avoid duplicate noise).
	const auto evmAddrMatch = kEvmAddress.match(text);
	if (evmAddrMatch.hasMatch() && findings.isEmpty()) {
		// EVM address alone is public, not sensitive — skip by default
		// (ppy can enable later if wanted)
	}

	// API keys
	if (kApiKeyOpenAI.match(text).hasMatch()) {
		findings << QStringLiteral("OpenAI API key (sk-...)");
	}
	if (kApiKeySlack.match(text).hasMatch()) {
		findings << QStringLiteral("Slack token (xox...)");
	}
	if (kApiKeyGitHub.match(text).hasMatch()) {
		findings << QStringLiteral("GitHub token (ghp_...)");
	}
	if (kApiKeyGeneric.match(text).hasMatch()) {
		findings << QStringLiteral("Generic API key/token");
	}

	// Phone number — only flag if looks like real (has country code + 7+ digits)
	const auto phoneMatch = kPhoneNumber.match(text);
	if (phoneMatch.hasMatch()) {
		const auto phone = phoneMatch.captured(0);
		const auto digits = QString(phone).remove(QRegularExpression(QStringLiteral("[^0-9]")));
		if (digits.length() >= 8) {
			findings << QStringLiteral("Phone number (%1)").arg(phone);
		}
	}

	// Email — public info usually, skip by default
	// (ppy can enable later if wanted)

	// Dedupe
	findings.erase(std::unique(findings.begin(), findings.end()), findings.end());
	return findings;
}

bool isDisabledForPeer(PeerId peerId) {
	auto &settings = PurrSettings::getInstance();
	if (!settings.secretRedactorEnabled()) {
		return true;
	}
	if (settings.secretRedactorDisabledGlobally()) {
		return true;
	}
	const auto &disabledPeers = settings.secretRedactorDisabledPeers();
	return disabledPeers.contains(static_cast<int64>(peerId.value));
}

bool isDisabledGlobally() {
	auto &settings = PurrSettings::getInstance();
	return !settings.secretRedactorEnabled() || settings.secretRedactorDisabledGlobally();
}

void setDisabledForPeer(PeerId peerId, bool disabled) {
	auto &settings = PurrSettings::getInstance();
	if (disabled) {
		settings.addSecretRedactorDisabledPeer(static_cast<int64>(peerId.value));
	} else {
		settings.removeSecretRedactorDisabledPeer(static_cast<int64>(peerId.value));
	}
}

void setDisabledGlobally(bool disabled) {
	auto &settings = PurrSettings::getInstance();
	settings.setSecretRedactorDisabledGlobally(disabled);
}

} // namespace PurrSecretRedactor
