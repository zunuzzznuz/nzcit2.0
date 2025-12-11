# nzcit2.0

CXX = g++
CXXFLAGS = -std=c++17 -O2 -Wall
TARGET = utama_tf2
SRC = utama_tf2.cpp

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRC) -lstdc++fs
	@echo "[BUILD] Program nzcit2.0 berhasil dicompile"

.PHONY: clean
clean:
	rm -f $(TARGET)
	@echo "[CLEAN] File dihapus"

