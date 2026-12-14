#!/usr/bin/env python3

# ==========================================================================
# MOSAIQ-LINDHARD ENGINE
# Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
#
# Spin-polarization (Stages 3–5) diagnostic figures from export_spin_polarization.
# Data and PDFs live under output/spin-polarization/ — not APS manuscript figure set.
# Does not use charge Zeta / 7/40 pathways.
# ==========================================================================

"""Plot SCR control-window spin diagnostics from output/spin-polarization/*.dat."""

from __future__ import annotations

import argparse
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))

import matplotlib.pyplot as plt
import numpy as np
from matplotlib.colors import ListedColormap
from matplotlib.ticker import MaxNLocator

from plot_common import (
    OUTPUT_SPIN_POLARIZATION_DIR,
    apply_pdf_rcparams,
    spin_polarization_output_path,
)

IM_DAT = OUTPUT_SPIN_POLARIZATION_DIR / "spin_polarization_im_chi_perp.dat"
M2_DAT = OUTPUT_SPIN_POLARIZATION_DIR / "spin_polarization_m2_vs_lambda.dat"
WIN_DAT = OUTPUT_SPIN_POLARIZATION_DIR / "spin_polarization_scr_window.dat"

COLOR_CHI0 = "#1f3b73"
COLOR_STONER = "#5c7cfa"
COLOR_LAM0 = "#2f9e44"
COLOR_LAM = "#c92a2a"
COLOR_M2_L = "#1f3b73"
COLOR_M2_T = "#c92a2a"


def _load_header_meta(path: Path) -> str:
    """Plain-text footer: no underscores (avoids mathtext subscript parsing)."""
    lines = path.read_text().splitlines()
    meta = [ln[1:].strip() for ln in lines if ln.startswith("#") and "=" in ln]
    if not meta:
        return path.name
    # q_c -> q-c, omega_c -> omega-c, etc.; keep ASCII readable under the axes.
    text = " | ".join(meta[:2]).replace("_", "-")
    if len(text) > 110:
        text = text[:107] + "..."
    return text


def _save(fig: plt.Figure, stem: str) -> Path:
    out = spin_polarization_output_path(stem)
    out.parent.mkdir(parents=True, exist_ok=True)
    # Leave a footer band so meta is not clipped by bbox_inches="tight".
    fig.subplots_adjust(left=0.14, right=0.98, bottom=0.18, top=0.88)
    fig.savefig(out, format="pdf", dpi=300)
    plt.close(fig)
    return out


def plot_im_chi_perp(path: Path) -> Path:
    table = np.loadtxt(path, comments="#")
    omega = table[:, 0]
    im0 = table[:, 1]
    im4 = table[:, 2]
    im_l0 = table[:, 3]
    im_l = table[:, 4]
    in_win = table[:, 5].astype(bool)

    apply_pdf_rcparams()
    fig, ax = plt.subplots(figsize=(5.6, 3.8))
    if in_win.any():
        ax.axvspan(
            float(omega[in_win].min()),
            float(omega[in_win].max()),
            color="#d0ebff",
            alpha=0.45,
            label="SCR control window",
            zorder=0,
        )
    ax.plot(omega, im0, color=COLOR_CHI0, lw=1.8, label=r"Im $\chi_\perp^0$")
    ax.plot(omega, im4, color=COLOR_STONER, lw=1.4, ls="--", label=r"Stoner Im")
    ax.plot(omega, im_l0, color=COLOR_LAM0, lw=1.6, label=r"SCR $\lambda=0$")
    ax.plot(omega, im_l, color=COLOR_LAM, lw=1.8, label=r"SCR $\lambda>0$")
    ax.set_xlabel(r"$\omega$ (Hartree)")
    ax.set_ylabel(r"Im $\chi_\perp$")
    ax.set_title(r"Transverse dynamical Im (fixed small $q$)")
    ax.xaxis.set_major_locator(MaxNLocator(nbins=6, prune=None))
    ax.yaxis.set_major_locator(MaxNLocator(nbins=6, prune=None))
    ax.legend(frameon=False, fontsize=8, loc="upper right")
    ax.grid(True, alpha=0.25)
    fig.text(0.14, 0.02, _load_header_meta(path), fontsize=6.5, color="#555555")
    return _save(fig, "spin_polarization_im_chi_perp")


