#include <iostream>
#include <fstream>
#include <filesystem>
#include <vector>
#include <string>
#include <map>
#include <algorithm>
#include <iomanip>
#include <limits>

//nzcit2.0 

class pembuka_mata_tf2 {
private:
    std::string folder_tf2;
    std::string folder_custom;
    
    // daftar semua class tf2 beserta file vmt nya
    std::map<std::string, std::vector<std::string>> semua_class = {
        {"scout", {"scout", "scout_blue", "scout_head_blue", "scout_red", "scout_head_red"}},
        {"sniper", {"sniper", "sniper_blue", "sniper_head_blue", "sniper_red", "sniper_head_red"}},
        {"soldier", {"soldier", "soldier_blue", "soldier_head_blue", "soldier_red", "soldier_head_red"}},
        {"demoman", {"demoman", "demoman_blue", "demoman_head_blue", "demoman_red", "demoman_head_red"}},
        {"medic", {"medic", "medic_blue", "medic_head_blue", "medic_red", "medic_head_red"}},
        {"heavy", {"heavy", "heavy_blue", "heavy_head_blue", "heavy_red", "heavy_head_red"}},
        {"pyro", {"pyro", "pyro_blue", "pyro_head_blue", "pyro_red", "pyro_head_red"}},
        {"spy", {"spy", "spy_blue", "spy_head_blue", "spy_red", "spy_head_red"}},
        {"engineer", {"engineer", "engineer_blue", "engineer_head_blue", "engineer_red", "engineer_head_red"}}
    };
    
    // warna tim (red dan blue)
    std::vector<std::string> teams = {"red", "blue"};
    
    // jenis material yang didukung
    std::vector<std::string> material_types = {
        "VertexLitGeneric",
        "LightmappedGeneric",
        "UnlitGeneric"
    };

    // mode warna yang dipilih 
    bool mode_pakai_warna = true; // default: glow ungu
    std::string nama_mode = "ungu glow";
    bool sudah_setup = false; // flag untuk cek udah setup apa belum

    // fungsi untuk format warna jadi string [r g b]
    std::string format_warna_vector(const std::vector<float>& warna) {
        std::stringstream ss;
        ss << std::fixed << std::setprecision(2);
        ss << "\"[" << warna[0] << " " << warna[1] << " " << warna[2] << "]\"";
        return ss.str();
    }

    // warna glow ungu 
    std::vector<float> get_warna_ungu_glow() {
        return {8.0, 0.0, 8.0}; // rgb super terang biar glow
    }

