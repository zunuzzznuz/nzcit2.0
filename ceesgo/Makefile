# Makefile buat NZCIT2.0

CXX = g++
CXXFLAGS = -std=c++11 -O2 -Wall
TARGET = utama
SRC = utama.cpp

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRC)
	@echo "[BUILD] Program utama berhasil dicompile"

.PHONY: clean
clean:
	rm -f $(TARGET)
	@echo "[CLEAN] File binary dihapus"

.PHONY: install
install:
	chmod +x suntik.sh cabut.sh setup.sh
	@echo "[INSTALL] Scripts dibuat executable"
