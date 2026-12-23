#!/usr/bin/env python3

# ==========================================================================
# MOSAIQ-LINDHARD ENGINE
# Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
# * This software is licensed under the MosaiQ-Lindhard Source Code License Agreement.
# Free for non-commercial personal and academic research use only.
# Commercial, governmental, and public institutional use requires a
# separate paid license. See LICENSE file for details.
# * Contact: kim.ingee@bonasapiens.com
# ==========================================================================

"""Scalar plasmon dispersion: Standard RPA vs Pathway B (Zeta-RPA).

Reads ``output/output_zeta_rpa_dispersion.dat`` from:

    ./simulator/build/mosaiq_simulator --scalar-diagnostic --gamma GAMMA r_s T_kelvin

Columns:
  q  omega_RPA  omega_Zeta  ImEps_RPA  ImEps_Zeta  BohmGross
  (older 8-column tables also hold PolyLog columns, which are ignored)

Pathway A (PolyLog-RPA) zeros are not plasmons and are not drawn by default. With
``--polylog-dat output/output_polylog_rpa_roots.dat`` they are added as unconnected markers,
labelled as zeros. That needs ``--out``, so they cannot reach the tracked figure.

Two-panel layout:
  (a) Dispersion ω̄_p(q̄): Bohm–Gross, RPA, Zeta-RPA
  (b) |Im ε| at each pathway pole (log scale)
"""

from __future__ import annotations

import argparse
import re
import sys
from pathlib import Path
from typing import Any, cast

sys.path.insert(0, str(Path(__file__).resolve().parent))

import matplotlib.pyplot as plt
from matplotlib.axes import Axes
from matplotlib.figure import Figure
from matplotlib.lines import Line2D
import numpy as np

from plot_common import OUTPUT_DIR, PROJECT_ROOT, apply_pdf_rcparams, format_temperature_k

DEFAULT_DAT = OUTPUT_DIR / "output_zeta_rpa_dispersion.dat"
DEFAULT_FIG_STEM = "pathway_ab_comparison"

RS_HEADER = re.compile(r"r_s\s*=\s*([^\s]+)")
T_HEADER = re.compile(r"T_K\s*=\s*([^\s]+)")
GAMMA_HEADER = re.compile(r"Gamma_plasma\s*=\s*([^\s]+)")

COLOR_BOHM_GROSS = "#555555"
COLOR_RPA = "#8b1e1e"       # crimson
COLOR_POLYLOG = "#0d9488"   # teal
COLOR_ZETA = "#0b5ea8"      # blue
COLOR_RPA_GAP = "#c47a7a"

PANEL_Q_SNAP = 0.5
PANEL_OMEGA_SNAP = 0.5
PANEL_Q_MAX_CAP = 4.0


def configure_matplotlib() -> None:
    apply_pdf_rcparams(
        {
            "font.family": "serif",
            "font.size": 11,
            "axes.labelsize": 12,
            "axes.titlesize": 12,
            "legend.fontsize": 8.5,
            "xtick.labelsize": 10,
            "ytick.labelsize": 10,
            "axes.linewidth": 0.8,
            "grid.alpha": 0.30,
            "grid.linewidth": 0.5,
        }
    )


def finite_segments(q: np.ndarray, y: np.ndarray) -> list[tuple[np.ndarray, np.ndarray]]:
    mask = np.isfinite(y)
    segments: list[tuple[np.ndarray, np.ndarray]] = []
    start: int | None = None
    for index, is_finite in enumerate(mask):
        if is_finite and start is None:
            start = index
        elif not is_finite and start is not None:
            segments.append((q[start:index], y[start:index]))
            start = None
    if start is not None:
        segments.append((q[start:], y[start:]))
    return segments


def snap_ceiling(value: float, step: float) -> float:
    return float(np.ceil(value / step) * step)


def parse_run_metadata(path: Path) -> tuple[float | None, float | None, float | None]:
    rs_value: float | None = None
    t_value: float | None = None
    gamma_value: float | None = None
    with path.open(encoding="utf-8") as handle:
        for line in handle:
            if not line.startswith("#"):
                break
            rs_match = RS_HEADER.search(line)
            if rs_match:
                rs_value = float(rs_match.group(1))
            t_match = T_HEADER.search(line)
            if t_match:
                t_value = float(t_match.group(1))
            gamma_match = GAMMA_HEADER.search(line)
            if gamma_match:
                gamma_value = float(gamma_match.group(1))
    return rs_value, t_value, gamma_value