    // fungsi buat nambahin parameter ke file vmt
    bool tambahkan_parameter_ke_vmt(const std::string& file_path) {
        std::ifstream file(file_path);
        if (!file) {
            std::cout << "[error] gak bisa baca file: " << file_path << std::endl;
            return false;
        }

        std::string content;
        std::string line;
        bool udah_ada_ignorez = false;
        bool udah_ada_color = false;
        bool is_vertexlit = false;

        // baca file dan cek parameter yang udah ada
        while (std::getline(file, line)) {
            if (line.find("$ignorez") != std::string::npos) {
                udah_ada_ignorez = true;
            }
            if (line.find("$color") != std::string::npos || line.find("$color2") != std::string::npos) {
                udah_ada_color = true;
            }
            if (line.find("VertexLitGeneric") != std::string::npos) {
                is_vertexlit = true;
            }
            content += line + "\n";
        }
        file.close();

        // kalo bukan VertexLitGeneric, ubah jadi VertexLitGeneric
        if (!is_vertexlit) {
            for (const auto& mat_type : material_types) {
                size_t pos = content.find(mat_type);
                if (pos != std::string::npos) {
                    content.replace(pos, mat_type.length(), "VertexLitGeneric");
                    std::cout << "[modif] ubah " << mat_type << " ke VertexLitGeneric" << std::endl;
                    break;
                }
            }
        }

        // cari posisi buat nambahin parameter (sebelum tutup kurung })
        size_t last_brace = content.find_last_of('}');
        if (last_brace == std::string::npos) {
            std::cout << "[error] format vmt ga bener: " << file_path << std::endl;
            return false;
        }

        // tambahin parameter sebelum closing brace
        std::string tambahan;
        
        if (!udah_ada_ignorez) {
            tambahan += "\t\"$ignorez\" \"1\"\n";
            tambahan += "\t\"$nocull\" \"1\"\n";
        }
        
        // kalo pake warna, tambahin parameter warna glow
        if (mode_pakai_warna && !udah_ada_color) {
            auto warna_ungu = get_warna_ungu_glow();
            tambahan += "\t\"$color\" " + format_warna_vector(warna_ungu) + "\n";
            tambahan += "\t\"$color2\" " + format_warna_vector(warna_ungu) + "\n";
            tambahan += "\t\"$envmaptint\" " + format_warna_vector(warna_ungu) + "\n";
            tambahan += "\t\"$selfillum\" \"1\"\n";
            tambahan += "\t\"$selfillumtint\" " + format_warna_vector(warna_ungu) + "\n";
            tambahan += "\t\"$phong\" \"1\"\n";
            tambahan += "\t\"$phongtint\" " + format_warna_vector(warna_ungu) + "\n";
            tambahan += "\t\"$rimlight\" \"1\"\n";
            tambahan += "\t\"$rimlightboost\" \"15\"\n"; // biar glow nya kuat
            tambahan += "\t\"$ambientocclusion\" \"0\"\n"; // matiin shadow
            tambahan += "\t\"$halflambert\" \"1\"\n"; // lighting lebih terang
        }
        
        // kalo mode base (tanpa warna), tetap tambahin parameter visibility
        if (!mode_pakai_warna && !udah_ada_ignorez) {
            tambahan += "\t\"$model\" \"1\"\n";
        }

        if (!tambahan.empty()) {
            content.insert(last_brace, tambahan);
            
            // tulis file balik
            std::ofstream out_file(file_path);
            if (!out_file) {
                std::cout << "[error] gak bisa nulis file: " << file_path << std::endl;
                return false;
            }

            out_file << content;
            out_file.close();

            std::cout << "[sukses] parameter ditambahin ke: " << file_path << std::endl;
            return true;
        } else {
            std::cout << "[info] semua parameter sudah ada di: " << file_path << std::endl;
            return true;
        }
    }
    
    // fungsi buat bikin file vmt dummy
    void buat_vmt_dummy(const std::string& file_path, const std::string& texture_path) {
        std::ofstream dummy_file(file_path);
        if (dummy_file) {
            dummy_file << "\"VertexLitGeneric\"\n";
            dummy_file << "{\n";
            dummy_file << "\t\"$basetexture\" \"" << texture_path << "\"\n";
            dummy_file << "\t\"$ignorez\" \"1\"\n";
            dummy_file << "\t\"$nocull\" \"1\"\n";
            dummy_file << "\t\"$model\" \"1\"\n";
            
            if (mode_pakai_warna) {
                auto warna_ungu = get_warna_ungu_glow();
                dummy_file << "\t\"$color\" " + format_warna_vector(warna_ungu) + "\n";
                dummy_file << "\t\"$color2\" " + format_warna_vector(warna_ungu) + "\n";
                dummy_file << "\t\"$envmaptint\" " + format_warna_vector(warna_ungu) + "\n";
                dummy_file << "\t\"$selfillum\" \"1\"\n";
                dummy_file << "\t\"$selfillumtint\" " + format_warna_vector(warna_ungu) + "\n";
                dummy_file << "\t\"$phong\" \"1\"\n";
                dummy_file << "\t\"$phongtint\" " + format_warna_vector(warna_ungu) + "\n";
                dummy_file << "\t\"$rimlight\" \"1\"\n";
                dummy_file << "\t\"$rimlightboost\" \"15\"\n";
                dummy_file << "\t\"$ambientocclusion\" \"0\"\n";
                dummy_file << "\t\"$halflambert\" \"1\"\n";
            }
            
            dummy_file << "}\n";
            dummy_file.close();
            
            std::cout << "[buat] file mata ajaib " << (mode_pakai_warna ? "dengan ungu glow" : "base") << ": " << file_path << std::endl;
        } else {
            std::cout << "[error] gagal bikin file: " << file_path << std::endl;
        }
    }
    
