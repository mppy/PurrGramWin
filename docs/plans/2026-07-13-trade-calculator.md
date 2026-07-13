# Trade Calculator Implementation Plan

> **For Hermes:** Execute sequentially with strict RED → GREEN → REFACTOR. Do not start exchange/Bot/Mini App integration.

**Goal:** Build a local-only crypto Trade Calculator in PurrGram covering PnL, order value, margin, fees/funding/slippage, break-even, SL/TP risk planning, position sizing, and clearly labelled liquidation estimates.

**Architecture:** Keep all financial formulas in a Qt-free pure C++ domain module so they can be tested quickly and reused by future clients. Exchange presets are data/config inputs, not exchange connections. The Qt UI calls the domain module but never reimplements formulas.

**Tech Stack:** C++20 domain core, Qt 5.15 UI, MSVC v145 production build, MinGW g++ fast unit-test loop.

---

## Scope

### In scope

- Spot / Perpetual instrument mode.
- Long / Short direction.
- Entry price, current/exit price.
- Quantity and order value/notional; derive either from the other.
- Leverage and initial margin.
- Open fee, close fee, entry/exit slippage.
- Signed funding cost/credit.
- Gross PnL, total costs, net PnL, ROI on margin.
- Break-even price after costs.
- Stop-loss, take-profit, loss/profit at targets, risk/reward.
- Account balance + risk percentage → recommended quantity/notional/margin.
- Isolated liquidation estimate with explicit assumptions.
- Cross/portfolio mode warning rather than a fake precise price.
- Config-driven presets: Generic, Variational Omni, Hyperliquid, Binance Futures, Bybit, OKX.
- All preset parameters editable by the user.
- Local calculation history only after core/UI behavior is stable.

### Deferred until all current roadmap features are complete

- Exchange authentication and live positions/orders.
- Telegram Bot trading controls.
- Telegram Mini App.
- VPS Trading Core.
- Automatic order execution.

### Out of scope

- Withdrawal/deposit actions.
- Scraping or reverse-engineering private exchange endpoints.
- Claiming an estimated liquidation price is exchange-exact.
- Portfolio liquidation without complete account/position state.

---

## Domain model and formulas

### Inputs

```cpp
enum class TradeDirection { Long, Short };
enum class InstrumentType { Spot, Perpetual };
enum class MarginMode { Isolated, CrossPortfolio };

struct TradeInput {
    TradeDirection direction;
    InstrumentType instrument;
    MarginMode marginMode;
    double entryPrice;
    double exitPrice;
    double quantity;
    double leverage;
    double openFeeRate;
    double closeFeeRate;
    double entrySlippageRate;
    double exitSlippageRate;
    double fundingCost;       // positive = paid, negative = received
    double addedMargin;
    double maintenanceMarginRate;
    double liquidationPenaltyRate;
    double stopLossPrice;
    double takeProfitPrice;
};
```

### Outputs

```cpp
struct TradeResult {
    double orderValue;
    double exitValue;
    double initialMargin;
    double grossPnl;
    double openFee;
    double closeFee;
    double slippageCost;
    double totalCosts;
    double netPnl;
    double roiOnMarginPercent;
    double breakEvenPrice;
    double pnlAtStop;
    double pnlAtTakeProfit;
    double riskRewardRatio;
    std::optional<double> estimatedLiquidationPrice;
    std::string liquidationWarning;
};
```

### Core formulas

```text
orderValue    = entry × quantity
exitValue     = exit × quantity
initialMargin = orderValue / leverage

grossPnL(long)  = quantity × (exit - entry)
grossPnL(short) = quantity × (entry - exit)

openFee       = orderValue × openFeeRate
closeFee      = exitValue × closeFeeRate
slippageCost  = orderValue × entrySlippageRate
              + exitValue × exitSlippageRate

totalCosts = openFee + closeFee + slippageCost + fundingCost
netPnL     = grossPnL - totalCosts
ROI        = netPnL / (initialMargin + addedMargin) × 100
```

Break-even must solve for the exit price because close fee and exit slippage depend on exit notional.

Approximate isolated liquidation:

```text
long  = entry × (1 - 1/leverage + maintenanceMarginRate)
        - addedMargin/quantity
short = entry × (1 + 1/leverage - maintenanceMarginRate)
        + addedMargin/quantity
```

Liquidation execution penalty is reported separately; it must not be silently mixed into the trigger price.

For `CrossPortfolio`, `estimatedLiquidationPrice` is empty unless complete account equity/portfolio data is provided.

---

## Task 1: Establish fast unit-test target

**Files:**
- Create: `Telegram/SourceFiles/purr/features/trade_calculator/trade_calculator_core.h`
- Create: `Telegram/SourceFiles/tests/test_trade_calculator_core.cpp`
- Create: `Telegram/SourceFiles/tests/run_trade_calculator_tests.cpp`
- Create: `Telegram/SourceFiles/tests/build_trade_calculator_tests.sh`

**Steps:**
1. Define wished-for domain API in the test.
2. Add first failing long-PnL test.
3. Compile and verify RED because implementation is absent.
4. Add minimal implementation file.
5. Compile and verify GREEN.
6. Commit tracer-bullet slice.

**Command:**

