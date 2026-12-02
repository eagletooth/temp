#!/usr/bin/env python3
"""Automated QA test suite for all 22 DAA C implementations under daa/."""

from pathlib import Path
import re
import shutil
import subprocess
import tempfile
import unittest

REPO_ROOT = Path(__file__).resolve().parent.parent
DAA_DIR = REPO_ROOT / "daa"
BANNER = "=" * 70
EXPECTED_COUNT = 22
GCC_FLAGS = ["gcc", "-Wall", "-Wextra", "-Werror", "-std=c11"]


class TestDAACSolutions(unittest.TestCase):
    """Compile, execute, format-check, and verify all 22 C solutions."""

    temp_dir: Path
    c_files: list[Path]
    compile_results: dict[str, subprocess.CompletedProcess[str]]
    run_results: dict[str, subprocess.CompletedProcess[str]]

    @classmethod
    def setUpClass(cls) -> None:
        cls.temp_dir = Path(tempfile.mkdtemp(prefix="daa_test_bin_"))
        cls.c_files = sorted(DAA_DIR.glob("*.c"))
        cls.compile_results = {}
        cls.run_results = {}

        try:
            for src in cls.c_files:
                stem = src.stem
                out_bin = cls.temp_dir / stem
                comp = subprocess.run(
                    [*GCC_FLAGS, str(src), "-o", str(out_bin)],
                    capture_output=True,
                    text=True,
                    check=False,
                )
                cls.compile_results[stem] = comp

                if comp.returncode == 0 and out_bin.exists():
                    run = subprocess.run(
                        [str(out_bin)],
                        capture_output=True,
                        text=True,
                        timeout=10,
                        check=False,
                    )
                    cls.run_results[stem] = run
        except Exception:
            shutil.rmtree(cls.temp_dir, ignore_errors=True)
            raise

    @classmethod
    def tearDownClass(cls) -> None:
        try:
            if hasattr(cls, "temp_dir") and cls.temp_dir.exists():
                shutil.rmtree(cls.temp_dir)
        finally:
            if hasattr(cls, "temp_dir") and cls.temp_dir.exists():
                shutil.rmtree(cls.temp_dir, ignore_errors=True)

    def _stdout(self, stem: str) -> str:
        self.assertIn(stem, self.run_results, f"{stem} was not compiled/executed")
        res = self.run_results[stem]
        self.assertEqual(res.returncode, 0, f"{stem} exited with {res.returncode}: {res.stderr}")
        return res.stdout

    def _assert_n_queens_board(self, board_lines: list[str], n: int) -> None:
        self.assertEqual(len(board_lines), n)
        cols: list[int] = []
        for row_idx, line in enumerate(board_lines):
            tokens = line.strip().split()
            self.assertEqual(len(tokens), n, f"Invalid row width in row {row_idx}: {line!r}")
            self.assertEqual(tokens.count("Q"), 1, f"Row {row_idx} does not have 1 queen: {line!r}")
            self.assertEqual(tokens.count("."), n - 1, f"Row {row_idx} has invalid cells: {line!r}")
            cols.append(tokens.index("Q"))
        self.assertEqual(len(set(cols)), n, f"Column conflict in board: {cols}")
        self.assertEqual(len({r - c for r, c in enumerate(cols)}), n, "Main diagonal conflict")
        self.assertEqual(len({r + c for r, c in enumerate(cols)}), n, "Anti-diagonal conflict")

    def test_00_inventory_exact_22_files(self) -> None:
        self.assertEqual(len(self.c_files), EXPECTED_COUNT)
        numbers = []
        for path in self.c_files:
            match = re.match(r"^(\d{2})_[a-z0-9_]+\.c$", path.name)
            self.assertIsNotNone(match, f"Unexpected filename format: {path.name}")
            numbers.append(int(match.group(1)))
        self.assertEqual(numbers, list(range(1, EXPECTED_COUNT + 1)))

    def test_01_compile_all_strict_c11(self) -> None:
        self.assertEqual(len(self.compile_results), EXPECTED_COUNT)
        for stem, comp in self.compile_results.items():
            with self.subTest(file=stem):
                self.assertEqual(
                    comp.returncode,
                    0,
                    f"Compilation failed for {stem}:\n{comp.stderr}",
                )
                self.assertEqual(comp.stderr.strip(), "", f"Warnings in {stem}:\n{comp.stderr}")
                self.assertEqual(comp.stdout.strip(), "", f"Compiler stdout in {stem}:\n{comp.stdout}")

    def test_02_run_all_binaries_exit_zero(self) -> None:
        self.assertEqual(len(self.run_results), EXPECTED_COUNT)
        for stem, run in self.run_results.items():
            with self.subTest(file=stem):
                self.assertEqual(run.returncode, 0, f"Non-zero exit for {stem}: {run.stderr}")
                self.assertEqual(run.stderr, "", f"Unexpected stderr for {stem}: {run.stderr}")
                self.assertTrue(run.stdout.strip(), f"Empty stdout for {stem}")

    def test_03_consistent_output_formatting(self) -> None:
        for path in self.c_files:
            stem = path.stem
            nn = stem[:2]
            with self.subTest(file=stem):
                out = self._stdout(stem)
                lines = out.splitlines()
                self.assertGreaterEqual(len(lines), 10)
                self.assertEqual(lines[0], BANNER)
                self.assertRegex(lines[1], rf"^Question {nn}: .+$")
                self.assertEqual(lines[2], BANNER)
                self.assertEqual(lines[-1], BANNER)

                required_markers = [
                    "\nInput:\n",
                    "\nOutput:\n",
                    "\nComplexity:\n",
                    "\n  Time  :",
                    "\n  Space :",
                ]
                positions = []
                for marker in required_markers:
                    idx = out.find(marker)
                    self.assertNotEqual(idx, -1, f"Missing {marker.strip()} in {stem}")
                    positions.append(idx)
                self.assertEqual(positions, sorted(positions), f"Out-of-order sections in {stem}")

    def test_q01_shell_sort_knuth(self) -> None:
        out = self._stdout("01_shell_sort_knuth")
        self.assertIn("Knuth Gaps     : [4, 1]", out)
        self.assertIn("After gap 4  : [36, 69, 38, 46, 82, 96, 85]", out)
        self.assertIn("After gap 1  : [36, 38, 46, 69, 82, 85, 96]", out)
        self.assertIn("Sorted Array : [36, 38, 46, 69, 82, 85, 96]", out)

    def test_q02_shell_sort_ordinary(self) -> None:
        out = self._stdout("02_shell_sort_ordinary")
        self.assertIn("[3, 1]", out)
        self.assertIn("After gap = 3    : [25, 38, 46, 69, 67, 64, 85]", out)
        self.assertIn("After gap = 1    : [25, 38, 46, 64, 67, 69, 85]", out)
        self.assertIn("Sorted Ascending : [25, 38, 46, 64, 67, 69, 85]", out)

    def test_q03_heap_sort_max_asc(self) -> None:
        out = self._stdout("03_heap_sort_max_asc")
        self.assertIn("Constructed Max Heap : [236, 105, 96, 67, 82, 38, 25, 25, 46, 69]", out)
        self.assertIn("Sorted (Ascending)   : [25, 25, 38, 46, 67, 69, 82, 96, 105, 236]", out)

    def test_q04_heap_sort_min_desc(self) -> None:
        out = self._stdout("04_heap_sort_min_desc")
        self.assertIn("Min Heap      : [25, 26, 29, 37, 46, 67, 82, 96]", out)
        self.assertIn("Sorted (Desc) : [96, 82, 67, 46, 37, 29, 26, 25]", out)

    def test_q05_fractional_knapsack_cap50(self) -> None:
        out = self._stdout("05_fractional_knapsack_cap50")
        self.assertIn("Item 1 : fraction = 1.00 (10.00 / 10.00), profit gained = 60.00", out)
        self.assertIn("Item 2 : fraction = 1.00 (20.00 / 20.00), profit gained = 100.00", out)
        self.assertIn("Item 3 : fraction = 0.67 (20.00 / 30.00), profit gained = 80.00", out)
        self.assertIn("Maximum Profit : 240.00", out)

    def test_q06_fractional_knapsack_cap60(self) -> None:
        out = self._stdout("06_fractional_knapsack_cap60")
        self.assertIn("Item 1 : weight = 20, profit = 100, ratio = 5.00, fraction = 1.00, profit gained = 100.00", out)
        self.assertIn("Item 4 : weight = 10, profit =  50, ratio = 5.00, fraction = 1.00, profit gained =  50.00", out)
        self.assertIn("Item 2 : weight = 30, profit = 120, ratio = 4.00, fraction = 1.00, profit gained = 120.00", out)
        self.assertIn("Item 3 : weight = 40, profit = 160, ratio = 4.00, fraction = 0.00, profit gained =   0.00", out)
        self.assertIn("Maximum Profit : 270.00", out)

    def test_q07_knapsack_01_greedy_cap60(self) -> None:
        out = self._stdout("07_knapsack_01_greedy_cap60")
        self.assertRegex(out, r"1\s+20\s+100\s+5\.00\s+SELECTED")
        self.assertRegex(out, r"4\s+10\s+50\s+5\.00\s+SELECTED")
        self.assertRegex(out, r"2\s+30\s+120\s+4\.00\s+SELECTED")
        self.assertRegex(out, r"3\s+40\s+160\s+4\.00\s+SKIPPED")
        self.assertIn("Total Weight   : 60/60", out)
        self.assertIn("Maximum Profit : 270", out)

    def test_q08_knapsack_01_greedy_cap50(self) -> None:
        out = self._stdout("08_knapsack_01_greedy_cap50")
        self.assertIn("Item 1 : weight = 10, profit =  60, P/W = 6.00 -> TAKEN", out)
        self.assertIn("Item 2 : weight = 20, profit = 100, P/W = 5.00 -> TAKEN", out)
        self.assertIn("Item 3 : weight = 30, profit = 120, P/W = 4.00 -> SKIPPED", out)
        self.assertIn("Total Weight  : 30/50", out)
        self.assertIn("Greedy Profit : 160", out)
        self.assertIn("Note (DP Exact Optimal) : 220", out)

    def test_q09_kruskal_mst_5v(self) -> None:
        out = self._stdout("09_kruskal_mst_5v")
        self.assertIn("Selected MST Edges : B-C:1, A-B:2, B-D:4, C-E:6", out)
        self.assertIn("Total Minimum Cost : 13", out)

    def test_q10_kruskal_mst_7v(self) -> None:
        out = self._stdout("10_kruskal_mst_7v")
        self.assertIn("Selected MST Edges : B-D:5, A-B:6, C-F:9, E-F:10, B-C:11, F-G:12", out)
        self.assertIn("Total Minimum Cost : 53", out)

    def test_q11_sum_of_subsets_30(self) -> None:
        out = self._stdout("11_sum_of_subsets_30")
        self.assertIn("{5, 10, 15} (Sum = 30)", out)
        self.assertIn("{5, 12, 13} (Sum = 30)", out)
        self.assertIn("{12, 18} (Sum = 30)", out)
        self.assertIn("Total Subsets : 3 found", out)

    def test_q12_sum_of_subsets_27(self) -> None:
        out = self._stdout("12_sum_of_subsets_27")
        self.assertIn("{4, 7, 16} (sum = 27)", out)
        self.assertIn("{7, 9, 11} (sum = 27)", out)
        self.assertIn("{11, 16} (sum = 27)", out)
        self.assertIn("Total Valid Subsets : 3 found", out)

    def test_q13_tsp_exact_vs_approx(self) -> None:
        out = self._stdout("13_tsp_exact_vs_approx")
        self.assertIn("Exact Optimal Tour     : A -> C -> B -> D -> A (cost = 56)", out)
        self.assertIn("Nearest Neighbour Tour : A -> B -> C -> D -> A (cost = 58)", out)
        self.assertIn("Absolute Error         : 2", out)
        self.assertIn("Relative Error         : 3.57%", out)

    def test_q14_merge_sort_transactions(self) -> None:
        out = self._stdout("14_merge_sort_transactions")
        self.assertIn("Transaction Records (n = 8) : [25, 69, 38, 46, 82, 96, 25, 67]", out)
        self.assertIn("Sorted Ascending            : [25, 25, 38, 46, 67, 69, 82, 96]", out)

    def test_q15_dijkstra_shortest_path(self) -> None:
        out = self._stdout("15_dijkstra_shortest_path")
        self.assertIn("A -> A : Distance =  0 | Path: A", out)
        self.assertIn("A -> B : Distance =  4 | Path: A -> B", out)
        self.assertIn("A -> C : Distance =  7 | Path: A -> B -> C", out)
        self.assertIn("A -> D : Distance = 12 | Path: A -> B -> D", out)
        self.assertIn("A -> E : Distance =  7 | Path: A -> E", out)
        self.assertIn("Summary : A:0, B:4, C:7, D:12, E:7", out)

    def test_q16_bellman_ford_shortest_path(self) -> None:
        out = self._stdout("16_bellman_ford_shortest_path")
        self.assertIn("Negative Cycle Detected : No", out)
        self.assertIn("A -> A : Distance =  0, Path = A", out)
        self.assertIn("A -> B : Distance =  4, Path = A -> B", out)
        self.assertIn("A -> C : Distance =  7, Path = A -> B -> C", out)
        self.assertIn("A -> D : Distance = 12, Path = A -> B -> D", out)
        self.assertIn("A -> E : Distance =  7, Path = A -> E", out)

    def test_q17_n_queens_4x4(self) -> None:
        out = self._stdout("17_n_queens_4x4")
        self.assertIn("Total Solutions : 2", out)
        self.assertIn("[1, 3, 0, 2] (1-based: [2, 4, 1, 3])", out)
        self.assertIn("[2, 0, 3, 1] (1-based: [3, 1, 4, 2])", out)
        board_rows = [
            line for line in out.splitlines() if re.match(r"^\s+[Q.](\s+[Q.]){3}\s*$", line)
        ]
        self.assertEqual(len(board_rows), 8)
        self._assert_n_queens_board(board_rows[:4], 4)
        self._assert_n_queens_board(board_rows[4:], 4)

    def test_q18_n_queens_8x8(self) -> None:
        out = self._stdout("18_n_queens_8x8")
        self.assertIn("Total Valid Sols    : 92", out)
        self.assertIn("Solution 1 (1-based column vector) : [1, 5, 8, 6, 3, 7, 2, 4]", out)
        self.assertIn("Solution 2 (1-based column vector) : [1, 6, 8, 3, 7, 4, 2, 5]", out)
        board_rows = [
            line for line in out.splitlines() if re.match(r"^\s+[Q.](\s+[Q.]){7}\s*$", line)
        ]
        self.assertEqual(len(board_rows), 16)
        self._assert_n_queens_board(board_rows[:8], 8)
        self._assert_n_queens_board(board_rows[8:], 8)

    def test_q19_hamiltonian_cycles_4v_g1(self) -> None:
        out = self._stdout("19_hamiltonian_cycles_4v_g1")
        self.assertIn("Cycle 1       : A -> B -> C -> D -> A", out)
        self.assertIn("Cycle 2       : A -> D -> C -> B -> A", out)
        self.assertIn("Total Cycles  : 2 found", out)

    def test_q20_hamiltonian_cycles_4v_g2(self) -> None:
        out = self._stdout("20_hamiltonian_cycles_4v_g2")
        self.assertIn("Cycle 1         : A -> B -> D -> C -> A", out)
        self.assertIn("Cycle 2         : A -> C -> D -> B -> A", out)
        self.assertIn("Total Cycles    : 2 found", out)

    def test_q21_hamiltonian_cycles_5v(self) -> None:
        out = self._stdout("21_hamiltonian_cycles_5v")
        self.assertIn("Cycle 1         : A -> B -> C -> D -> E -> A", out)
        self.assertIn("Cycle 2         : A -> E -> D -> C -> B -> A", out)
        self.assertIn("Total Cycles    : 2 found", out)

    def test_q22_tsp_5_cities_exact_vs_nn(self) -> None:
        out = self._stdout("22_tsp_5_cities_exact_vs_nn")
        self.assertIn("Exact Optimal Tour     : A -> B -> C -> E -> D -> A (cost = 90)", out)
        self.assertIn("Nearest Neighbour Tour : A -> B -> D -> E -> C -> A (cost = 95)", out)
        self.assertIn("Absolute Error         : 5", out)
        self.assertIn("Relative Error         : 5.56%", out)


if __name__ == "__main__":
    unittest.main()