    // proses satu class tertentu
    void proses_satu_class(const std::string& class_name) {
        std::string class_folder = folder_custom + "materials/models/player/" + class_name + "/";
        std::filesystem::create_directories(class_folder);
        
        for (const auto& team : teams) {
            // file untuk body
            std::string body_file = class_folder + class_name + "_" + team + ".vmt";
            std::string body_texture = "models/player/" + class_name + "/" + class_name + "_" + team;
            buat_vmt_dummy(body_file, body_texture);
            
            // file untuk head
            std::string head_file = class_folder + class_name + "_head_" + team + ".vmt";
            std::string head_texture = "models/player/" + class_name + "/" + class_name + "_head_" + team;
            buat_vmt_dummy(head_file, head_texture);
        }
        
        // file untuk model default (tanpa team)
        std::string default_file = class_folder + class_name + ".vmt";
        std::string default_texture = "models/player/" + class_name + "/" + class_name;
        buat_vmt_dummy(default_file, default_texture);
    }
    
    // proses semua class sekaligus
    void proses_semua_class() {
        std::cout << "[proses] bikin materials untuk semua class..." << std::endl;
        std::cout << "[mode] " << (mode_pakai_warna ? "ungu glow" : "base") << std::endl;
        
        for (const auto& [class_name, _] : semua_class) {
            std::cout << "[proses] proses class: " << class_name << std::endl;
            proses_satu_class(class_name);
        }
        
        // tambahin weapons
        std::cout << "[proses] bikin materials untuk weapons..." << std::endl;
        std::string weapons_folder = folder_custom + "materials/weapons/";
        std::filesystem::create_directories(weapons_folder);
        
        std::string weapons_vmt = weapons_folder + "weapons_mata_ajaib.vmt";
        buat_vmt_dummy(weapons_vmt, "weapons/texture_mata_ajaib");
        
        // tambahin props
        std::cout << "[proses] bikin materials untuk props..." << std::endl;
        std::string props_folder = folder_custom + "materials/props/";
        std::filesystem::create_directories(props_folder);
        
        std::string props_vmt = props_folder + "props_mata_ajaib.vmt";
        buat_vmt_dummy(props_vmt, "props/texture_mata_ajaib");
    }
    
    // scan dan modif vmt file yang udah ada
    void scan_dan_modif_vmt(const std::string& path) {
        try {
            for (const auto& entry : std::filesystem::recursive_directory_iterator(path)) {
                if (entry.is_regular_file() && entry.path().extension() == ".vmt") {
                    std::string file_path = entry.path().string();
                    
                    // skip file yang udah kita buat
                    if (file_path.find(folder_custom) != std::string::npos) {
                        continue;
                    }
                    
                    // cek kalo ini file player model, weapons, atau props
                    if (file_path.find("models/player") != std::string::npos ||
                        file_path.find("weapons") != std::string::npos ||
                        file_path.find("props") != std::string::npos) {
                        
                        std::cout << "[scan] proses file: " << file_path << std::endl;
                        tambahkan_parameter_ke_vmt(file_path);
                    }
                }
            }
        } catch (const std::filesystem::filesystem_error& e) {
            std::cout << "[warning] gak bisa akses folder: " << path << " - " << e.what() << std::endl;
        }
    }

    // minta pilihan warna dari user (cuma dipanggil sekali di awal)
    void minta_pilihan_warna() {
        std::cout << "\n[info] Pilih mode mata ajaib:" << std::endl;
        std::cout << "  1. base" << std::endl;
        std::cout << "  2. ungu glow" << std::endl;
        std::cout << "\nPilihan (1-2): ";
        
        int pilihan;
        std::cin >> pilihan;
        
        if (pilihan == 1) {
            mode_pakai_warna = false;
            nama_mode = "base";
            std::cout << "[info] Mode base dipilih: karakter akan normal tapi tembus wall" << std::endl;
        } else {
            mode_pakai_warna = true;
            nama_mode = "ungu glow";
            std::cout << "[info] Mode ungu glow dipilih: karakter akan bercahaya ungu terang!" << std::endl;
        }
    }

public:
    pembuka_mata_tf2() {
        // path folder tf2 (sesuaikan sama lokasi team tf2 steam)
        folder_tf2 = "/home/nuz/.steam/steam/steamapps/common/Team Fortress 2/tf/";
        folder_custom = folder_tf2 + "custom/nzcit2_materials/";
    }