def load_dispersion(
    path: Path,
) -> tuple[
    np.ndarray,
    np.ndarray,
    np.ndarray,
    np.ndarray,
    np.ndarray,
    np.ndarray,
]:
    if not path.is_file():
        raise SystemExit(
            f"Error: data file not found: {path}\n"
            "  Regenerate with:\n"
            "    ./simulator/build/mosaiq_simulator "
            "--scalar-diagnostic --gamma 100 2.0 10000"
        )

    table = np.loadtxt(path, comments="#")
    if table.ndim != 2 or table.shape[1] not in (6, 8):
        raise SystemExit(f"Error: expected 6 columns in {path}, got shape {table.shape}")

    # Older tables: q w_RPA w_PolyLog w_Zeta Im_RPA Im_PolyLog Im_Zeta BohmGross.
    columns = range(6) if table.shape[1] == 6 else (0, 1, 3, 4, 6, 7)
    q, omega_rpa, omega_zeta, im_rpa, im_zeta, bohm_gross = (table[:, c] for c in columns)
    return q, omega_rpa, omega_zeta, im_rpa, im_zeta, bohm_gross


def load_polylog_zeros(path: Path) -> tuple[np.ndarray, np.ndarray, np.ndarray]:
    """q, omega and |Im eps| of each PolyLog zero. The last column is a text status."""
    if not path.is_file():
        raise SystemExit(f"Error: data file not found: {path}")
    table = np.loadtxt(path, comments="#", usecols=(0, 1, 2), ndmin=2)
    return table[:, 0], table[:, 1], np.abs(table[:, 2])


def compute_display_bounds(
    q: np.ndarray,
    omega_rpa: np.ndarray,
    omega_zeta: np.ndarray,
    bohm_gross: np.ndarray,
    q_max_cap: float = PANEL_Q_MAX_CAP,
) -> tuple[float, float, float, float]:
    active = (
        (q > 0.0)
        & (q <= q_max_cap)
        & (
            np.isfinite(omega_rpa)
            | np.isfinite(omega_zeta)
            | np.isfinite(bohm_gross)
        )
    )
    if not np.any(active):
        return 0.0, min(2.0, q_max_cap), 0.0, 4.0

    q_hi = min(q_max_cap, snap_ceiling(float(np.max(q[active])), PANEL_Q_SNAP))
    stacks = []
    for series in (omega_rpa, omega_zeta, bohm_gross):
        vals = series[active]
        stacks.append(vals[np.isfinite(vals)])
    omega_stack = np.concatenate(stacks) if any(s.size for s in stacks) else np.array([])
    if omega_stack.size == 0:
        return 0.0, q_hi, 0.0, 4.0

    w_hi = max(2.0, snap_ceiling(float(np.max(omega_stack)) * 1.08, PANEL_OMEGA_SNAP))
    return 0.0, q_hi, 0.0, w_hi


def plot_series(
    ax: Axes,
    q: np.ndarray,
    y: np.ndarray,
    *,
    color: str,
    linewidth: float,
    linestyle: str = "-",
    zorder: int = 4,
) -> None:
    for q_seg, y_seg in finite_segments(q, y):
        ax.plot(
            q_seg,
            y_seg,
            color=color,
            linewidth=linewidth,
            linestyle=linestyle,
            solid_capstyle="round" if linestyle == "-" else "butt",
            dash_capstyle="butt",
            zorder=zorder,
        )


