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
from matplotlib.lines import Line2D
from matplotlib.patches import Patch, Rectangle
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


def _footer_plain(path: Path, *, max_len: int = 140) -> str:
    """ASCII footer only — no _, no $, no mathtext; soft truncate at word/pipe."""
    for line in path.read_text().splitlines():
        if line.startswith("#") and "=" in line and "columns" not in line.lower():
            text = line[1:].strip().replace("_", "-").replace("$", "")
            # Drop verbose channel prefix when present; keep control / thermo keys.
            for prefix in (
                "MosaiQ-Lindhard spin polarization — bare chi-perp^0(q,omega)",
                "MosaiQ-Lindhard spin polarization — bare chi-parallel^0(q,omega)",
                "MosaiQ-Lindhard spin polarization — transverse dynamical Im",
                "MosaiQ-Lindhard spin polarization — SCR m2 vs lambda",
                "MosaiQ-Lindhard spin polarization — Im chi-perp^0(q,omega) + SCR window",
            ):
                if text.startswith(prefix):
                    text = text[len(prefix) :].lstrip(" -—")
                    break
            if len(text) > max_len:
                cut = text[:max_len].rsplit(" ", 1)[0]
                if " | " in cut:
                    cut = cut.rsplit(" | ", 1)[0]
                text = cut + " ..."
            return text
    return path.name.replace("_", "-")


def _teaser_param_line(perp_path: Path, para_path: Path) -> str:
    """Compact figure footer for the 2x2 teaser (ASCII, no underscores)."""
    kv_t = _header_kv(perp_path)
    kv_l = _header_kv(para_path)
    parts = [
        f"rs={kv_t.get('rs', float('nan')):g}",
        f"zeta={kv_t.get('zeta', float('nan')):g}",
        f"kT={kv_t.get('kT', kv_t.get('kt', float('nan'))):g}",
        f"Delta={kv_t.get('Delta', kv_t.get('delta', float('nan'))):g}",
        f"perp q-c={kv_t.get('q-c', float('nan')):.4g} omega-c={kv_t.get('omega-c', float('nan')):.4g}",
        f"para q-c={kv_l.get('q-c', float('nan')):.4g} omega-c={kv_l.get('omega-c', float('nan')):.4g}",
        "grey wash = outside SCR control",
        "grid 400x400",
        "lambda default off",
    ]
    return "  |  ".join(parts)


def _save(fig: mpl.figure.Figure, stem: str, *, fmt: str = "pdf", dpi: int = 300) -> Path:
    out = spin_polarization_output_path(stem, fmt=fmt)
    out.parent.mkdir(parents=True, exist_ok=True)
    fig.savefig(out, format=fmt, dpi=dpi, bbox_inches="tight", pad_inches=0.28)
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


def _field_for_component(
    Re: np.ndarray,
    Im: np.ndarray,
    component: str,
    *,
    cmap_im: str = "magma",
    cmap_re: str = "RdBu_r",
) -> tuple[np.ndarray, Normalize, str, np.ndarray, np.ndarray]:
    """Return Z, norm, cmap, fill_levels, line_levels for Re or |Im| display."""
    if component == "re":
        Z = np.nan_to_num(np.asarray(Re, dtype=float), nan=0.0, posinf=0.0, neginf=0.0)
        finite = Z[np.isfinite(Z)]
        vmax = float(np.percentile(np.abs(finite), 99.0)) if finite.size else 1.0
        if not (vmax > 0.0):
            vmax = 1.0e-12
        norm: Normalize = TwoSlopeNorm(vmin=-vmax, vcenter=0.0, vmax=vmax)
        fill_levels = np.linspace(-vmax, vmax, 151)
        line_levels = np.linspace(-vmax, vmax, 61)[1:-1]
        return Z, norm, cmap_re, fill_levels, line_levels

    Z = np.abs(np.nan_to_num(np.asarray(Im, dtype=float), nan=0.0, posinf=0.0, neginf=0.0))
    vmax = float(np.percentile(Z, 99.5)) if Z.size else 1.0
    if not (vmax > 0.0):
        vmax = 1.0e-12
    norm = Normalize(vmin=0.0, vmax=vmax)
    fill_levels = np.linspace(0.0, vmax, 150)
    line_levels = np.linspace(0.0, vmax, 60)[1:-1]
    return Z, norm, cmap_im, fill_levels, line_levels


