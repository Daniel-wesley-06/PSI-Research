"""
generate_graphs.py
Produces 3 research-paper-quality figures from PSI experiment data.
"""

import matplotlib
matplotlib.use('Agg')
import matplotlib.pyplot as plt
import matplotlib.ticker as ticker
import numpy as np

# ── Data (from data_task4.csv and data_task5.csv) ──────────────────────────
n        = [100,  250,   500,   1000]
n_prime  = [128,  256,   512,   1024]
t_base   = [355.897, 885.986, 1765.288, 3545.877]   # ms
t_pad    = [454.161, 881.665, 1763.759, 3552.557]   # ms
c_base   = [9600,  24000,  48000,  96000]            # B
c_pad    = [12288, 24576, 49152, 98304]              # B

# Task 5 data
n5         = [100, 250, 500, 1000, 2000, 3000]
n_prime5   = [128, 256, 512, 1024, 2048, 4096]
entropy    = [6.0, 7.0, 8.0, 9.0, 10.0, 11.0]       # bits
overhead5  = [1.28, 1.024, 1.024, 1.024, 1.024, 1.3653]

# ── Style ──────────────────────────────────────────────────────────────────
STYLE = {
    'font.family': 'DejaVu Sans',
    'axes.spines.top': False,
    'axes.spines.right': False,
    'axes.grid': True,
    'grid.linestyle': '--',
    'grid.alpha': 0.45,
    'axes.labelsize': 13,
    'axes.titlesize': 14,
    'xtick.labelsize': 11,
    'ytick.labelsize': 11,
    'legend.fontsize': 11,
    'figure.dpi': 300,
}
plt.rcParams.update(STYLE)

COL_BASE = '#2c6fad'     # blue
COL_PAD  = '#d94f3d'     # red
MARKER   = 'o'
MS       = 7

# ── Graph 1: Set Size vs Computation Time ─────────────────────────────────
fig, ax = plt.subplots(figsize=(7, 4.5))
ax.plot(n, t_base, color=COL_BASE, marker=MARKER, markersize=MS,
        linewidth=2, label='Baseline PSI')
ax.plot(n, t_pad,  color=COL_PAD,  marker='s',    markersize=MS,
        linewidth=2, label='Padded PSI (power-of-2)', linestyle='--')

ax.set_xlabel('Original Set Size  n')
ax.set_ylabel('Total Computation Time (ms)')
ax.set_title('Graph 1: Set Size vs Computation Time\n(Baseline vs Padded PSI)')
ax.legend(framealpha=0.9)
ax.xaxis.set_major_locator(ticker.FixedLocator(n))
ax.set_xticklabels(n)

# Annotate padded sizes
for xi, yi, np_ in zip(n, t_pad, n_prime):
    ax.annotate(f"n'={np_}", xy=(xi, yi),
                xytext=(10, -18), textcoords='offset points',
                fontsize=8.5, color=COL_PAD)

fig.tight_layout()
fig.savefig('graph1_computation_time.png', bbox_inches='tight')
plt.close(fig)
print("Saved graph1_computation_time.png")

# ── Graph 2: Set Size vs Communication Cost ───────────────────────────────
c_base_kb = [v / 1024 for v in c_base]
c_pad_kb  = [v / 1024 for v in c_pad]

fig, ax = plt.subplots(figsize=(7, 4.5))
ax.plot(n, c_base_kb, color=COL_BASE, marker=MARKER, markersize=MS,
        linewidth=2, label='Baseline PSI')
ax.plot(n, c_pad_kb,  color=COL_PAD,  marker='s',    markersize=MS,
        linewidth=2, label='Padded PSI (power-of-2)', linestyle='--')

ax.set_xlabel('Original Set Size  n')
ax.set_ylabel('Total Communication (KB)')
ax.set_title('Graph 2: Set Size vs Communication Cost\n(Baseline vs Padded PSI)')
ax.legend(framealpha=0.9)
ax.xaxis.set_major_locator(ticker.FixedLocator(n))
ax.set_xticklabels(n)

for xi, yi, np_ in zip(n, c_pad_kb, n_prime):
    ax.annotate(f"n'={np_}", xy=(xi, yi),
                xytext=(10, -18), textcoords='offset points',
                fontsize=8.5, color=COL_PAD)

fig.tight_layout()
fig.savefig('graph2_communication_cost.png', bbox_inches='tight')
plt.close(fig)
print("Saved graph2_communication_cost.png")

# ── Graph 3: Overhead Ratio vs Entropy (Privacy-Efficiency Tradeoff) ──────
fig, ax = plt.subplots(figsize=(7, 4.5))

# Scatter: each point = one dataset size
sc = ax.scatter(overhead5, entropy, c=n5, cmap='plasma',
                s=110, zorder=5, edgecolors='k', linewidths=0.5)

# Connect points with a line to show the curve
order = np.argsort(overhead5)
ax.plot([overhead5[i] for i in order],
        [entropy[i]   for i in order],
        color='grey', linewidth=1.2, linestyle='-', zorder=4)

# Label each point with original n
for xi, yi, ni in zip(overhead5, entropy, n5):
    ax.annotate(f'n={ni}', xy=(xi, yi),
                xytext=(8, 4), textcoords='offset points',
                fontsize=8.5)

cbar = fig.colorbar(sc, ax=ax, pad=0.02)
cbar.set_label('Original set size  n', fontsize=10)

ax.set_xlabel(r'Padding Overhead Ratio  ($n\prime / n$)')
ax.set_ylabel(r'Entropy  $H(n \mid n\prime)$  (bits)')
ax.set_title('Graph 3: Overhead vs Entropy — Privacy/Efficiency Tradeoff\n(Main Result)')

# Highlight two regions
ax.axvspan(1.0, 1.05, alpha=0.08, color='green',  label='Low overhead zone')
ax.axvspan(1.25, 1.40, alpha=0.08, color='orange', label='High overhead / high privacy zone')
ax.legend(framealpha=0.9)

fig.tight_layout()
fig.savefig('graph3_tradeoff_curve.png', bbox_inches='tight')
plt.close(fig)
print("Saved graph3_tradeoff_curve.png")
