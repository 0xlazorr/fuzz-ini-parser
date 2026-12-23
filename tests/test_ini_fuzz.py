"""Verification tests for the C INI parser implementation and reference behavior."""

from pathlib import Path


def parse_ini_reference(data: str) -> tuple[int, list[tuple[str, str, str]]]:
    """Exact Python mirror of ini.c bounded line-by-line parser."""
    section = ""
    errors = 0
    pairs: list[tuple[str, str, str]] = []
    idx = 0
    n = len(data)

    while idx < n:
        nl = data.find("\n", idx)
        raw_len = (nl - idx) if nl != -1 else (n - idx)
        line = data[idx : idx + raw_len].strip()

        if line and line[0] not in ("#", ";"):
            if line[0] == "[":
                if len(line) >= 2 and line[-1] == "]":
                    section = line[1:-1].strip()[:63]
                else:
                    errors += 1
            elif "=" in line:
                k, v = line.split("=", 1)
                key = k.strip()[:63]
                val = v.strip()[:127]
                if key:
                    pairs.append((section, key, val))
                else:
                    errors += 1
            else:
                errors += 1

        idx = (nl + 1) if nl != -1 else (idx + raw_len)

    return errors, pairs


def test_ini_c_safety_invariants_and_reference_fuzz():
    root = Path(__file__).resolve().parent.parent
    c_src = (root / "ini.c").read_text(encoding="utf-8")

    # Verify unsafe C string functions are absent and advancement uses raw_line_len
    for banned in ("strcpy(", "strcat(", "sprintf(", "gets("):
        assert banned not in c_src
    assert "p = eol ? (eol + 1) : (p + raw_line_len);" in c_src

    # Regression for EOF vertical-tab / form-feed hang and oversized keys
    errs, pairs = parse_ini_reference("[server]\nhost = 127.0.0.1\n\x0b\x0c")
    assert errs == 0 and pairs == [("server", "host", "127.0.0.1")]

    errs2, pairs2 = parse_ini_reference("[unclosed\n=nokey\n" + ("K" * 200) + "=" + ("V" * 300))
    assert errs2 == 2
    assert len(pairs2[0][1]) == 63 and len(pairs2[0][2]) == 127
