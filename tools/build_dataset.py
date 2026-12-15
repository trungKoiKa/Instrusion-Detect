"""Gộp ảnh (data/raw) và nhãn CVAT (data/labels_cvat/*.zip) thành dataset cho YOLO.

Kết quả:
    data/dataset/images/{train,val,test}/*.jpg
    data/dataset/labels/{train,val,test}/*.txt
    data/dataset/data.yaml
    data/dataset.zip            (tải file này lên Google Drive)

Chia theo phiên, không chia theo ảnh. Vòng 6 (14/12): train bỏ các phiên một người to
mà mô hình gốc đã nhận gần đủ (s02, s05), người cởi trần (s03, s04), thiếu sáng (s06);
val s09, s10, s16; test s17, s20 (chụp sau khi train xong; s18, s19 bỏ theo kết quả soát 14/12; chưa có thì bỏ qua).
--coco <zip>: chép thêm ảnh coco_* của tập train trong zip đó (bộ 3.000 ảnh COCO dùng
từ vòng 4) vào train; --coco-n chọn ngẫu nhiên bao nhiêu ảnh (mặc định 2.000, seed 0):
train tự chụp còn 1.757 ảnh, 2.000 ảnh COCO giữ tỷ lệ COCO ~53% như vòng 5.
Chạy từ thư mục gốc dự án:
    python tools/build_dataset.py --coco data/dataset_v5_full.zip
"""

import argparse
import random
import shutil
import sys
import zipfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]      # thư mục gốc dự án
RAW = ROOT / "data" / "raw"
LABELS = ROOT / "data" / "labels_cvat"
OUT = ROOT / "data" / "dataset"

# Chia tập theo phiên, khớp bảng trong ml/README.md
SPLITS = {
    "train": ["s01", "s07", "s08", "s11", "s12", "s13", "s14", "s15"],
    "val": ["s09", "s10", "s16"],
    "test": ["s17", "s20"],
}


def add_coco(zip_path, limit=None, seed=0):
    """Chép ảnh và nhãn coco_* của tập train trong zip vào data/dataset/.../train.
    limit: chỉ lấy ngẫu nhiên chừng này ảnh (seed cố định để build lại ra đúng bộ cũ)."""
    with zipfile.ZipFile(zip_path) as z:
        files = {}      # tên ảnh (không đuôi) -> {"images": tên trong zip, "labels": ...}
        for name in z.namelist():
            parts = name.split("/")     # dataset_v5/images/train/coco_xxx.jpg
            if len(parts) == 4 and parts[2] == "train" and parts[3].startswith("coco"):
                files.setdefault(Path(parts[3]).stem, {})[parts[1]] = name
        stems = sorted(files)
        if limit is not None and limit < len(stems):
            stems = sorted(random.Random(seed).sample(stems, limit))
        for stem in stems:
            for kind, name in files[stem].items():
                (OUT / kind / "train" / Path(name).name).write_bytes(z.read(name))
    print(f"   [train] them {len(stems)} anh COCO tu {zip_path}")


def read_cvat_labels():
    """Đọc mọi file zip CVAT, trả về dict: tên ảnh (không đuôi) -> nội dung nhãn."""
    labels = {}
    for zp in sorted(LABELS.glob("*.zip")):
        with zipfile.ZipFile(zp) as z:
            for name in z.namelist():
                if name.startswith("obj_train_data/") and name.endswith(".txt"):
                    stem = Path(name).stem      # "obj_train_data/s01_0023.txt" -> "s01_0023"
                    labels[stem] = z.read(name).decode()
    return labels


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--coco", help="zip chứa ảnh coco_* trong images/train và labels/train")
    ap.add_argument("--coco-n", type=int, default=2000,
                    help="số ảnh COCO lấy ngẫu nhiên (seed 0); vòng 6: 2.000 để COCO ~53%% train như vòng 5")
    args = ap.parse_args()
    labels = read_cvat_labels()
    print(f"Đọc được {len(labels)} file nhãn từ {LABELS}")

    # Xóa dataset cũ để không sót ảnh đã bỏ từ lần chạy trước
    if OUT.exists():
        shutil.rmtree(OUT)

    for split, sessions in SPLITS.items():
        img_dir = OUT / "images" / split
        lbl_dir = OUT / "labels" / split
        img_dir.mkdir(parents=True)
        lbl_dir.mkdir(parents=True)
        n_img = n_box = n_bg = 0

        for s in sessions:
            if not (RAW / s).exists():
                print(f" [{split}] bo qua {s}: chua co anh trong {RAW / s}")
                continue
            # Lấy ảnh làm chuẩn: nhãn của ảnh đã xóa khỏi data/raw tự bị bỏ qua
            for img in sorted((RAW / s).glob("*.jpg")):
                # Ảnh chưa gán nhãn thì dừng, không ghi nhãn rỗng (YOLO sẽ hiểu là không có người)
                if img.stem not in labels:
                    sys.exit(f"{img.name} chua co nhan. Gan nhan va xuat lai zip truoc khi chay.")
                text = labels[img.stem]
                shutil.copy2(img, img_dir / img.name)
                (lbl_dir / f"{img.stem}.txt").write_text(text)
                boxes = len([line for line in text.splitlines() if line.strip()])
                n_img += 1
                n_box += boxes
                n_bg += boxes == 0      # ảnh nền: không có người

        print(f"   [{split}] {n_img} anh, {n_box} khung, {n_bg} background")

    if args.coco:
        add_coco(args.coco, args.coco_n)

    # Không ghi "path": Ultralytics lấy thư mục chứa data.yaml làm gốc,
    # nên giải nén ở đâu (laptop hay Colab) cũng chạy được
    (OUT / "data.yaml").write_text(
        "train: images/train\n"
        "val: images/val\n"
        "test: images/test\n"
        "names:\n"
        "  0: person\n"
    )

    zip_path = shutil.make_archive(str(OUT), "zip", root_dir=OUT)
    print(f"Xong: {OUT} va {zip_path}")


if __name__ == "__main__":
    main()