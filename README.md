# fuzz-ini-parser

Bounds-checked C INI parser with libFuzzer, AddressSanitizer, and UBSan harness.

## Architecture

Implements a bounded C INI parser and deterministic LLVMFuzzerTestOneInput harness compiled with coverage-guided fuzzing, AddressSanitizer, UndefinedBehaviorSanitizer, and llvm-cov targets.

## Usage & Verification

```bash
make test
make fuzz
pytest -q tests/test_ini_fuzz.py
```
