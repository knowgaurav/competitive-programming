"""Small regression tests; run with `python test_validate_vault.py`."""
import tempfile
import unittest
from pathlib import Path

from validate_vault import VaultValidator


class ValidatorTests(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.root = Path(self.tmp.name)
        (self.root / "topics" / "arrays").mkdir(parents=True)
        (self.root / "patterns").mkdir()

    def tearDown(self):
        self.tmp.cleanup()

    def put(self, name, text):
        path = self.root / name
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(text, encoding="utf-8")

    def test_links_and_ignored_code(self):
        self.put("Study_Home.md", """# Home
[topic](topics/arrays/README.md#Array-basics)
![[patterns/two-pointers]]
<img src="assets/diagram.svg">
`[fake](gone.md)`
```cpp
int values[2]; [fake](gone-too.md)
```
""")
        self.put("topics/arrays/README.md", "# Array Basics\n")
        self.put("patterns/two-pointers.md", "# Pattern\n")
        self.put("assets/diagram.svg", "<svg/>")
        self.assertEqual([], VaultValidator(self.root).run())

    def test_reports_case_missing_and_duplicate_ids(self):
        self.put("Study_Home.md", "[bad](topics/Arrays/README.md)\n")
        self.put("topics/arrays/README.md", """---
revision_problem_id: 123e4567-e89b-12d3-a456-426614174000
revision_problem_id: 123e4567-e89b-12d3-a456-426614174000
---
# Basics
""")
        errors = "\n".join(VaultValidator(self.root).run())
        self.assertIn("path case mismatch", errors)
        self.assertIn("duplicate YAML key", errors)


if __name__ == "__main__":
    unittest.main()