def _overlay_scr_window(
    ax: plt.Axes,
    Q: np.ndarray,
    W: np.ndarray,
    M: np.ndarray,
    q_c: float,
    omega_c: float,
    *,
    wash_alpha: float = 0.26,
    with_labels: bool = True,
    line_lw: float = 1.35,
    box_lw: float = 1.8,
) -> None:
    """Grey outside-SCR wash + control rectangle + q_c / ω_c guides.

    Outside wash uses ``contourf`` on the same node grid as the spectrum (not
    ``pcolormesh``), avoiding half-cell overhang at ``q≈0``. Guide lines use a
    dark underlay so they stay readable on bright isolines. Legend labels are
    omitted here — callers that need a legend should use proxy artists (white
    ``q_c`` dashes are invisible on a light legend face).
    """
    del with_labels  # legend proxies are built in `_draw_susceptibility_panel`
    # Same vertex grid as contourf spectrum — no inferred cell edges at q=0.
    wash = np.ma.masked_where(M > 0.5, np.ones_like(M, dtype=float))
    ax.contourf(
        Q,
        W,
        wash,
        levels=[0.0, 1.0],
        colors=("#8a8a8a",),
        alpha=wash_alpha,
        zorder=3,
        antialiased=False,
    )
    if np.isfinite(q_c) and np.isfinite(omega_c):
        ax.add_patch(
            Rectangle(
                (0.0, 0.0),
                q_c,
                omega_c,
                fill=False,
                edgecolor=COLOR_WINDOW,
                linewidth=box_lw,
                zorder=5,
            )
        )
        # Dark backdrop then bright dash — readable on pale isolines.
        ax.axvline(q_c, color="#0d0d0d", lw=line_lw + 2.1, ls="-", alpha=0.70, zorder=5.6)
        ax.axvline(q_c, color=COLOR_QC, lw=line_lw + 0.15, ls="--", zorder=6)
        ax.axhline(omega_c, color="#0d0d0d", lw=line_lw + 2.1, ls="-", alpha=0.70, zorder=5.6)
        ax.axhline(omega_c, color=COLOR_WC, lw=line_lw + 0.15, ls="--", zorder=6)


def _draw_susceptibility_panel(
    ax: plt.Axes,
    path: Path,
    *,
    component: str,
    title: str,
    with_colorbar: bool = True,
    cbar_label: str = "",
    with_legend: bool = True,
    legend_fontsize: float = 7.5,
    title_fontsize: float = 11.0,
    isoline_lw: float = 0.32,
    legend_loc: str = "upper right",
) -> None:
    """Draw one Re/Im map + SCR overlay onto ``ax`` (optional colorbar)."""
    Q, W, M, Re, Im = _load_map(path)
    kv = _header_kv(path)
    q_c = kv.get("q-c", float("nan"))
    omega_c = kv.get("omega-c", float("nan"))
    Z, norm, cmap, fill_levels, line_levels = _field_for_component(Re, Im, component)

    # q=0 uses a tiny evaluation floor in export → sharp first-q column / left strip.
    # For display, replace that column with the first interior q so the axis sits flush.
    if Z.shape[0] > 1 and float(np.min(np.abs(Q[0, :]))) < 1.0e-14:
        Z = Z.copy()
        Z[0, :] = Z[1, :]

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
        linewidths=isoline_lw,
        alpha=0.50 if component == "im" else 0.35,
        zorder=2,
    )
    _overlay_scr_window(
        ax,
        Q,
        W,
        M,
        q_c,
        omega_c,
        with_labels=False,
        line_lw=1.35 if not with_colorbar else 1.45,
        box_lw=1.55 if not with_colorbar else 1.8,
    )
    # Lock axes to node extents so q=0 / ω=0 sit flush (no half-cell overhang).
    ax.set_xlim(float(Q.min()), float(Q.max()))
    ax.set_ylim(float(W.min()), float(W.max()))
    ax.set_xlabel(r"$q$")
    ax.set_ylabel(r"$\omega$ (Hartree)")
    ax.set_title(title, fontsize=title_fontsize, pad=8.0)
    ax.xaxis.set_major_locator(MaxNLocator(nbins=5 if not with_colorbar else 7))
    ax.yaxis.set_major_locator(MaxNLocator(nbins=5 if not with_colorbar else 7))
    if with_legend:
        # Proxies: white q_c dash is invisible on a light legend face.
        handles = [
            Patch(
                facecolor="none",
                edgecolor=COLOR_WINDOW,
                linewidth=1.6,
                label="SCR control window",
            ),
            Line2D([0], [0], color="#2f2f2f", lw=1.35, ls="--", label=r"$q_c$"),
            Line2D([0], [0], color="#c39200", lw=1.35, ls="--", label=r"$\omega_c$"),
        ]
        ax.legend(
            handles=handles,
            frameon=True,
            fancybox=False,
            framealpha=0.82,
            edgecolor="#e0e0e0",
            fontsize=legend_fontsize,
            loc=legend_loc,
            borderpad=0.45,
            handlelength=1.6,
        )
    if with_colorbar:
        cbar = ax.figure.colorbar(cf, ax=ax, pad=0.02, fraction=0.046)
        if cbar_label:
            cbar.set_label(cbar_label)
        cbar.ax.yaxis.set_major_locator(MaxNLocator(nbins=6))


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
) -> Path:
    """One of the four Re/Im × ⊥/∥ susceptibility maps with SCR overlays."""
    _configure_text()
    fig, ax = plt.subplots(figsize=(6.4, 4.7))
    _draw_susceptibility_panel(
        ax,
        path,
        component=component,
        title=title,
        with_colorbar=True,
        cbar_label=cbar_label,
    )
    n_q = len(np.unique(np.round(np.loadtxt(path, comments="#")[:, 0], decimals=12)))
    _annotate_footer(
        ax,
        _footer_plain(path)
        + f"  |  grey wash = outside SCR control  |  grid {n_q - 1}x{n_q - 1}",
    )
    fig.tight_layout()
    return _save(fig, stem)


