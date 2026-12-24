#!/usr/bin/env bash
# Regenerate static S(q) data and manuscript figures (run from repository root).
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$ROOT"

SIM="${MOSAIQ_SIMULATOR:-./simulator/build/mosaiq_simulator}"
if [[ ! -x "$SIM" ]]; then
  echo "Error: build the simulator first:" >&2
  echo "  cmake -S simulator -B simulator/build -DCMAKE_BUILD_TYPE=Release" >&2
  echo "  cmake --build simulator/build --target mosaiq_simulator" >&2
  exit 1
fi

RS="${1:-1}"
GAMMAS="${2:-10,50,100,150}"

echo "Running gamma sweep: r_s=${RS}, Gamma=${GAMMAS} (q in [0.1, 50.0], step 0.05)..."
echo "Note: large q and dynamic omega bounds make this slow (often several hours)."
"$SIM" --pathway zeta-rpa --gamma-sweep "$RS" "$GAMMAS"
if [[ ! -f output/output_Sq_gamma_zeta.dat ]]; then
  echo "Error: zeta-rpa gamma-sweep did not write output/output_Sq_gamma_zeta.dat" >&2
  exit 1
fi

echo "Running StandardRPA companion sweep for small-q pairing..."
"$SIM" --pathway standard-rpa --gamma-sweep "$RS" "$GAMMAS"
if [[ ! -f output/output_Sq_gamma_standard.dat ]]; then
  echo "Error: standard-rpa gamma-sweep did not write output/output_Sq_gamma_standard.dat" >&2
  exit 1
fi
# plot_Sq_gamma.py still reads the CLI default name. Restore that default from the
# pathway-specific ZetaRPA file after the StandardRPA sweep overwrites it.
cp output/output_Sq_gamma_zeta.dat output/output_Sq_gamma.dat

echo "Rendering Sq_gamma PDF figures..."
python3 scripts/plot_Sq_gamma.py

echo "Done. Figures: output/Sq_gamma_{ee,ii,ei}.pdf"
