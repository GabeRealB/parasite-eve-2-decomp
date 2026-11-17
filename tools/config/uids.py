"""A uid as the editor reads and writes one (`pe2_path::Uid`): a number of 64 bits, never 0, written `uid://` and 13
lowercase characters of Crockford's base 32, padded with zeros. Read, it may be written otherwise - in either case,
without the zeros before it, with `i` or `l` for `1` and `o` for `0` - so uids are compared by what they read as, never
by their text. Keep this in step with the editor's."""

import hashlib

PREFIX = "uid://"
DIGITS = 13
ALPHABET = "0123456789abcdefghjkmnpqrstvwxyz"
_VALUE = {c: i for i, c in enumerate(ALPHABET)} | {"o": 0, "i": 1, "l": 1}


def written(n: int) -> str:
    """The uid of a number, as it is written."""
    if not 0 < n < 1 << 64:
        raise ValueError(f"{n} is no uid")
    out = ""
    for _ in range(DIGITS):
        out = ALPHABET[n % 32] + out
        n //= 32
    return PREFIX + out


def read(text: str) -> int | None:
    """The number a uid's text is, as the editor reads it; none where it is no uid."""
    if not text.startswith(PREFIX):
        return None
    digits = text[len(PREFIX):]
    if not 0 < len(digits) <= DIGITS:
        return None
    n = 0
    for c in digits.lower():
        if c not in _VALUE:
            return None
        n = n * 32 + _VALUE[c]
    return n if 0 < n < 1 << 64 else None


def canonical(text: str) -> str:
    """A uid's text as it is written, however it was: what compares as the uid does."""
    n = read(text)
    if n is None:
        raise ValueError(f"{text!r} is no uid")
    return written(n)


def hashed(seed: str) -> str:
    """A uid made of a text, the same for the same text: the first 63 bits of its SHA-1 (the bits every uid such a hash
    made so far has kept), or 1 where they are 0."""
    return written((int.from_bytes(hashlib.sha1(seed.encode()).digest()[:8], "big") >> 1) or 1)
