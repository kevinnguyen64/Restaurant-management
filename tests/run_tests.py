from pathlib import Path
import os
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
TESTS = ROOT / "tests"


def run_program(executable, filename):
    given_input = (TESTS / filename).read_text()
    result = subprocess.run([str(executable)], input=given_input,
                            text=True, capture_output=True, timeout=15)
    if result.returncode != 0:
        raise RuntimeError(f"Program failed: {result.stderr}")
    return result.stdout


def check(label, condition, results):
    results.append((label, bool(condition)))


def main():
    checks = []
    with tempfile.TemporaryDirectory(prefix="cs210_test_") as tmp:
        binary = Path(tmp) / ("restaurant.exe" if os.name == "nt" else "restaurant")
        build = subprocess.run(["g++", "-std=c++17", "-Wall", "-Wextra",
                                "-Wpedantic", str(ROOT / "main.cpp"), "-o", str(binary)],
                               capture_output=True, text=True)
        check("C++17 compilation with -Wall -Wextra -Wpedantic", build.returncode == 0, checks)
        if build.returncode != 0:
            print(build.stderr)
            return 1
        check("No compiler warnings", not build.stderr.strip(), checks)

        sample = run_program(binary, "sample_input.txt")
        edge = run_program(binary, "edge_cases_input.txt")
        (TESTS / "sample_output.txt").write_text(sample)
        (TESTS / "edge_cases_output.txt").write_text(edge)

        check("Queue adds two customers", sample.count("Customer added to waiting list.") == 2, checks)
        check("Queue seats customers FIFO", sample.index("Seated Alex at table 1.") < sample.index("Seated Taylor at table 2."), checks)
        check("Linked list creates three tickets", all(f"Created ticket {i}" in sample for i in (1001, 1002, 1003)), checks)
        check("Next kitchen ticket finds earliest pending", "Next kitchen ticket: 1001, Table 1, Burger" in sample, checks)
        check("Ticket completion updates status", "Ticket 1001 marked completed." in sample and "Ticket 1002 marked completed." in sample, checks)
        check("Table clears after tickets complete", "Table 1 is now available." in sample, checks)
        check("Hash table searches by customer ID", "Customer: Taylor, ID 112, Party size 3" in sample, checks)
        check("BST finds menu food", "Found: 2. Pizza" in sample, checks)
        check("BST in-order traversal sorts menu IDs", "Food menu (sorted by ID):\n1. Burger\n2. Pizza\n3. Salad\n4. Pasta" in sample, checks)
        check("Graph BFS finds a three-hallway route", "Route: Entrance -> Register -> Dining Area -> Kitchen\nHallways used: 3" in sample, checks)
        check("Insertion sort ranks tables by pending tickets", "Table 1: 2 pending ticket(s)\nTable 2: 1 pending ticket(s)" in sample, checks)
        check("Empty queue handled", "No customers are waiting." in edge, checks)
        check("Orders on empty tables rejected", "Cannot order. Table is not occupied." in edge, checks)
        check("Party size zero rejected", edge.count("Could not add customer.") >= 1, checks)
        check("Duplicate customer ID rejected", edge.count("Could not add customer.") >= 2, checks)
        check("Unavailable table rejected", "Table is not available." in edge, checks)
        check("Menu ID not found handled", "Food item not found." in edge, checks)
        check("Invalid area number handled", "Invalid area number." in edge, checks)
        check("Unknown ticket handled", "Ticket not found or already completed." in edge, checks)
        check("Invalid menu choice handled", "Invalid option." in edge, checks)
        check("Both sample runs exit normally", sample.rstrip().endswith("Goodbye!") and edge.rstrip().endswith("Goodbye!"), checks)

    print("CS210 Restaurant Management System: Test Results")
    print("=" * 54)
    for name, passed in checks:
        print(f"{'PASS' if passed else 'FAIL'}  {name}")
    count = sum(ok for _, ok in checks)
    print(f"\n{count}/{len(checks)} checks passed")
    (TESTS / "test_results.txt").write_text("CS210 Restaurant Management System: Test Results\n" + "=" * 54 + "\n" +
        "\n".join(("PASS" if result else "FAIL") + "  " + label for label, result in checks) +
        f"\n\n{count}/{len(checks)} checks passed\n")
    return 0 if count == len(checks) else 1


if __name__ == "__main__":
    sys.exit(main())
