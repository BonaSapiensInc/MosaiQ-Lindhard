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
from matplotlib.colors import Normalize, TwoSlopeNorm
from matplotlib.patches import Rectangle
from matplotlib.ticker import MaxNLocator

from plot_common import (
    OUTPUT_SPIN_POLARIZATION_DIR,
    apply_pdf_rcparams,
    spin_polarization_output_path,
)

IM_DAT = OUTPUT_SPIN_POLARIZATION_DIR / "spin_polarization_im_chi_perp.dat"
M2_DAT = OUTPUT_SPIN_POLARIZATION_DIR / "spin_polarization_m2_vs_lambda.dat"
PERP_MAP_DAT = OUTPUT_SPIN_POLARIZATION_DIR / "spin_polarization_chi_perp_map.dat"
PARA_MAP_DAT = OUTPUT_SPIN_POLARIZATION_DIR / "spin_polarization_chi_parallel_map.dat"
# Compat alias (Im-only columns) still written by export.
WIN_DAT = OUTPUT_SPIN_POLARIZATION_DIR / "spin_polarization_scr_window.dat"

COLOR_CHI0 = "#1f3b73"
COLOR_STONER = "#4c6ef5"
COLOR_LAM0 = "#2f9e44"
COLOR_LAM = "#c92a2a"
COLOR_M2_L = "#1f3b73"
COLOR_M2_T = "#c92a2a"
COLOR_WINDOW = "#66d9e8"
COLOR_QC = "#ffffff"
COLOR_WC = "#ffe066"
COLOR_OMEGA_C_1D = "#748ffc"

_KEY_VAL = re.compile(r"([A-Za-z][A-Za-z0-9\-]*)=([-+0-9.eE]+)")