    // setup materials awal
    bool setup_materials() {
        minta_pilihan_warna(); 
        sudah_setup = true;
        
        std::cout << "[proses] setup materials dengan mode " << nama_mode << "..." << std::endl;

        // cek folder tf2 ada apa engga
        if (!std::filesystem::exists(folder_tf2)) {
            std::cout << "[error] folder tf2 ga ketemu: " << folder_tf2 << std::endl;
            std::cout << "[info] pastikan tf2 udah terinstall" << std::endl;
            return false;
        }

        std::cout << "[info] folder tf2 ditemukan: " << folder_tf2 << std::endl;

        // bikin folder custom
        std::filesystem::create_directories(folder_custom + "materials/models/player");
        std::cout << "[info] folder custom dibuat: " << folder_custom << std::endl;

        // proses semua class
        proses_semua_class();

        // modif gameinfo.txt biar bisa pake custom materials
        std::string gameinfo_path = folder_tf2 + "gameinfo.txt";
        if (std::filesystem::exists(gameinfo_path)) {
            std::cout << "[info] modify gameinfo.txt..." << std::endl;
            
            std::ifstream gameinfo_file(gameinfo_path);
            std::string content;
            std::string line;
            
            while (std::getline(gameinfo_file, line)) {
                // ganti multiplayer_only jadi singleplayer_only (biar bisa pake custom)
                size_t pos = line.find("multiplayer_only");
                if (pos != std::string::npos) {
                    line.replace(pos, 16, "singleplayer_only");
                    std::cout << "[modif] gameinfo.txt: multiplayer -> singleplayer" << std::endl;
                }
                content += line + "\n";
            }
            gameinfo_file.close();
            
            // backup gameinfo original
            std::filesystem::copy_file(gameinfo_path, gameinfo_path + ".backup",
                                      std::filesystem::copy_options::overwrite_existing);
            
            // tulis gameinfo yang udah dimodif
            std::ofstream gameinfo_out(gameinfo_path);
            gameinfo_out << content;
            gameinfo_out.close();
            
            std::cout << "[sukses] gameinfo.txt dimodifikasi dan dibackup" << std::endl;
        } else {
            std::cout << "[error] gameinfo.txt ga ketemu: " << gameinfo_path << std::endl;
            return false;
        }

        return true;
    }

    // aktifkan mata ajaib (pakai mode yang udah dipilih)
    bool aktifkan_mata_ajaib() {
        // cek udah setup apa belum
        if (!sudah_setup) {
            std::cout << "[error] belum setup materials!" << std::endl;
            std::cout << "[info] jalankan setup materials dulu (opsi 1)" << std::endl;
            return false;
        }
        
        std::cout << "[proses] aktifkan mata ajaib dengan mode " << nama_mode << "..." << std::endl;
        
        // scan dan modif semua vmt file di folder materials
        std::string materials_path = folder_tf2 + "materials/";
        if (std::filesystem::exists(materials_path)) {
            std::cout << "[scan] scanning materials folder..." << std::endl;
            scan_dan_modif_vmt(materials_path);
        }
        
        // scan folder custom untuk vmt kita
        std::cout << "[proses] proses custom materials..." << std::endl;
        scan_dan_modif_vmt(folder_custom);
        
        return true;
    }
    
    // aktifkan mata ajaib untuk class tertentu
    bool aktifkan_mata_ajaib_class(const std::string& class_name) {
        // cek udah setup apa belum
        if (!sudah_setup) {
            std::cout << "[error] belum setup materials!" << std::endl;
            std::cout << "[info] jalankan setup materials dulu (opsi 1)" << std::endl;
            return false;
        }
        
        std::cout << "[proses] aktifkan mata ajaib untuk class " << class_name << " dengan mode " << nama_mode << "..." << std::endl;
        
        if (semua_class.find(class_name) == semua_class.end()) {
            std::cout << "[error] class " << class_name << " ga dikenal!" << std::endl;
            std::cout << "[info] class yang tersedia: ";
            for (const auto& [name, _] : semua_class) {
                std::cout << name << " ";
            }
            std::cout << std::endl;
            return false;
        }
        
        // proses cuma class tertentu
        proses_satu_class(class_name);
        
        // modif vmt untuk class tersebut
        std::string class_folder = folder_custom + "materials/models/player/" + class_name + "/";
        if (std::filesystem::exists(class_folder)) {
            for (const auto& entry : std::filesystem::directory_iterator(class_folder)) {
                if (entry.is_regular_file() && entry.path().extension() == ".vmt") {
                    tambahkan_parameter_ke_vmt(entry.path().string());
                }
            }
        }
        
        return true;
    }

