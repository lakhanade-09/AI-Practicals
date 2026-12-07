"""Compile the standalone programs and check the published console examples."""
import argparse
import math
import re
import subprocess
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent


def run_case(program, data):
    run = subprocess.run([program], input=data, text=True, capture_output=True,
                         timeout=30, check=True)
    return run.stdout


def verify(folder, temporary):
    checks = 0
    for compiler, standard, suffix in [('gcc', 'c11', 'c'), ('g++', 'c++17', 'cpp')]:
        executable = temporary / f'{folder.name}-{suffix}.exe'
        subprocess.run([compiler, f'-std={standard}', '-pedantic-errors', '-O1',
                        str(folder / f'solution.{suffix}'), '-lm', '-o', executable],
                       check=True)
        samples = folder / 'cpp-samples' if suffix == 'cpp' and (folder / 'cpp-samples').is_dir() else folder
        for sample in sorted(samples.glob('input*.txt')):
            expected = samples / sample.name.replace('input', 'output', 1)
            if run_case(executable, sample.read_text()) != expected.read_text():
                raise AssertionError(f'{folder.name} {suffix}: {sample.name} output mismatch')
            checks += 1
        if folder.name == 'PS42':
            # For this cosine model the exact optimum is the zenith clamped to the tilt range.
            for zenith, low, high in [(20, 0, 90), (22, 0, 90), (30, 0, 90),
                                      (40, 0, 90), (40, 0, 30), (0, 25, 25)]:
                output = run_case(executable, f'{zenith} {low} {high} 5 40\n')
                result = re.search(r'Optimized tilt: ([\d.]+) degrees \| ([\d.]+) kWh', output)
                ideal = min(high, max(low, zenith))
                energy = 5 * math.cos(math.radians(ideal - zenith))
                if (not result or abs(float(result[1]) - ideal) > .02
                        or abs(float(result[2]) - energy) > .001):
                    raise AssertionError(f'{folder.name} {suffix}: {zenith}° physics check')
                checks += 1
    return checks


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('problem', nargs='?', help='One folder, for example PS42')
    args = parser.parse_args()
    folders = sorted(path for path in ROOT.glob('PS*') if path.is_dir())
    if args.problem:
        folders = [path for path in folders if path.name == args.problem.upper()]
        if not folders:
            parser.error('Unknown problem folder')
    with tempfile.TemporaryDirectory() as directory:
        count = sum(verify(folder, Path(directory)) for folder in folders)
    print(f'Passed {count} runs across {len(folders)} problem folders.')

