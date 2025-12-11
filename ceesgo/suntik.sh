#!/bin/bash
# nzcit2.0

echo "[NZCIT2.0] Menyuntik..."

GAME_DIR="/home/nuz/.steam/steam/steamapps/common/Counter-Strike Global Offensive/csgo"

if [ ! -d "$GAME_DIR" ]; then
    echo "[ERROR] Folder ceesgo tidak ditemukan: $GAME_DIR"
    exit 1
fi

cd "$GAME_DIR"

if [ ! -f "pak01_008.vpk.nz" ]; then
    echo "[ERROR] File pak01_008.vpk.nz tidak ditemukan!"
    echo "Jalankan ./utama dulu buat generate filenya"
    exit 1
fi

# backup original jika belum ada
if [ ! -f "pak01_008.vpk.backup" ]; then
    cp pak01_008.vpk pak01_008.vpk.backup
    echo "[INFO] Backup original dibuat: pak01_008.vpk.backup"
fi

# suntik file 
cp pak01_008.vpk.nz pak01_008.vpk

if [ $? -eq 0 ]; then
    echo "[SUKSES] Indera keenam siap digunakan!"
else
    echo "[ERROR] Gagal menyuntik!"
    exit 1
fi
