import sys
import types

# Python 3.13 removed stdlib `pipes`; mrjob still imports it (local runs only).
if sys.version_info >= (3, 13) and "pipes" not in sys.modules:
    import shlex

    _pipes = types.ModuleType("pipes")
    _pipes.quote = shlex.quote
    sys.modules["pipes"] = _pipes

from mrjob.job import MRJob
import re

# Letter-only tokens (assignment: words starting with a–z).
WORD_RE = re.compile(r"[A-Za-z]+")


class MRFindLongestWords(MRJob):
    """Longest word(s) per initial letter a–z from plain text (Pride and Prejudice)."""

    def mapper(self, _, line):
        for word in WORD_RE.findall(line):
            w = word.lower()
            first = w[0]
            if "a" <= first <= "z":
                yield first, w

    def reducer(self, letter, words):
        words = list(words)
        if not words:
            return
        maxlen = max(len(w) for w in words)
        longest = sorted({w for w in words if len(w) == maxlen})
        yield letter, longest


if __name__ == "__main__":
    MRFindLongestWords.run()
