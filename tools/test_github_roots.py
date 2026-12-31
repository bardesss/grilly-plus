import base64
import os
import re
import unittest

HEADER = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "lib", "Updater", "GitHubRoots.h")
PEM = r"-----BEGIN CERTIFICATE-----(.*?)-----END CERTIFICATE-----"


def names(text):
    """The name of each root in the text, in order."""
    known = [b"USERTrust ECC", b"USERTrust RSA", b"ISRG Root X1", b"ISRG Root X2"]
    return [next(k.decode() for k in known if k in base64.b64decode(body)) for body in re.findall(PEM, text, re.S)]


class GitHubRootsTest(unittest.TestCase):
    def test_the_check_starts_with_only_the_roots_github_uses_now(self):
        with open(HEADER, encoding="utf-8") as header:
            text = header.read()
        marker = re.search(r'GITHUB_ROOTS_NOW_MARKER\[\] = "(.+?)";', text).group(1)
        roots = re.search(r'GITHUB_ROOTS\[\] = R"PEM\((.*?)\)PEM"', text, re.S).group(1)
        self.assertEqual(roots.count(marker), 1)
        before, isrg = roots.split(marker)
        self.assertEqual(names(before), ["USERTrust ECC", "USERTrust RSA"])
        self.assertEqual(names(isrg), ["ISRG Root X1", "ISRG Root X2"])


if __name__ == "__main__":
    unittest.main()
