#!/bin/bash
# Oleh: nzcit2.0

echo "[NZCIT2.0] Mencabut indera keenam..."

GAME_DIR="/home/nuz/.steam/steam/steamapps/common/Counter-Strike Global Offensive/csgo"

if [ ! -d "$GAME_DIR" ]; then
    echo "[ERROR] Folder ceesgo tidak ditemukan: $GAME_DIR"
    exit 1
fi

cd "$GAME_DIR"

if [ ! -f "pak01_008.vpk.backup" ]; then
    echo "[ERROR] Backup original tidak ditemukan!"
    echo "mungkin belum pernah disuntik"
    exit 1
fi

# kembalikan backup original pake cat
cat pak01_008.vpk.backup > pak01_008.vpk

if [ $? -eq 0 ]; then
    echo "[SUKSES] berhasil dicabut!"
    echo "File original telah dikembalikan"
    
    # opsional: hapus file backup
    read -p "Hapus file backup? (y/n): " hapus
    if [ "$hapus" = "y" ]; then
        rm pak01_008.vpk.backup
        echo "[INFO] Backup dihapus"
    fi
else
    echo "[ERROR] Gagal mencabut!"
    exit 1
fi