def _configure_text() -> None:
    """Avoid usetex and accidental mathtext parsing of plain footnotes."""
    apply_pdf_rcparams(
        {
            "text.usetex": False,
            "mathtext.default": "regular",
            "axes.formatter.use_mathtext": False,
            "axes.titlepad": 12.0,
            "axes.labelpad": 7.0,
            "figure.subplot.left": 0.12,
            "figure.subplot.right": 0.96,
            "figure.subplot.bottom": 0.16,
            "figure.subplot.top": 0.90,
            "legend.borderaxespad": 0.6,
            "legend.handlelength": 1.8,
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
            if len(text) > 110:
                text = text[:107] + "..."
            return text
    return path.name


def _save(fig: mpl.figure.Figure, stem: str) -> Path:
    out = spin_polarization_output_path(stem)
    out.parent.mkdir(parents=True, exist_ok=True)
    fig.savefig(out, format="pdf", dpi=300, bbox_inches="tight", pad_inches=0.22)
    plt.close(fig)
    return out


def _load_map(path: Path) -> tuple[np.ndarray, np.ndarray, np.ndarray, np.ndarray, np.ndarray]:
    """Return Q, W, M, Re, Im reshaped to (n_q, n_w). Supports 4- or 5-column tables."""
    table = np.loadtxt(path, comments="#")
    q = table[:, 0]
    omega = table[:, 1]
    mask = table[:, 2]
    n_q = len(np.unique(np.round(q, decimals=12)))
    n_w = len(np.unique(np.round(omega, decimals=12)))
    Q = q.reshape(n_q, n_w)
    W = omega.reshape(n_q, n_w)
    M = mask.reshape(n_q, n_w)
    if table.shape[1] >= 5:
        Re = table[:, 3].reshape(n_q, n_w)
        Im = table[:, 4].reshape(n_q, n_w)
    else:
        Re = np.zeros_like(M)
        Im = table[:, 3].reshape(n_q, n_w)
    return Q, W, M, Re, Im


def _overlay_scr_window(
    ax: plt.Axes,
    Q: np.ndarray,
    W: np.ndarray,
    M: np.ndarray,
    q_c: float,
    omega_c: float,
    *,
    wash_alpha: float = 0.28,
) -> None:
    """Grey outside-SCR wash + control rectangle + q_c / ω_c guides."""
    outside = np.ma.masked_where(M > 0.5, np.ones_like(M))
    ax.pcolormesh(
        Q,
        W,
        outside,
        cmap="gray",
        shading="auto",
        alpha=wash_alpha,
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
                edgecolor=COLOR_WINDOW,
                linewidth=1.8,
                zorder=5,
                label="SCR control window",
            )
        )
        ax.axvline(q_c, color=COLOR_QC, lw=1.35, ls="--", zorder=6, label=r"$q_c$")
        ax.axhline(omega_c, color=COLOR_WC, lw=1.35, ls="--", zorder=6, label=r"$\omega_c$")


def _annotate_footer(ax: plt.Axes, text: str) -> None:
    ax.annotate(
        text,
        xy=(0.0, -0.18),
        xycoords="axes fraction",
        fontsize=6.2,
        color="#555555",
        annotation_clip=False,
    )


def plot_susceptibility_map(
    path: Path,
    *,
    component: str,
    stem: str,
    title: str,
    cbar_label: str,
    cmap_im: str = "magma",
    cmap_re: str = "RdBu_r",
) -> Path:
    """One of the four Re/Im × ⊥/∥ susceptibility maps with SCR overlays."""
    Q, W, M, Re, Im = _load_map(path)
    kv = _header_kv(path)
    q_c = kv.get("q-c", float("nan"))
    omega_c = kv.get("omega-c", float("nan"))

    if component == "re":
        Z = np.nan_to_num(np.asarray(Re, dtype=float), nan=0.0, posinf=0.0, neginf=0.0)
        finite = Z[np.isfinite(Z)]
        vmax = float(np.percentile(np.abs(finite), 99.0)) if finite.size else 1.0
        if not (vmax > 0.0):
            vmax = 1.0e-12
        norm: Normalize | TwoSlopeNorm = TwoSlopeNorm(vmin=-vmax, vcenter=0.0, vmax=vmax)
        cmap = cmap_re
        fill_levels = np.linspace(-vmax, vmax, 151)
        line_levels = np.linspace(-vmax, vmax, 61)[1:-1]
    else:
        # Dissipative display: |Im| so sign convention does not invert magma.
        Z = np.abs(
            np.nan_to_num(np.asarray(Im, dtype=float), nan=0.0, posinf=0.0, neginf=0.0)
        )
        vmax = float(np.percentile(Z, 99.5)) if Z.size else 1.0
        if not (vmax > 0.0):
            vmax = 1.0e-12
        norm = Normalize(vmin=0.0, vmax=vmax)
        cmap = cmap_im
        fill_levels = np.linspace(0.0, vmax, 150)
        line_levels = np.linspace(0.0, vmax, 60)[1:-1]

    _configure_text()
    fig, ax = plt.subplots(figsize=(6.4, 4.7))
    cf = ax.contourf(
        Q,
        W,
        Z,
        levels=fill_levels,
        cmap=cmap,
        norm=norm,
        extend="both" if component == "re" else "max",
    )
    ax.contour(
        Q,
        W,
        Z,
        levels=line_levels,
        colors="white" if component == "im" else "0.25",
        linewidths=0.32,
        alpha=0.50 if component == "im" else 0.35,
        zorder=2,
    )
    cbar = fig.colorbar(cf, ax=ax, pad=0.02, fraction=0.046)
    cbar.set_label(cbar_label)
    cbar.ax.yaxis.set_major_locator(MaxNLocator(nbins=6))

    _overlay_scr_window(ax, Q, W, M, q_c, omega_c)

    ax.set_xlabel(r"$q$")
    ax.set_ylabel(r"$\omega$ (Hartree)")
    ax.set_title(title)
    ax.xaxis.set_major_locator(MaxNLocator(nbins=7))
    ax.yaxis.set_major_locator(MaxNLocator(nbins=7))
    ax.legend(frameon=False, fontsize=7.5, loc="upper right")
    n_q, n_w = Q.shape
    _annotate_footer(
        ax,
        _footer_plain(path)
        + f"  |  grey wash = outside SCR control  |  grid {n_q - 1}x{n_w - 1}",
    )
    fig.tight_layout()
    return _save(fig, stem)


def plot_im_chi_perp(path: Path) -> Path:
    table = np.loadtxt(path, comments="#")
    omega = table[:, 0]
    im0 = table[:, 1]
    im4 = table[:, 2]
    im_l0 = table[:, 3]
    im_l = table[:, 4]
    in_win = table[:, 5].astype(bool)
    kv = _header_kv(path)
    omega_c = kv.get("omega-c", float("nan"))

    _configure_text()
    fig, ax = plt.subplots(figsize=(6.0, 4.0))
    if in_win.any():
        ax.axvspan(
            float(omega[in_win].min()),
            float(omega[in_win].max()),
            color="#d0ebff",
            alpha=0.35,
            zorder=0,
            label="SCR control",
        )
    if np.isfinite(omega_c):
        ax.axvline(omega_c, color=COLOR_OMEGA_C_1D, lw=1.25, ls=":", label=r"$\omega_c$")

    ax.plot(omega, im0, color=COLOR_CHI0, lw=2.0, label=r"Im $\chi_\perp^{0}$")
    ax.plot(omega, im4, color=COLOR_STONER, lw=1.5, ls="--", label="Stoner")
    ax.plot(omega, im_l0, color=COLOR_LAM0, lw=1.7, label=r"SCR $\lambda=0$")
    ax.plot(omega, im_l, color=COLOR_LAM, lw=2.0, label=r"SCR $\lambda>0$")

    ax.set_xlabel(r"$\omega$ (Hartree)")
    ax.set_ylabel(r"Im $\chi_\perp$")
    ax.set_title(r"Transverse dynamical Im at fixed small $q$")
    ax.xaxis.set_major_locator(MaxNLocator(nbins=6))
    ax.yaxis.set_major_locator(MaxNLocator(nbins=6))
    ax.legend(frameon=False, fontsize=7.5, loc="best")
    ax.grid(True, alpha=0.25)
    _annotate_footer(ax, _footer_plain(path))
    fig.tight_layout()
    return _save(fig, "spin_polarization_im_chi_perp")


def plot_m2_vs_lambda(path: Path) -> Path:
    table = np.loadtxt(path, comments="#")
    lam = table[:, 0]
    m2_l = table[:, 1]
    m2_t = table[:, 2]

    _configure_text()
    fig, ax = plt.subplots(figsize=(6.0, 4.0))
    ax.plot(
        lam,
        m2_l / m2_l[0],
        color=COLOR_M2_L,
        lw=2.2,
        label=r"$\langle m^{2}\rangle_{\parallel}$ (L, 1st)",
    )
    ax.plot(
        lam,
        m2_t / m2_t[0],
        color=COLOR_M2_T,
        lw=2.2,
        ls="--",
        label=r"$\langle m^{2}\rangle_{\perp}$ (T, 2nd)",
    )
    ax.axhline(1.0, color="#adb5bd", lw=0.9, ls=":")
    ax.axvline(0.0, color="#adb5bd", lw=0.9, ls=":", label=r"$\lambda=0$ (off)")
    ax.set_xlabel(r"$\lambda$")
    ax.set_ylabel(r"$\langle m^{2}\rangle(\lambda)/\langle m^{2}\rangle(0)$")
    ax.set_title(r"SCR mode coupling: larger $\lambda$ suppresses $\langle m^{2}\rangle$")
    ax.xaxis.set_major_locator(MaxNLocator(nbins=6))
    ax.yaxis.set_major_locator(MaxNLocator(nbins=6))
    ymin = float(min((m2_l / m2_l[0]).min(), (m2_t / m2_t[0]).min()))
    ax.set_ylim(min(0.80, ymin - 0.02), 1.02)
    ax.legend(frameon=False, fontsize=7.5, loc="upper right")
    ax.grid(True, alpha=0.25)
    _annotate_footer(ax, _footer_plain(path) + "  |  lambda default remains off")
    fig.tight_layout()
    return _save(fig, "spin_polarization_m2_vs_lambda")


def plot_scr_window_compat(path: Path) -> Path:
    """Legacy stem: Im χ_⊥⁰ map (same overlay language as the four-panel set)."""
    return plot_susceptibility_map(
        path,
        component="im",
        stem="spin_polarization_scr_window",
        title=r"Im $\chi_\perp^{0}$ with SCR control window",
        cbar_label=r"$|\mathrm{Im}\,\chi_\perp^{0}(q,\omega)|$",
    )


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
    perp_path = args.dat_dir / PERP_MAP_DAT.name
    para_path = args.dat_dir / PARA_MAP_DAT.name
    win_path = args.dat_dir / WIN_DAT.name

    required = (im_path, m2_path, perp_path, para_path)
    for p in required:
        if not p.is_file():
            raise SystemExit(
                f"Missing {p}. Run: simulator/build/tests/export_spin_polarization "
                f"from the repo root (writes output/spin-polarization/ by default)."
            )

    outs = [
        plot_im_chi_perp(im_path),
        plot_m2_vs_lambda(m2_path),
        plot_susceptibility_map(
            perp_path,
            component="re",
            stem="spin_polarization_chi_perp_re",
            title=r"Re $\chi_\perp^{0}(q,\omega)$ (finite-$T$ spin-polarized)",
            cbar_label=r"Re $\chi_\perp^{0}$",
        ),
        plot_susceptibility_map(
            perp_path,
            component="im",
            stem="spin_polarization_chi_perp_im",
            title=r"Im $\chi_\perp^{0}(q,\omega)$ (finite-$T$ spin-polarized)",
            cbar_label=r"$|\mathrm{Im}\,\chi_\perp^{0}|$",
        ),
        plot_susceptibility_map(
            para_path,
            component="re",
            stem="spin_polarization_chi_parallel_re",
            title=r"Re $\chi_\parallel^{0}(q,\omega)$ (finite-$T$ spin-polarized)",
            cbar_label=r"Re $\chi_\parallel^{0}$",
        ),
        plot_susceptibility_map(
            para_path,
            component="im",
            stem="spin_polarization_chi_parallel_im",
            title=r"Im $\chi_\parallel^{0}(q,\omega)$ (finite-$T$ spin-polarized)",
            cbar_label=r"$|\mathrm{Im}\,\chi_\parallel^{0}|$",
        ),
    ]
    if win_path.is_file():
        outs.append(plot_scr_window_compat(win_path))

    for o in outs:
        print(f"Wrote {o}")


if __name__ == "__main__":
    main()