    // nonaktifkan mata ajaib (balikin ke normal)
    bool nonaktifkan_mata_ajaib() {
        std::cout << "[proses] nonaktifkan mata ajaib..." << std::endl;
        
        // restore gameinfo.txt dari backup
        std::string gameinfo_path = folder_tf2 + "gameinfo.txt";
        std::string backup_path = gameinfo_path + ".backup";
        
        if (std::filesystem::exists(backup_path)) {
            std::filesystem::copy_file(backup_path, gameinfo_path,
                                      std::filesystem::copy_options::overwrite_existing);
            std::cout << "[sukses] gameinfo.txt dikembalikan ke original" << std::endl;
            
            // hapus backup
            std::filesystem::remove(backup_path);
            std::cout << "[info] backup file dihapus" << std::endl;
        } else {
            std::cout << "[info] backup file ga ketemu, skip restore" << std::endl;
        }
        
        // hapus folder custom
        if (std::filesystem::exists(folder_custom)) {
            std::filesystem::remove_all(folder_custom);
            std::cout << "[info] folder custom dihapus: " << folder_custom << std::endl;
        }
        
        sudah_setup = false; // reset flag setup
        return true;
    }
    
    // tampilin list class yang tersedia
    void tampilkan_class() {
        std::cout << "\n[info] Class yang tersedia:" << std::endl;
        int i = 1;
        for (const auto& [class_name, _] : semua_class) {
            std::cout << "  " << i << ". " << class_name << std::endl;
            i++;
        }
        std::cout << "  0. SEMUA CLASS" << std::endl;
    }
    
    // tampilin info mode yang lagi aktif
    void info_mode_sekarang() {
        if (!sudah_setup) {
            std::cout << "\n[info] Belum setup materials" << std::endl;
            return;
        }
        std::cout << "\n[info] Mode saat ini: " << nama_mode << std::endl;
        if (mode_pakai_warna) {
            std::cout << "Karakter akan berwarna ungu dengan efek glow!" << std::endl;
            std::cout << "Visibility maksimal, bahkan di jarak jauh!" << std::endl;
        } else {
            std::cout << "Karakter dengan warna normal" << std::endl;
        }
    }
    
    // cek udah setup apa belum
    bool is_sudah_setup() {
        return sudah_setup;
    }
};

