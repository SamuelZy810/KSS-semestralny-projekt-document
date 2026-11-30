"""Integration checks for the pinned ns-3 VANET experiment."""
import csv
import io
import math
import os
from pathlib import Path
import subprocess
import unittest


class VanetResultsTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        home = os.environ.get("NS3_HOME")
        if not home or not (Path(home) / "ns3").is_file():
            raise unittest.SkipTest("NS3_HOME must point to a built ns-3 tree; simulator not validated")
        cls.home = Path(home)
        if not (cls.home / "scratch" / "vanet-routing.cc").is_file():
            raise unittest.SkipTest("copy simulations/vanet-routing.cc to NS3_HOME/scratch and build first")

    def run_scenario(self, protocol, nodes, seed=7):
        return subprocess.run(
            [str(self.home / "ns3"), "run", "--no-build",
             f"scratch/vanet-routing --protocol={protocol} --nodes={nodes} --seed={seed}"],
            cwd=self.home, text=True, capture_output=True, timeout=120,
        )

    def test_parameter_matrix_and_csv_metrics(self):
        for protocol in ("AODV", "DSR"):
            for nodes in (20, 60):
                with self.subTest(protocol=protocol, nodes=nodes):
                    run = self.run_scenario(protocol, nodes)
                    self.assertEqual(run.returncode, 0, run.stderr)
                    rows = list(csv.reader(io.StringIO(run.stdout)))
                    self.assertEqual(len(rows), 1, run.stdout)
                    self.assertEqual(len(rows[0]), 7)
                    label, size, seed, tx, rx, pdr, delay = rows[0]
                    self.assertEqual((label, size, seed), (protocol, str(nodes), "7"))
                    tx, rx = int(tx), int(rx)
                    self.assertGreater(tx, 0)
                    self.assertGreaterEqual(rx, 0)
                    self.assertLessEqual(rx, tx)
                    self.assertTrue(math.isclose(float(pdr), rx / tx, abs_tol=0.000001))
                    if rx:
                        self.assertGreaterEqual(float(delay), 0)
                    else:
                        self.assertEqual(delay, "NA")

    def test_repeat_is_identical(self):
        first = self.run_scenario("AODV", 20, 7)
        second = self.run_scenario("AODV", 20, 7)
        self.assertEqual(first.returncode, 0, first.stderr)
        self.assertEqual(second.returncode, 0, second.stderr)
        self.assertEqual(first.stdout, second.stdout)

    def test_invalid_parameters_rejected(self):
        for protocol, nodes, seed in (("GPSR", 20, 7), ("AODV", 21, 7), ("DSR", 60, 0)):
            with self.subTest(protocol=protocol, nodes=nodes, seed=seed):
                run = self.run_scenario(protocol, nodes, seed)
                self.assertNotEqual(run.returncode, 0)
                self.assertIn("Expected --protocol", run.stderr)


if __name__ == "__main__":
    unittest.main()
