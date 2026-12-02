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

    def _assert_lines_in_order(self, out: str, expected_lines: list[str]) -> None:
        lines = out.splitlines()
        self.assertEqual(lines, expected_lines)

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
                self.assertTrue(run.stdout.endswith("\n"), f"Stdout does not end with newline for {stem}")
                self.assertFalse(run.stdout.endswith("\n\n"), f"Trailing blank line in {stem}")
                self.assertNotIn("\r", run.stdout, f"Unexpected CR in {stem}")

    def test_03_consistent_output_formatting(self) -> None:
        complexity_stems = {
            "01_shell_sort_knuth",
            "02_shell_sort_ordinary",
            "03_heap_sort_max_asc",
            "04_heap_sort_min_desc",
            "09_kruskal_mst_5v",
            "10_kruskal_mst_7v",
            "17_n_queens_4x4",
            "18_n_queens_8x8",
            "19_hamiltonian_cycles_4v_g1",
            "20_hamiltonian_cycles_4v_g2",
            "21_hamiltonian_cycles_5v",
        }
        for path in self.c_files:
            stem = path.stem
            with self.subTest(file=stem):
                out = self._stdout(stem)
                lines = out.splitlines()
                self.assertGreaterEqual(len(lines), 1)
                self.assertNotIn("=" * 10, out, f"Unexpected legacy banner in {stem}")
                self.assertNotIn("\nInput:\n", out, f"Unexpected Input header in {stem}")
                self.assertNotIn("\nOutput:\n", out, f"Unexpected Output header in {stem}")
                self.assertNotRegex(lines[0], r"^Question \d{2}:")
                for line in lines:
                    self.assertEqual(line, line.rstrip(), f"Trailing whitespace in {stem}: {line!r}")
                if stem in complexity_stems:
                    self.assertRegex(
                        lines[-1],
                        r"^Time Complexity: .+ \| Space Complexity: .+$",
                        f"Missing or malformed complexity line in {stem}",
                    )

    def test_q01_shell_sort_knuth(self) -> None:
        out = self._stdout("01_shell_sort_knuth")
        self._assert_lines_in_order(
            out,
            [
                "Sorted array: 36 38 46 69 82 85 96",
                "Time Complexity: O(n^(3/2)) worst, O(n log n) best | Space Complexity: O(1)",
            ],
        )

    def test_q02_shell_sort_ordinary(self) -> None:
        out = self._stdout("02_shell_sort_ordinary")
        self._assert_lines_in_order(
            out,
            [
                "Sorted array: 25 38 46 64 67 69 85",
                "Time Complexity: O(n^2) worst, O(n log n) best | Space Complexity: O(1)",
            ],
        )

    def test_q03_heap_sort_max_asc(self) -> None:
        out = self._stdout("03_heap_sort_max_asc")
        self._assert_lines_in_order(
            out,
            [
                "Sorted array: 25 25 38 46 67 69 82 96 105 236",
                "Time Complexity: O(n log n) | Space Complexity: O(1)",
            ],
        )

    def test_q04_heap_sort_min_desc(self) -> None:
        out = self._stdout("04_heap_sort_min_desc")
        self._assert_lines_in_order(
            out,
            [
                "Sorted array: 96 82 67 46 37 29 26 25",
                "Time Complexity: O(n log n) | Space Complexity: O(1)",
            ],
        )

    def test_q05_fractional_knapsack_cap50(self) -> None:
        out = self._stdout("05_fractional_knapsack_cap50")
        self._assert_lines_in_order(
            out,
            [
                "Weight: 10, Profit: 60, Ratio: 6.00, Fraction: 1.00",
                "Weight: 20, Profit: 100, Ratio: 5.00, Fraction: 1.00",
                "Weight: 30, Profit: 120, Ratio: 4.00, Fraction: 0.67",
                "Maximum profit: 240.00",
            ],
        )

    def test_q06_fractional_knapsack_cap60(self) -> None:
        out = self._stdout("06_fractional_knapsack_cap60")
        self._assert_lines_in_order(
            out,
            [
                "Selected items:",
                "Weight: 20, Profit: 100, Ratio: 5.00, Fraction: 1.00",
                "Weight: 10, Profit: 50, Ratio: 5.00, Fraction: 1.00",
                "Weight: 30, Profit: 120, Ratio: 4.00, Fraction: 1.00",
                "Maximum profit: 270.00",
            ],
        )

    def test_q07_knapsack_01_greedy_cap60(self) -> None:
        out = self._stdout("07_knapsack_01_greedy_cap60")
        self._assert_lines_in_order(
            out,
            [
                "Selected items (weight, profit):",
                "  weight=20, profit=100, ratio=5.00",
                "  weight=10, profit=50, ratio=5.00",
                "  weight=30, profit=120, ratio=4.00",
                "Maximum profit: 270",
            ],
        )

    def test_q08_knapsack_01_greedy_cap50(self) -> None:
        out = self._stdout("08_knapsack_01_greedy_cap50")
        self._assert_lines_in_order(
            out,
            [
                "Selected items (weight, profit):",
                "  (10, 60)",
                "  (20, 100)",
                "Maximum profit: 160",
            ],
        )

    def test_q09_kruskal_mst_5v(self) -> None:
        out = self._stdout("09_kruskal_mst_5v")
        self._assert_lines_in_order(
            out,
            [
                "MST edges:",
                "B - C : 1",
                "A - B : 2",
                "B - D : 4",
                "C - E : 6",
                "Total MST cost: 13",
                "Time Complexity: O(E log E) | Space Complexity: O(V + E)",
            ],
        )

    def test_q10_kruskal_mst_7v(self) -> None:
        out = self._stdout("10_kruskal_mst_7v")
        self._assert_lines_in_order(
            out,
            [
                "MST edges:",
                "B - D : 5",
                "A - B : 6",
                "C - F : 9",
                "E - F : 10",
                "B - C : 11",
                "F - G : 12",
                "Total MST cost: 53",
                "Time Complexity: O(E log E) | Space Complexity: O(V + E)",
            ],
        )

    def test_q11_sum_of_subsets_30(self) -> None:
        out = self._stdout("11_sum_of_subsets_30")
        self._assert_lines_in_order(
            out,
            [
                "Subsets with sum 30:",
                "{ 5 10 15 }",
                "{ 5 12 13 }",
                "{ 12 18 }",
            ],
        )
        for subset in ([5, 10, 15], [5, 12, 13], [12, 18]):
            self.assertEqual(sum(subset), 30)

    def test_q12_sum_of_subsets_27(self) -> None:
        out = self._stdout("12_sum_of_subsets_27")
        self._assert_lines_in_order(
            out,
            [
                "Subsets with sum 27:",
                "{ 4 7 16 }",
                "{ 7 9 11 }",
                "{ 11 16 }",
            ],
        )
        for subset in ([4, 7, 16], [7, 9, 11], [11, 16]):
            self.assertEqual(sum(subset), 27)

    def test_q13_tsp_exact_vs_approx(self) -> None:
        out = self._stdout("13_tsp_exact_vs_approx")
        self._assert_lines_in_order(
            out,
            [
                "Optimal tour: A -> C -> B -> D -> A (Cost: 56)",
                "Nearest Neighbour tour: A -> B -> C -> D -> A (Cost: 58)",
                "Approximation error: 2 (3.57%)",
            ],
        )

    def test_q14_merge_sort_transactions(self) -> None:
        out = self._stdout("14_merge_sort_transactions")
        self._assert_lines_in_order(
            out,
            [
                "Sorted transactions: 25 25 38 46 67 69 82 96",
            ],
        )

    def test_q15_dijkstra_shortest_path(self) -> None:
        out = self._stdout("15_dijkstra_shortest_path")
        self._assert_lines_in_order(
            out,
            [
                "Shortest paths from A:",
                "A -> A : 0 (A)",
                "A -> B : 4 (A -> B)",
                "A -> C : 7 (A -> B -> C)",
                "A -> D : 12 (A -> B -> D)",
                "A -> E : 7 (A -> E)",
            ],
        )

    def test_q16_bellman_ford_shortest_path(self) -> None:
        out = self._stdout("16_bellman_ford_shortest_path")
        self._assert_lines_in_order(
            out,
            [
                "Shortest paths from A:",
                "A -> A : 0 (A)",
                "A -> B : 4 (A -> B)",
                "A -> C : 7 (A -> B -> C)",
                "A -> D : 12 (A -> B -> C -> D)",
                "A -> E : 7 (A -> E)",
            ],
        )

    def test_q17_n_queens_4x4(self) -> None:
        out = self._stdout("17_n_queens_4x4")
        lines = out.splitlines()
        self.assertIn("Solution 1:", lines)
        self.assertIn("Solution 2:", lines)
        self.assertIn("Total solutions: 2", lines)
        self.assertIn("Time Complexity: O(N!) | Space Complexity: O(N)", lines)
        self.assertRegex(out, r"Execution time: \d+\.\d+ ms")

        board_rows = [
            line for line in lines if re.match(r"^[Q.](\s[Q.]){3}$", line)
        ]
        self.assertEqual(len(board_rows), 8)
        self._assert_n_queens_board(board_rows[:4], 4)
        self._assert_n_queens_board(board_rows[4:], 4)
        self.assertEqual(
            board_rows[:4],
            [". Q . .", ". . . Q", "Q . . .", ". . Q ."],
        )
        self.assertEqual(
            board_rows[4:],
            [". . Q .", "Q . . .", ". . . Q", ". Q . ."],
        )

    def test_q18_n_queens_8x8(self) -> None:
        out = self._stdout("18_n_queens_8x8")
        lines = out.splitlines()
        self.assertIn("Solution 1:", lines)
        self.assertIn("Solution 2:", lines)
        self.assertIn("Total solutions: 92 (showing 2)", lines)
        self.assertIn("Time Complexity: O(N!) | Space Complexity: O(N)", lines)
        self.assertRegex(out, r"Execution time: \d+\.\d+ ms")

        board_rows = [
            line for line in lines if re.match(r"^[Q.](\s[Q.]){7}$", line)
        ]
        self.assertEqual(len(board_rows), 16)
        self._assert_n_queens_board(board_rows[:8], 8)
        self._assert_n_queens_board(board_rows[8:], 8)

    def test_q19_hamiltonian_cycles_4v_g1(self) -> None:
        out = self._stdout("19_hamiltonian_cycles_4v_g1")
        self._assert_lines_in_order(
            out,
            [
                "Hamiltonian cycles from A:",
                "A -> B -> C -> D -> A",
                "A -> D -> C -> B -> A",
                "Time Complexity: O(V!) | Space Complexity: O(V)",
            ],
        )

    def test_q20_hamiltonian_cycles_4v_g2(self) -> None:
        out = self._stdout("20_hamiltonian_cycles_4v_g2")
        self._assert_lines_in_order(
            out,
            [
                "Hamiltonian cycles from A:",
                "A -> B -> D -> C -> A",
                "A -> C -> D -> B -> A",
                "Time Complexity: O(V!) | Space Complexity: O(V)",
            ],
        )

    def test_q21_hamiltonian_cycles_5v(self) -> None:
        out = self._stdout("21_hamiltonian_cycles_5v")
        self._assert_lines_in_order(
            out,
            [
                "Hamiltonian cycles from A:",
                "A -> B -> C -> D -> E -> A",
                "A -> E -> D -> C -> B -> A",
                "Time Complexity: O(V!) | Space Complexity: O(V)",
            ],
        )

    def test_q22_tsp_5_cities_exact_vs_nn(self) -> None:
        out = self._stdout("22_tsp_5_cities_exact_vs_nn")
        self._assert_lines_in_order(
            out,
            [
                "Optimal tour: A -> B -> C -> E -> D -> A (Cost: 90)",
                "Nearest Neighbour tour: A -> B -> D -> E -> C -> A (Cost: 95)",
                "Approximation error: 5 (5.56%)",
            ],
        )


if __name__ == "__main__":
    unittest.main()
