#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>

// nzcit2.0

class pembuka_indera_keenam {
private:
    std::vector<std::string> kunci_rahasia = {
        "rimlightalbedo",
        "phongalbedoboost", 
        "ambientreflectionboost",
        "teammatevar"
    };

    std::string kasih_nol_depan(int angka) {
        if (angka < 10) return "00" + std::to_string(angka);
        if (angka < 100) return "0" + std::to_string(angka);
        return std::to_string(angka);
    }

    bool ini_angka(char c) {
        return (c >= '0' && c <= '9') || c == '.';
    }

    size_t cari_di_buffer(const std::vector<char>& buffer, const std::string& pattern, size_t start) {
        if (pattern.empty() || start >= buffer.size()) return std::string::npos;
        
        for (size_t i = start; i <= buffer.size() - pattern.length(); i++) {
            bool ketemu = true;
            for (size_t j = 0; j < pattern.length(); j++) {
                if (buffer[i + j] != pattern[j]) {
                    ketemu = false;
                    break;
                }
            }
            if (ketemu) return i;
        }
        return std::string::npos;
    }

public:
    bool buka_mata_batin(int nomor_vpk = 8) {
        std::string folder_game = "/home/nuz/.steam/steam/steamapps/common/Counter-Strike Global Offensive/csgo/";
        std::string nama_file = folder_game + "pak01_" + kasih_nol_depan(nomor_vpk) + ".vpk";
        std::string nama_output = folder_game + "pak01_" + kasih_nol_depan(nomor_vpk) + ".vpk.nz";
        
        std::cout << "[proses] baca file: " << nama_file << std::endl;
        
        // baca file vpk asli
        std::ifstream file(nama_file, std::ios::binary);
        if (!file) {
            std::cout << "[error] file vpk gak ketemu: " << nama_file << std::endl;
            std::cout << "[info] pastikan ceesgo udah terinstall di steam" << std::endl;
            return false;
        }
        
        std::vector<char> buffer((std::istreambuf_iterator<char>(file)), 
                                std::istreambuf_iterator<char>());
        file.close();
        
        std::cout << "[info] ukuran file: " << buffer.size() << " bytes" << std::endl;
        
        int total_diganti = 0;
        
        // proses setiap kunci rahasia
        for (const auto& kunci : kunci_rahasia) {
            std::string yang_dicari = kunci + "\" ";
            size_t pos = 0;
            
            while ((pos = cari_di_buffer(buffer, yang_dicari, pos)) != std::string::npos) {
                size_t i = pos + yang_dicari.length();
                
                // lewatin spasi
                while (i < buffer.size() && buffer[i] == ' ') i++;
                
                if (i < buffer.size() && buffer[i] == '"') {
                    i++; // lewati tanda petik buka
                    
                    // cari angka
                    std::string angka_str;
                    int hitungan = 0;
                    
                    while (i < buffer.size() && hitungan < 4) {
                        if (ini_angka(buffer[i])) {
                            angka_str += buffer[i];
                            i++;
                            hitungan++;
                        } else {
                            break;
                        }
                    }
                    
                    // cek apakah beneran angka dan ada petik tutup
                    if (!angka_str.empty() && i < buffer.size() && buffer[i] == '"') {
                        // ganti dengan ignorez biar bisa liat tembus
                        std::string ganti_dengan = "ignorez\" \"1\"";
                        int sisa_panjang = (i - pos) - ganti_dengan.length() + 1;
                        
                        if (sisa_panjang >= 0) {
                            // tambah spasi biar ukuran file tetap sama
                            ganti_dengan += std::string(sisa_panjang, ' ');
                            
                            // ganti di buffer
                            for (size_t j = 0; j < ganti_dengan.length() && (pos + j) < buffer.size(); j++) {
                                buffer[pos + j] = ganti_dengan[j];
                            }
                            
                            total_diganti++;
                            std::cout << "[ganti] " << kunci << " -> ignorez (posisi: " << pos << ")" << std::endl;
                        }
                    }
                }
                
                pos = i; // lanjut cari lagi
            }
        }
        
        // tulis file hasil modifikasi
        std::ofstream file_output(nama_output, std::ios::binary);
        if (!file_output) {
            std::cout << "[error] gagal bikin file output: " << nama_output << std::endl;
            return false;
        }
        
        file_output.write(buffer.data(), buffer.size());
        file_output.close();
        
        std::cout << "[sukses] file jadi: " << nama_output << std::endl;
        std::cout << "[info] total yang diganti: " << total_diganti << std::endl;
        
        return true;
    }
};

int main() {
    std::cout << "========================================" << std::endl;
    std::cout << "		nzcit2.0" << std::endl;
    std::cout << "========================================" << std::endl;
    
    pembuka_indera_keenam pembuka;
    
    if (pembuka.buka_mata_batin(8)) {
        std::cout << "sukses! lanjut jalanin ceesgo" << std::endl;
        std::cout << "kemudian suntik.sh buat aktifin indera keenam" << std::endl;
        return 0;
    } else {
        std::cout << "gagal" << std::endl;
        std::cout << "cek lagi file vpk-nya ada ato engga" << std::endl;
        return 1;
    }
}