def plot_susceptibility_teaser_2x2(perp_path: Path, para_path: Path) -> Path:
    """Teaser PNG: 2×2 Re/Im × ⊥/∥ maps with SCR overlays and no colorbars."""
    _configure_text()
    # Extra top margin so panel titles are not clipped under the figure title.
    fig, axes = plt.subplots(
        2,
        2,
        figsize=(10.8, 9.2),
        constrained_layout=False,
    )
    panels = (
        (axes[0, 0], perp_path, "re", r"Re $\chi_\perp^{0}$"),
        (axes[0, 1], perp_path, "im", r"$|\mathrm{Im}\,\chi_\perp^{0}|$"),
        (axes[1, 0], para_path, "re", r"Re $\chi_\parallel^{0}$"),
        (axes[1, 1], para_path, "im", r"$|\mathrm{Im}\,\chi_\parallel^{0}|$"),
    )
    for i, (ax, path, component, title) in enumerate(panels):
        _draw_susceptibility_panel(
            ax,
            path,
            component=component,
            title=title,
            with_colorbar=False,
            with_legend=(i == 0),
            # Keep legend off the q_c guide (left) and SCR window (lower left).
            legend_loc="lower right",
            legend_fontsize=7.0,
            title_fontsize=12.0,
            isoline_lw=0.28,
        )

    fig.suptitle(
        r"Finite-$T$ spin-polarized Lindhard jellium: bare $\chi^{0}$",
        fontsize=14.0,
        y=0.98,
    )
    # Shared legend note for panels without per-axes legend.
    fig.text(
        0.5,
        0.015,
        _teaser_param_line(perp_path, para_path),
        ha="center",
        va="bottom",
        fontsize=7.0,
        color="#555555",
    )
    fig.subplots_adjust(
        left=0.07,
        right=0.985,
        bottom=0.08,
        top=0.90,
        wspace=0.22,
        hspace=0.28,
    )
    return _save(fig, "spin_polarization_chi_teaser_2x2", fmt="png", dpi=220)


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
    parser.add_argument(
        "--teaser-only",
        action="store_true",
        help="write only the 2x2 teaser PNG (no per-panel PDFs)",
    )
    args = parser.parse_args()

    im_path = args.dat_dir / IM_DAT.name
    m2_path = args.dat_dir / M2_DAT.name
    perp_path = args.dat_dir / PERP_MAP_DAT.name
    para_path = args.dat_dir / PARA_MAP_DAT.name
    win_path = args.dat_dir / WIN_DAT.name

    for p in (perp_path, para_path):
        if not p.is_file():
            raise SystemExit(
                f"Missing {p}. Run: simulator/build/tests/export_spin_polarization "
                f"from the repo root (writes output/spin-polarization/ by default)."
            )

    if args.teaser_only:
        out = plot_susceptibility_teaser_2x2(perp_path, para_path)
        print(f"Wrote {out}")
        return

    for p in (im_path, m2_path):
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
        plot_susceptibility_teaser_2x2(perp_path, para_path),
    ]
    if win_path.is_file():
        outs.append(plot_scr_window_compat(win_path))

    for o in outs:
        print(f"Wrote {o}")


if __name__ == "__main__":
    main()
