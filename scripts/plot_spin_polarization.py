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
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))

import matplotlib as mpl
import matplotlib.pyplot as plt
import numpy as np
from matplotlib.colors import Normalize
from matplotlib.patches import Rectangle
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
COLOR_STONER = "#4c6ef5"
COLOR_LAM0 = "#2f9e44"
COLOR_LAM = "#c92a2a"
COLOR_M2_L = "#1f3b73"
COLOR_M2_T = "#c92a2a"
COLOR_QC = "#ffffff"
COLOR_WC = "#ffe066"

_KEY_VAL = re.compile(r"([A-Za-z][A-Za-z0-9\-]*)=([-+0-9.eE]+)")


def _configure_text() -> None:
    """Avoid usetex and accidental mathtext parsing of plain footnotes."""
    apply_pdf_rcparams(
        {
            "text.usetex": False,
            "mathtext.default": "regular",
            "axes.formatter.use_mathtext": False,
            "axes.titlepad": 10.0,
            "axes.labelpad": 6.0,
        }
    )


def _header_kv(path: Path) -> dict[str, float]:
    out: dict[str, float] = {}
    for line in path.read_text().splitlines():
        if not line.startswith("#"):
            break
        for key, val in _KEY_VAL.findall(line.replace("_", "-")):
            try:
                out[key] = float(val)
            except ValueError:
                continue
    return out


def _footer_plain(path: Path) -> str:
    """ASCII footer only — no _, no $, no mathtext."""
    for line in path.read_text().splitlines():
        if line.startswith("#") and "=" in line and "columns" not in line.lower():
            text = line[1:].strip().replace("_", "-").replace("$", "")
            if len(text) > 100:
                text = text[:97] + "..."
            return text
    return path.name


def _save(fig: mpl.figure.Figure, stem: str) -> Path:
    out = spin_polarization_output_path(stem)
    out.parent.mkdir(parents=True, exist_ok=True)
    fig.savefig(out, format="pdf", dpi=300, bbox_inches="tight", pad_inches=0.15)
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
    kv = _header_kv(path)
    omega_c = kv.get("omega-c", kv.get("omega_c", float("nan")))

    _configure_text()
    fig, ax = plt.subplots(figsize=(5.8, 3.9))
    if in_win.any():
        ax.axvspan(
            float(omega[in_win].min()),
            float(omega[in_win].max()),
            color="#d0ebff",
            alpha=0.35,
            zorder=0,
        )
    if np.isfinite(omega_c):
        ax.axvline(omega_c, color="#748ffc", lw=1.2, ls=":", label=r"$\omega_c$")

    ax.plot(omega, im0, color=COLOR_CHI0, lw=2.0, label=r"Im $\chi_\perp^{0}$")
    ax.plot(omega, im4, color=COLOR_STONER, lw=1.5, ls="--", label="Stoner")
    ax.plot(omega, im_l0, color=COLOR_LAM0, lw=1.7, label=r"SCR $\lambda=0$")
    ax.plot(omega, im_l, color=COLOR_LAM, lw=2.0, label=r"SCR $\lambda>0$")

    ax.set_xlabel(r"$\omega$ (Hartree)")
    ax.set_ylabel(r"Im $\chi_\perp$")
    ax.set_title("Transverse dynamical Im at fixed small q")
    ax.xaxis.set_major_locator(MaxNLocator(nbins=6))
    ax.yaxis.set_major_locator(MaxNLocator(nbins=6))
    ax.legend(frameon=False, fontsize=8, loc="best")
    ax.grid(True, alpha=0.25)
    ax.annotate(
        _footer_plain(path),
        xy=(0.0, -0.22),
        xycoords="axes fraction",
        fontsize=6.5,
        color="#555555",
        annotation_clip=False,
    )
    fig.tight_layout()
    return _save(fig, "spin_polarization_im_chi_perp")


