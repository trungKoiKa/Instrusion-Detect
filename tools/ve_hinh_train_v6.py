"""Vẽ hai biểu đồ huấn luyện của lần tinh chỉnh cuối (mục 3.3.2 trong quyển) từ results.csv của Ultralytics.

Chạy: python tools/ve_hinh_train_v6.py <thư mục chứa v6_seed0..2> docs/bao_cao/hinh
"""
import sys
from pathlib import Path

import matplotlib

matplotlib.use("Agg")
import matplotlib.pyplot as plt
import pandas as pd
from matplotlib.ticker import FuncFormatter, MultipleLocator

COLORS = ["#2a78d6", "#eb6834", "#1baf7a"]
# Mô hình gốc trên cùng tập val (Bảng 3.6)
BASE_RECALL, BASE_MAP = 0.768, 0.613
MAP = "metrics/mAP50-95(B)"

plt.rcParams.update({
    "font.family": "DejaVu Sans", "font.size": 12,
    "axes.spines.top": False, "axes.spines.right": False,
    "axes.grid": True, "grid.color": "#e4e4e1", "grid.linewidth": 0.8,
    "axes.edgecolor": "#8a8a86", "axes.axisbelow": True,
})


def draw(runs, panels, out, step, base=None, same_y=False):
    """Mỗi ô một chỉ số, ba đường là ba seed; chấm tròn là epoch có mAP50-95 cao nhất."""
    fig, axes = plt.subplots(1, 2, figsize=(11, 4.6), sharey=same_y)
    for i, (ax, (col, title)) in enumerate(zip(axes, panels)):
        for seed, (df, color) in enumerate(zip(runs, COLORS)):
            ax.plot(df["epoch"], df[col], color=color, lw=1.5, label=f"seed {seed}")
            best = df.loc[df[MAP].idxmax()]
            if col != "train/box_loss":
                ax.plot(best["epoch"], best[col], "o", ms=9, color=color, mec="white", mew=1.8, zorder=5, label="_")
        if base:
            ax.axhline(base[i], color="#3b3b38", lw=1.5, ls="--", label="mô hình gốc")
        ax.set_title(title, fontsize=13)
        ax.set_xlabel("Epoch")
        ax.set_xlim(0, 101)
        ax.tick_params(labelleft=True, length=0)
        ax.yaxis.set_major_locator(MultipleLocator(step[i]))
        ax.yaxis.set_major_formatter(FuncFormatter(lambda v, _: f"{v:.2f}".replace(".", ",")))
    handles, labels = axes[0].get_legend_handles_labels()
    handles.append(plt.Line2D([], [], marker="o", ls="", ms=8, color="#6b6b67"))
    labels.append("epoch có mAP50-95 cao nhất")
    fig.legend(handles, labels, loc="lower center", ncol=len(labels), frameon=False)
    fig.tight_layout(rect=(0, 0.08, 1, 1), w_pad=2.5)
    fig.savefig(out, dpi=200, facecolor="white")
    plt.close(fig)


def main():
    src, out = Path(sys.argv[1]), Path(sys.argv[2])
    runs = []
    for seed in range(3):
        df = pd.read_csv(src / f"v6_seed{seed}" / "results.csv")
        df.columns = df.columns.str.strip()
        runs.append(df)
    draw(runs, [("train/box_loss", "(a) Box loss trên tập train"),
                ("val/box_loss", "(b) Box loss trên tập val")],
         out / "h3_train_loss_v6.png", step=(0.1, 0.1), same_y=True)
    draw(runs, [("metrics/recall(B)", "(a) Recall trên tập val"),
                (MAP, "(b) mAP50-95 trên tập val")],
         out / "h3_train_val_v6.png", step=(0.02, 0.02), base=(BASE_RECALL, BASE_MAP))


if __name__ == "__main__":
    main()