def plot_comparison(
    q: np.ndarray,
    omega_rpa: np.ndarray,
    omega_zeta: np.ndarray,
    im_rpa: np.ndarray,
    im_zeta: np.ndarray,
    bohm_gross: np.ndarray,
    display_bounds: tuple[float, float, float, float],
    *,
    rs: float | None,
    t_kelvin: float | None,
    gamma: float | None,
    polylog_zeros: tuple[np.ndarray, np.ndarray, np.ndarray] | None = None,
) -> Figure:
    configure_matplotlib()

    fig, (ax_top, ax_bottom) = plt.subplots(
        2,
        1,
        sharex=True,
        figsize=(7.2, 6.0),
        gridspec_kw={"height_ratios": [1.45, 1.0], "hspace": 0.08},
    )

    q_lo, q_hi, w_lo, w_hi = display_bounds
    q_mask = (q >= q_lo) & (q <= q_hi)
    q_view = q[q_mask]

    plot_series(
        ax_top,
        q_view,
        bohm_gross[q_mask],
        color=COLOR_BOHM_GROSS,
        linewidth=1.8,
        linestyle="--",
        zorder=3,
    )
    plot_series(ax_top, q_view, omega_rpa[q_mask], color=COLOR_RPA, linewidth=2.0, zorder=4)
    plot_series(ax_top, q_view, omega_zeta[q_mask], color=COLOR_ZETA, linewidth=2.2, zorder=6)

    # Soft band where RPA roots vanish while Zeta-RPA persists.
    rpa_ok = np.isfinite(omega_rpa[q_mask])
    dressed_ok = np.isfinite(omega_zeta[q_mask])
    if np.any(rpa_ok) and np.any(dressed_ok & ~rpa_ok):
        q_last_rpa = float(np.max(q_view[rpa_ok]))
        ax_top.axvspan(
            q_last_rpa,
            q_hi,
            color=COLOR_RPA_GAP,
            alpha=0.12,
            zorder=1,
            linewidth=0,
        )
        ax_top.axvline(
            q_last_rpa,
            color=COLOR_RPA,
            linestyle=":",
            linewidth=1.2,
            alpha=0.85,
            zorder=2,
        )

    ax_top.set_ylabel(r"$\bar{\omega}_p = \hbar\omega_p/\epsilon_\mathrm{F}$")
    ax_top.set_xlim(q_lo, q_hi)
    ax_top.set_ylim(w_lo, w_hi)
    ax_top.margins(x=0, y=0)
    ax_top.grid(True, which="major", linestyle=":", linewidth=0.5, alpha=0.35)

    legend_handles = [
        Line2D([0], [0], color=COLOR_BOHM_GROSS, linewidth=1.8, linestyle="--"),
        Line2D([0], [0], color=COLOR_RPA, linewidth=2.0),
        Line2D([0], [0], color=COLOR_ZETA, linewidth=2.2),
    ]
    legend_labels = [
        "Bohm--Gross",
        r"Standard RPA $\mathrm{Re}\,\varepsilon=0$",
        r"Pathway B (Zeta) $\mathrm{Re}\,\varepsilon^\zeta=0$",
    ]
    if polylog_zeros is not None:
        marker = {"color": COLOR_POLYLOG, "linestyle": "none", "marker": "x", "markersize": 4}
        zero_q, zero_omega, zero_im = polylog_zeros
        ax_top.plot(zero_q, zero_omega, zorder=5, **marker)
        ax_bottom.plot(zero_q, np.where(zero_im > 0.0, zero_im, np.nan), zorder=4, **marker)
        legend_handles.append(Line2D([0], [0], **marker))
        legend_labels.append(r"PolyLog $\mathrm{Re}\,\varepsilon^{(s)}=0$, not a plasmon")

    legend = ax_top.legend(
        legend_handles,
        legend_labels,
        loc="upper left",
        frameon=True,
        framealpha=0.94,
        edgecolor="0.75",
        facecolor="white",
    )

    meta_bits: list[str] = []
    if rs is not None:
        meta_bits.append(rf"$r_s = {rs:g}$")
    if gamma is not None:
        meta_bits.append(rf"$\Gamma = {gamma:g}$")
    if t_kelvin is not None:
        meta_bits.append(format_temperature_k(t_kelvin))

    fig.canvas.draw()
    canvas = cast(Any, fig.canvas)
    legend_bbox = legend.get_window_extent(canvas.get_renderer()).transformed(
        ax_top.transAxes.inverted()
    )
    if meta_bits:
        ax_top.text(
            legend_bbox.x0,
            legend_bbox.y0 - 0.014,
            r"$\;|\;$".join(meta_bits),
            transform=ax_top.transAxes,
            fontsize=9,
            va="top",
            ha="left",
            zorder=10,
            color="0.15",
        )

    def abs_im(series: np.ndarray) -> np.ndarray:
        return np.where(np.isfinite(series) & (np.abs(series) > 0.0), np.abs(series), np.nan)

    plot_series(
        ax_bottom, q_view, abs_im(im_rpa)[q_mask], color=COLOR_RPA, linewidth=2.0, zorder=3
    )
    plot_series(
        ax_bottom, q_view, abs_im(im_zeta)[q_mask], color=COLOR_ZETA, linewidth=2.2, zorder=5
    )

    ax_bottom.set_yscale("log")
    ax_bottom.set_ylabel(r"$|\Im\varepsilon(\bar{q}, \bar{\omega}_p)|$")
    ax_bottom.set_xlabel(r"Reduced wavevector $\bar{q} = q/k_\mathrm{F}$")
    ax_bottom.set_xlim(q_lo, q_hi)
    ax_bottom.margins(x=0)
    ax_bottom.grid(True, which="both", linestyle=":", linewidth=0.5, alpha=0.35)

    ax_bottom.legend(
        [
            Line2D([0], [0], color=COLOR_RPA, linewidth=2.0),
            Line2D([0], [0], color=COLOR_ZETA, linewidth=2.2),
        ],
        [
            r"$|\Im\varepsilon^{\mathrm{RPA}}|$",
            r"$|\Im\varepsilon^\zeta|$ (Zeta)",
        ],
        loc="upper right",
        frameon=True,
        framealpha=0.94,
        edgecolor="0.75",
        facecolor="white",
        fontsize=8.5,
    )

    ax_top.text(
        0.98,
        0.98,
        "(a)",
        transform=ax_top.transAxes,
        fontsize=12,
        fontweight="bold",
        va="top",
        ha="right",
        zorder=10,
    )
    ax_bottom.text(
        0.98,
        0.08,
        "(b)",
        transform=ax_bottom.transAxes,
        fontsize=12,
        fontweight="bold",
        va="bottom",
        ha="right",
        zorder=10,
    )

    fig.align_ylabels([ax_top, ax_bottom])
    fig.subplots_adjust(hspace=0.08)
    return fig


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(
        description="Plot the scalar plasmon dispersion (RPA / Zeta)."
    )
    parser.add_argument(
        "--dat",
        type=Path,
        default=DEFAULT_DAT,
        help=f"dispersion comparison table (default: {DEFAULT_DAT})",
    )
    parser.add_argument(
        "--out",
        type=Path,
        default=None,
        help="optional output PDF path (default: output/pathway_ab_comparison.pdf)",
    )
    parser.add_argument(
        "--polylog-dat",
        type=Path,
        default=None,
        help="also mark PolyLog zeros of Re eps from this file (not plasmons; needs --out)",
    )
    parser.add_argument(
        "--q-max",
        type=float,
        default=PANEL_Q_MAX_CAP,
        help=f"display q ceiling (default: {PANEL_Q_MAX_CAP})",
    )
    args = parser.parse_args(argv)
    if args.polylog_dat is not None and args.out is None:
        parser.error("--polylog-dat needs --out, so PolyLog stays out of the tracked figure")

    (
        q,
        omega_rpa,
        omega_zeta,
        im_rpa,
        im_zeta,
        bohm_gross,
    ) = load_dispersion(args.dat)
    rs, t_kelvin, gamma = parse_run_metadata(args.dat)
    bounds = compute_display_bounds(
        q, omega_rpa, omega_zeta, bohm_gross, args.q_max
    )

    fig = plot_comparison(
        q,
        omega_rpa,
        omega_zeta,
        im_rpa,
        im_zeta,
        bohm_gross,
        bounds,
        rs=rs,
        t_kelvin=t_kelvin,
        gamma=gamma,
        polylog_zeros=load_polylog_zeros(args.polylog_dat) if args.polylog_dat else None,
    )

    if args.out is not None:
        args.out.parent.mkdir(parents=True, exist_ok=True)
        fig.savefig(args.out, format="pdf", dpi=300, bbox_inches="tight")
        saved_path = args.out
        plt.close(fig)
    else:
        # Also refresh the manuscript FIG. 2 asset under the established filename.
        out_path = OUTPUT_DIR / f"{DEFAULT_FIG_STEM}.pdf"
        out_path.parent.mkdir(parents=True, exist_ok=True)
        fig.savefig(out_path, format="pdf", dpi=300, bbox_inches="tight")
        ms_path = PROJECT_ROOT / "manuscript" / "figures" / "zeta_rpa_dispersion.pdf"
        ms_path.parent.mkdir(parents=True, exist_ok=True)
        fig.savefig(ms_path, format="pdf", dpi=300, bbox_inches="tight")
        # Keep output/zeta_rpa_dispersion.pdf in sync for the manuscript figure set.
        legacy_out = OUTPUT_DIR / "zeta_rpa_dispersion.pdf"
        fig.savefig(legacy_out, format="pdf", dpi=300, bbox_inches="tight")
        saved_path = out_path
        plt.close(fig)
        print(f"Also wrote {ms_path}")
        print(f"Also wrote {legacy_out}")

    n_rpa = int(np.sum(np.isfinite(omega_rpa)))
    n_zeta = int(np.sum(np.isfinite(omega_zeta)))
    print(f"Loaded {q.size} q points from {args.dat}")
    print(f"  r_s={rs}  T={t_kelvin} K  Gamma={gamma}")
    print(f"  roots: RPA={n_rpa}  Zeta={n_zeta}")
    print(f"Saved {saved_path}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