def plot_m2_vs_lambda(path: Path) -> Path:
    table = np.loadtxt(path, comments="#")
    lam = table[:, 0]
    m2_l = table[:, 1]
    m2_t = table[:, 2]

    _configure_text()
    fig, ax = plt.subplots(figsize=(5.8, 3.9))
    ax.plot(lam, m2_l / m2_l[0], color=COLOR_M2_L, lw=2.2, label=r"$\langle m^2\rangle$ (L, 1st)")
    ax.plot(
        lam,
        m2_t / m2_t[0],
        color=COLOR_M2_T,
        lw=2.2,
        ls="--",
        label=r"$\langle m^2\rangle_\perp$ (T, 2nd)",
    )
    ax.axhline(1.0, color="#adb5bd", lw=0.9, ls=":")
    ax.set_xlabel(r"$\lambda$")
    ax.set_ylabel(r"$\langle m^2\rangle(\lambda)/\langle m^2\rangle(0)$")
    ax.set_title(r"SCR mode coupling: $\lambda$ increases, $\langle m^2\rangle$ falls")
    ax.xaxis.set_major_locator(MaxNLocator(nbins=6))
    ax.yaxis.set_major_locator(MaxNLocator(nbins=6))
    ax.set_ylim(0.80, 1.02)
    ax.legend(frameon=False, fontsize=8, loc="upper right")
    ax.grid(True, alpha=0.25)
    ax.annotate(
        _footer_plain(path),
        xy=(0.0, -0.22),
        xycoords="axes fraction",
        fontsize=6.5,
        color="#555555",
        annotation_clip=False,
    )
    fig.tight_layout()
    return _save(fig, "spin_polarization_m2_vs_lambda")


def plot_scr_window(path: Path) -> Path:
    table = np.loadtxt(path, comments="#")
    q = table[:, 0]
    omega = table[:, 1]
    mask = table[:, 2]
    im = table[:, 3]
    # Export writes nested (iq, iw) with iw fastest — reshape (n_q+1, n_w+1).
    n_q = len(np.unique(np.round(q, decimals=12)))
    n_w = len(np.unique(np.round(omega, decimals=12)))
    Q = q.reshape(n_q, n_w)
    W = omega.reshape(n_q, n_w)
    M = mask.reshape(n_q, n_w)
    Im = np.clip(im.reshape(n_q, n_w), a_min=0.0, a_max=None)

    kv = _header_kv(path)
    q_c = kv.get("q-c", float("nan"))
    omega_c = kv.get("omega-c", float("nan"))

    _configure_text()
    fig, ax = plt.subplots(figsize=(6.2, 4.6))

    vmax = float(np.percentile(Im[np.isfinite(Im)], 99.5)) if np.any(np.isfinite(Im)) else 1.0
    if not (vmax > 0.0):
        vmax = max(float(np.nanmax(Im)), 1.0e-12)
    norm = Normalize(vmin=0.0, vmax=vmax)
    # Lindhard-style filled contours + white isolines (plot_lindhard_t0_2d / plot_Sqw).
    fill_levels = np.linspace(0.0, vmax, 150)
    line_levels = np.linspace(0.0, vmax, 60)[1:-1]
    cf = ax.contourf(Q, W, Im, levels=fill_levels, cmap="magma", norm=norm, extend="max")
    ax.contour(
        Q,
        W,
        Im,
        levels=line_levels,
        colors="white",
        linewidths=0.35,
        alpha=0.55,
        zorder=2,
    )
    cbar = fig.colorbar(cf, ax=ax, pad=0.02, fraction=0.046)
    cbar.set_label(r"Im $\chi_\perp^{0}(q,\omega)$")
    cbar.ax.yaxis.set_major_locator(MaxNLocator(nbins=6))

    # Dim outside-SCR region; keep spectrum readable underneath.
    outside = np.ma.masked_where(M > 0.5, np.ones_like(M))
    ax.pcolormesh(
        Q,
        W,
        outside,
        cmap="gray",
        shading="auto",
        alpha=0.28,
        vmin=0.0,
        vmax=1.0,
        zorder=3,
    )

    if np.isfinite(q_c) and np.isfinite(omega_c):
        ax.add_patch(
            Rectangle(
                (0.0, 0.0),
                q_c,
                omega_c,
                fill=False,
                edgecolor="#66d9e8",
                linewidth=1.8,
                zorder=5,
                label="SCR control window",
            )
        )
        ax.axvline(q_c, color="#ffffff", lw=1.4, ls="--", zorder=6, label=r"$q_c$")
        ax.axhline(omega_c, color="#ffe066", lw=1.4, ls="--", zorder=6, label=r"$\omega_c$")

    ax.set_xlabel(r"$q$")
    ax.set_ylabel(r"$\omega$ (Hartree)")
    ax.set_title(r"Im $\chi_\perp^{0}$ with SCR control window")
    ax.xaxis.set_major_locator(MaxNLocator(nbins=7))
    ax.yaxis.set_major_locator(MaxNLocator(nbins=7))
    ax.legend(frameon=False, fontsize=8, loc="upper right")
    ax.annotate(
        _footer_plain(path) + "  |  grey wash = outside SCR control | grid 400x400",
        xy=(0.0, -0.20),
        xycoords="axes fraction",
        fontsize=6.5,
        color="#555555",
        annotation_clip=False,
    )
    fig.tight_layout()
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