void clear_screen() {
    // clear screen biar tampilan rapi
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

void tampilkan_menu() {
    std::cout << "========================================" << std::endl;
    std::cout << "             nzcit2.0" << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << "pilih opsi:" << std::endl;
    std::cout << "1. setup materials" << std::endl;
    std::cout << "2. aktifkan mata ajaib untuk semua class" << std::endl;
    std::cout << "3. aktifkan mata ajaib untuk class tertentu" << std::endl;
    std::cout << "4. nonaktifkan mata ajaib" << std::endl;
    std::cout << "5. info mode saat ini" << std::endl;
    std::cout << "6. keluar" << std::endl;
    std::cout << "pilihan (1-6): ";
}

int main() {
    pembuka_mata_tf2 tools;
    bool running = true;
    
    while (running) {
        clear_screen();
        tampilkan_menu();
        
        int pilihan;
        std::cin >> pilihan;
        
        // clear input buffer
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        
        // deklarasi variabel yang dipakai di case 2 dan 3
        char confirm_all;
        std::string class_pilihan;
        
        switch(pilihan) {
            case 1: {
                clear_screen();
                if (tools.setup_materials()) {
                    std::cout << "\n========================================" << std::endl;
                    std::cout << "sukses: materials udah disetup!" << std::endl;
                    tools.info_mode_sekarang();
                    std::cout << "semua class TF2 sudah siap untuk mata ajaib" << std::endl;
                } else {
                    std::cout << "\n========================================" << std::endl;
                    std::cout << "gagal: setup materials" << std::endl;
                }
                break;
            }
                
            case 2: {
                clear_screen();
                tools.tampilkan_class();
                std::cout << "\n[konfirmasi] Aktifkan mata ajaib untuk semua class? (y/n): ";
                std::cin >> confirm_all;
                std::cin.ignore();
                
                clear_screen();
                if (confirm_all == 'y' || confirm_all == 'Y') {
                    if (tools.aktifkan_mata_ajaib()) {
                        std::cout << "========================================" << std::endl;
                        std::cout << "sukses: mata ajaib aktif untuk semua class!" << std::endl;
                        tools.info_mode_sekarang();
                        std::cout << "semua player dan weapons akan terlihat!" << std::endl;
                    } else {
                        std::cout << "========================================" << std::endl;
                        std::cout << "gagal: aktifkan mata ajaib" << std::endl;
                    }
                } else {
                    std::cout << "========================================" << std::endl;
                    std::cout << "dibatalkan: mata ajaib tidak diaktifkan" << std::endl;
                }
                break;
            }
                
            case 3: {
                clear_screen();
                tools.tampilkan_class();
                std::cout << "\nmasukkan nama class (atau 'all' untuk semua): ";
                std::cin >> class_pilihan;
                std::cin.ignore();
                
                // convert ke lowercase biar gampang compare nya
                std::transform(class_pilihan.begin(), class_pilihan.end(), class_pilihan.begin(), ::tolower);
                
                if (class_pilihan == "all" || class_pilihan == "0") {
                    clear_screen();
                    std::cout << "[konfirmasi] Aktifkan mata ajaib untuk semua class? (y/n): ";
                    char confirm;
                    std::cin >> confirm;
                    std::cin.ignore();
                    
                    clear_screen();
                    if (confirm == 'y' || confirm == 'Y') {
                        if (tools.aktifkan_mata_ajaib()) {
                            std::cout << "========================================" << std::endl;
                            std::cout << "sukses: mata ajaib aktif untuk semua class!" << std::endl;
                            tools.info_mode_sekarang();
                        } else {
                            std::cout << "========================================" << std::endl;
                            std::cout << "gagal: aktifkan mata ajaib" << std::endl;
                        }
                    } else {
                        std::cout << "========================================" << std::endl;
                        std::cout << "dibatalkan: mata ajaib tidak diaktifkan" << std::endl;
                    }
                } else {
                    clear_screen();
                    if (tools.aktifkan_mata_ajaib_class(class_pilihan)) {
                        std::cout << "========================================" << std::endl;
                        std::cout << "sukses: mata ajaib aktif untuk class " << class_pilihan << "!" << std::endl;
                        tools.info_mode_sekarang();
                    } else {
                        std::cout << "========================================" << std::endl;
                        std::cout << "gagal: class tidak ditemukan atau error" << std::endl;
                    }
                }
                break;
            }
                
            case 4: {
                clear_screen();
                if (tools.nonaktifkan_mata_ajaib()) {
                    std::cout << "\n========================================" << std::endl;
                    std::cout << "sukses: mata ajaib nonaktif!" << std::endl;
                    std::cout << "tf2 udah kembali normal" << std::endl;
                } else {
                    std::cout << "\n========================================" << std::endl;
                    std::cout << "gagal: nonaktifkan mata ajaib" << std::endl;
                }
                break;
            }
                
            case 5: {
                clear_screen();
                std::cout << "========================================" << std::endl;
                std::cout << "             INFO MODE" << std::endl;
                std::cout << "========================================" << std::endl;
                tools.info_mode_sekarang();
                break;
            }
                
            case 6: {
                clear_screen();
                std::cout << "========================================" << std::endl;
                std::cout << "      nzcit2.0 ditutup!" << std::endl;
                std::cout << "========================================" << std::endl;
                running = false;
                continue;
            }
                
            default: {
                clear_screen();
                std::cout << "========================================" << std::endl;
                std::cout << "pilihan ga valid!" << std::endl;
                break;
            }
        }
        
        // pause sebelum balik ke menu
        if (pilihan != 6 && running) {
            std::cout << "\n========================================" << std::endl;
            std::cout << "tekan enter untuk kembali ke menu...";
            std::cin.get();
        }
    }
    
    return 0;
}