```bash
bash Telegram/SourceFiles/tests/build_trade_calculator_tests.sh
```

---

## Task 2: PnL and cost engine — TDD vertical slices

**Files:**
- Create/modify: `Telegram/SourceFiles/purr/features/trade_calculator/trade_calculator_core.cpp`
- Modify: `Telegram/SourceFiles/tests/test_trade_calculator_core.cpp`

**Test sequence:**
1. Long gross PnL.
2. Short gross PnL.
3. Order value and margin.
4. Open/close fees.
5. Entry/exit slippage.
6. Funding paid.
7. Funding received.
8. Net PnL and ROI.
9. Invalid zero/negative inputs.
10. Extreme but finite values and NaN/Infinity rejection.

Each test must fail for the expected missing behavior before implementation.

---

## Task 3: Break-even and SL/TP risk engine — TDD

**Test sequence:**
1. Long break-even without costs equals entry.
2. Short break-even without costs equals entry.
3. Long break-even increases with fees.
4. Short break-even decreases with fees.
5. PnL at stop and take-profit uses the same cost engine.
6. Risk/reward uses absolute net loss and net gain.
7. Invalid SL/TP placement returns validation issues.
8. Zero risk does not divide by zero.

---

## Task 4: Position sizing — TDD

**Inputs:** account balance, risk percent, entry, stop, fee/slippage assumptions, leverage.

**Outputs:** risk budget, recommended quantity, notional, required margin, expected net loss at stop.

**Tests:**
1. Long sizing hits risk budget within tolerance.
2. Short sizing hits risk budget.
3. Fees reduce recommended quantity.
4. Invalid risk percentage is rejected.
5. Stop on wrong side is rejected.
6. Leverage changes required margin but not raw price risk.

---

## Task 5: Liquidation estimates and presets — TDD

**Files:**
- Create: `trade_calculator_presets.h`
- Create: `trade_calculator_presets.cpp`
- Create/modify tests.

**Preset schema:**

```cpp
struct ExchangePreset {
    std::string id;
    std::string displayName;
    double defaultOpenFeeRate;
    double defaultCloseFeeRate;
    double maxLeverage;
    MaintenanceModel maintenanceModel;
    double maintenanceValue;
    double liquidationPenaltyRate;
    bool zeroTradingFees;
    std::string warning;
};
```

**Variational Omni behavior:**
- Trading fees: 0.
- Maximum UI leverage: 50x.
- Initial margin: `1/leverage`.
- Maintenance margin estimate: half initial margin.
- Liquidation penalty: 0.5%.
- RFQ spread/slippage remains user input.
- Warning mentions mark-price EMA, partial liquidation and portfolio effects.

**Other presets:** Research current official public docs before assigning defaults. Any dynamic/VIP/risk-tier value remains editable and labelled estimate.

---

## Task 6: Qt UI

**Files:**
- Create: `trade_calculator_box.h`
- Create: `trade_calculator_box.cpp`
- Modify: `purr/ui/context_menu/context_menu.h/.cpp`
- Modify: known PurrGram menu/settings entry point after tracing actual code path.
- Modify: `Telegram/CMakeLists.txt`

**Layout:**

1. **PnL tab/section**
   - Preset, instrument, direction.
   - Entry, exit, quantity/notional, leverage.
   - Fee, funding, slippage.
   - Result card.

2. **Risk tab/section**
   - Balance, risk %, SL, TP.
   - Recommended quantity/notional/margin.
   - Risk/reward.

3. **Liquidation tab/section**
   - Margin mode, leverage, added margin, editable MMR.
   - Estimated trigger price and distance.
   - Explicit warning for estimated/cross/portfolio results.

**Behavior:**
- Real-time recalculation after valid input.
- Invalid fields are highlighted; no NaN/Infinity displayed.
- Quantity and order value synchronize without recursive updates.
- Preset fills defaults but user can override every number.

---

## Task 7: Integration and persistence

- Add a discoverable Trade Calculator entry without cluttering every message menu unnecessarily.
- Save only calculator preferences/history locally.
- Do not store credentials because this phase has no exchange connection.
- Cap history size; support clear history.

---

## Task 8: Verification gate

1. Run all calculator unit tests.
2. Run preset tests.
3. Build Release target with stable `/OPT:REF + /INCREMENTAL:NO` configuration.
4. Confirm zero compiler/linker errors.
5. Manual matrix:
   - Long profit/loss.
   - Short profit/loss.
   - Variational preset.
   - Quantity/notional sync.
   - Fees/funding/slippage.
   - Break-even.
   - SL/TP and sizing.
   - Isolated liquidation estimate.
   - Cross/portfolio warning.
   - Invalid input handling.
6. Regression-check Secret Redactor, Link Extractor and Stacktrace menu actions.
7. Only after ppy confirms UI behavior: commit/push, backup binary, mark roadmap complete.

---

## Acceptance criteria

- Core formulas have automated tests that were observed failing before implementation.
- No financial formula exists only in Qt UI code.
- No exchange/API credential code is introduced.
- Variational is included as a documented estimate, not falsely exact.
- Cross/portfolio liquidation does not show a fabricated precise number.
- All monetary outputs remain finite and correctly signed.
- Release build succeeds with fresh evidence.
- Existing PurrGram features continue to compile and remain accessible.