def plot_m2_vs_lambda(path: Path) -> Path:
    table = np.loadtxt(path, comments="#")
    lam = table[:, 0]
    m2_l = table[:, 1]
    m2_t = table[:, 2]

    apply_pdf_rcparams()
    fig, ax = plt.subplots(figsize=(5.6, 3.8))
    ax.plot(
        lam,
        m2_l / m2_l[0],
        color=COLOR_M2_L,
        lw=2.0,
        label=r"$\langle m^{2}\rangle$ (1st, L)",
    )
    ax.plot(
        lam,
        m2_t / m2_t[0],
        color=COLOR_M2_T,
        lw=2.0,
        ls="--",
        label=r"$\langle m^{2}\rangle_{\perp}$ (2nd, T)",
    )
    ax.axhline(1.0, color="#868e96", lw=0.8, ls=":")
    ax.set_xlabel(r"$\lambda$")
    ax.set_ylabel(r"normalized $\langle m^{2}\rangle$")
    ax.set_title(r"SCR: larger $\lambda$ suppresses $\langle m^{2}\rangle$")
    ax.xaxis.set_major_locator(MaxNLocator(nbins=6))
    ax.yaxis.set_major_locator(MaxNLocator(nbins=6))
    ax.legend(frameon=False, fontsize=8, loc="upper right")
    ax.grid(True, alpha=0.25)
    fig.text(0.14, 0.02, _load_header_meta(path), fontsize=6.5, color="#555555")
    return _save(fig, "spin_polarization_m2_vs_lambda")


def plot_scr_window(path: Path) -> Path:
    table = np.loadtxt(path, comments="#")
    q = table[:, 0]
    omega = table[:, 1]
    mask = table[:, 2]
    n_q = len(np.unique(np.round(q, decimals=12)))
    n_w = len(np.unique(np.round(omega, decimals=12)))
    Q = q.reshape(n_q, n_w)
    W = omega.reshape(n_q, n_w)
    M = mask.reshape(n_q, n_w)

    apply_pdf_rcparams()
    fig, ax = plt.subplots(figsize=(5.6, 4.2))
    cmap = ListedColormap(["#ffe3e3", "#d3f9d8"])
    ax.pcolormesh(Q, W, M, cmap=cmap, shading="auto", vmin=0, vmax=1)
    ax.set_xlabel(r"$q$")
    ax.set_ylabel(r"$\omega$ (Hartree)")
    ax.set_title("SCR control window (green: in, red: outside)")
    ax.xaxis.set_major_locator(MaxNLocator(nbins=7))
    ax.yaxis.set_major_locator(MaxNLocator(nbins=7))
    fig.text(0.14, 0.02, _load_header_meta(path), fontsize=6.5, color="#555555")
    return _save(fig, "spin_polarization_scr_window")


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument(
        "--dat-dir",
        type=Path,
        default=OUTPUT_SPIN_POLARIZATION_DIR,
        help="directory with spin_polarization_*.dat (default: output/spin-polarization/)",
    )
    args = parser.parse_args()

    im_path = args.dat_dir / IM_DAT.name
    m2_path = args.dat_dir / M2_DAT.name
    win_path = args.dat_dir / WIN_DAT.name
    for p in (im_path, m2_path, win_path):
        if not p.is_file():
            raise SystemExit(
                f"Missing {p}. Run: simulator/build/tests/export_spin_polarization "
                f"from the repo root (writes output/spin-polarization/ by default)."
            )

    outs = [
        plot_im_chi_perp(im_path),
        plot_m2_vs_lambda(m2_path),
        plot_scr_window(win_path),
    ]
    for o in outs:
        print(f"Wrote {o}")


if __name__ == "__main__":
    main()
