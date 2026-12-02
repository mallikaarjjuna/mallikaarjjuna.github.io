#include <iostream>
#include <string>
#include <vector>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <algorithm>
#include <ctime>
#include <map>
#include <thread>
#include <chrono>
#include <csignal>
#include "json.hpp"      // <--- ADD THIS

extern "C" {
    #include "swephexp.h"
}

#include "shadbala.h" 
#include "texts.h"       // <--- NEW PHASE 4: EXTERNALIZED TEXTS
#include "texts_te.h"    // <--- TELUGU TRANSLATION ARRAYS

using namespace std;
using json = nlohmann::json; // <--- ADD THIS

// =========================================================================
// DATA STRUCTURES & CONSTANTS
// =========================================================================
const double TRUE_SIDEREAL_YEAR = 365.256363004;

struct City { string name; double lat; double lon; double tz_offset; };

const vector<City> city_db = {
	{"Nellore", 14.442599, 79.986458, 5.5},
	{"Kavali", 14.913181, 79.992981, 5.5},
	{"Atmakur", 14.616700, 79.616700, 5.5},
    {"Kovur", 14.483333, 79.983333, 5.5},
	{"Madanapalle", 13.553956, 78.502394, 5.5},
	{"Tirupati", 13.629065, 79.424446, 5.5},


	{"Guntur", 16.306700, 80.436500, 5.5},
	{"Mumbai", 19.076000, 72.877700, 5.5},
	{"Guwahati", 26.144500, 91.736200, 5.5},
	
	{"Tiruchirappalli", 10.815836, 78.704673, 5.5},
	{"Khanna", 30.704207, 76.216345, 5.5},
	{"Patchalatadiparru", 16.111750, 80.536667, 5.5},
    {"Nimmakuru", 16.270300, 80.996700, 5.5},
    {"Hyderabad", 17.385044, 78.486671, 5.5},
    {"Chennai", 13.082680, 80.270718, 5.5},
    {"Bitragunta", 13.966700, 80.083300, 5.5},
    {"Krishna", 16.270300, 80.996700, 5.5},
    {"Bangalore", 12.971600, 77.594600, 5.5},
    {"Mumbai", 19.076000, 72.877700, 5.5},
    {"Delhi", 28.613900, 77.209000, 5.5},
    {"Kolkata", 22.572600, 88.363900, 5.5},
	{"Pune", 18.5204, 73.8567, 5.5},
    {"Jaipur", 26.9124, 75.7873, 5.5},
    {"Varanasi", 25.3176, 82.9739, 5.5},
    {"Ahmedabad", 23.0225, 72.5714, 5.5},
	{"Prayagraj",  25.435800, 81.846300, 5.5}, 
	{"Allahabad",  25.435800, 81.846300, 5.5}, 
	{"Mangalore",  12.914100, 74.856000, 5.5}, 
	{"Indore",     22.719600, 75.857700, 5.5}, 
	{"Rameswaram",  9.287600, 79.312900, 5.5},
	{"Mogalthur", 16.409321, 81.595438, 5.5},
    {"Jamshedpur", 22.805618, 86.203110, 5.5},

	    // North America
    {"New York City", 40.712776, -74.005974, -5.0},
    {"San Francisco", 37.774929, -122.419416, -8.0},
    {"Los Angeles", 34.052234, -118.243685, -8.0},
    {"Chicago", 41.878114, -87.629798, -6.0},
    {"Washington, D.C.", 38.907192, -77.036871, -5.0},
    {"Toronto", 43.653226, -79.383184, -5.0},
    {"Vancouver", 49.282729, -123.120738, -8.0},

    // Europe
    {"London", 51.507351, -0.127758, 0.0},
    {"Amsterdam", 52.367573, 4.904139, 1.0},
    {"Berlin", 52.520007, 13.404954, 1.0},
    {"Frankfurt", 50.110922, 8.682127, 1.0},
    {"Paris", 48.856614, 2.352222, 1.0},

    // Asia-Pacific & Middle East
    {"Dubai", 25.204849, 55.270783, 4.0},
    {"Singapore", 1.352083, 103.819836, 8.0},
    {"Tokyo", 35.676192, 139.650327, 9.0},
    {"Sydney", -33.868820, 151.209296, 10.0},
    {"Melbourne", -37.813628, 144.963058, 10.0},
	{"Novo-Mesto", 45.803900, 15.168900, 1.0},

	// South America & Africa
    {"Sao Paulo", -23.550520, -46.633308, -3.0},
    {"Johannesburg", -26.204103, 28.047305, 2.0},
    // Extra US Tech Hub
    {"Seattle", 47.606209, -122.332071, -8.0}
};

const char* en_short_p_names[] = {"Asc", "Su", "Mo", "Ma", "Me", "Ju", "Ve", "Sa", "Ra", "Ke"};

// ==========================================
// NAMA NAKSHATRA (NAMING SYLLABLES)
// ==========================================
const char* nama_aksharas[27][4] = {
    {"Chu", "Che", "Cho", "La"}, {"Li", "Lu", "Le", "Lo"}, {"A", "I", "U", "E"},
    {"O", "Va", "Vi", "Vu"}, {"Ve", "Vo", "Ka", "Ki"}, {"Ku", "Gha", "Ng", "Chha"},
    {"Ke", "Ko", "Ha", "Hi"}, {"Hu", "He", "Ho", "Da"}, {"Di", "Du", "De", "Do"},
    {"Ma", "Mi", "Mu", "Me"}, {"Mo", "Ta", "Ti", "Tu"}, {"Te", "To", "Pa", "Pi"},
    {"Pu", "Sha", "Na", "Tha"}, {"Pe", "Po", "Ra", "Ri"}, {"Ru", "Re", "Ro", "Ta"},
    {"Ti", "Tu", "Te", "To"}, {"Na", "Ni", "Nu", "Ne"}, {"No", "Ya", "Yi", "Yu"},
    {"Ye", "Yo", "Bha", "Bhi"}, {"Bhu", "Dha", "Pha", "Dha"}, {"Bhe", "Bho", "Ja", "Ji"},
    {"Ju", "Je", "Jo", "Gha"}, {"Ga", "Gi", "Gu", "Ge"}, {"Go", "Sa", "Si", "Su"},
    {"Se", "So", "Da", "Di"}, {"Du", "Tha", "Jha", "Na"}, {"De", "Do", "Cha", "Chi"}
};

struct Transition { int rashi_idx, nak_idx, pada, h, m, s; bool is_rashi_change; };
struct Karaka { int p_idx; double deg; };
struct DashaPeriod { int lord_idx; double start_jd; double duration; };
struct DashaState { double start; double duration; int lord; };
struct TransitHit { string p_name; string hit_type; };


// =========================================================================
// ENGINE CLASS
// =========================================================================

class JyotishaEngine {
public:
    string user_name = "";
    string user_gender = "";
    bool json_mode = false;
    bool telugu_mode = false;
    bool html_mode = false;
	bool vimsopaka_debug = false;
    bool d60_deity_mode = false;
    double dasha_year_len; // NEW: Dynamic Dasha Time Constant

    string get_month_name(int month) const {
        const char* te_months[] = {"", "జనవరి", "ఫిబ్రవరి", "మార్చి", "ఏప్రిల్", "మే", "జూన్", "జూలై", "ఆగస్టు", "సెప్టెంబరు", "అక్టోబరు", "నవంబరు", "డిసెంబరు"};
        return telugu_mode ? te_months[month] : to_string(month);
    }
    
    string get_paksha(int tithi_idx) const {
        return telugu_mode ? ((tithi_idx < 15) ? "శుక్ల పక్షం" : "కృష్ణ పక్షం") : ((tithi_idx < 15) ? "Shukla" : "Krishna");
    }
    // ==========================================
    // TELUGU TRANSLATION WRAPPERS
    // ==========================================
    string get_planet_name(int idx) const { return telugu_mode ? te_p_names_full[idx] : p_names_full[idx]; }
    string get_short_planet(int idx) const { return telugu_mode ? te_short_p_names[idx] : en_short_p_names[idx]; }
    string get_rashi_name(int idx) const { return telugu_mode ? te_rashi_names[idx] : rashi_names[idx]; }
    string get_short_rashi(int idx) const { return telugu_mode ? te_short_rashi[idx] : short_rashi[idx]; }
    string get_nak_name(int idx) const { return telugu_mode ? te_nak_names[idx] : nak_names[idx]; }
    string get_weekday(int idx) const { return telugu_mode ? te_weekdays[idx] : weekdays[idx]; }
    string get_tithi(int idx) const { return telugu_mode ? te_tithi_names[idx] : tithi_names[idx]; }
    string get_yoga(int idx) const { return telugu_mode ? te_yoga_names[idx] : yoga_names[idx]; }
    string get_dasha_lord(int idx) const { return telugu_mode ? te_dasha_lords[idx] : dasha_lords[idx]; }
    string get_dasha_level(int idx) const { return telugu_mode ? te_dasha_levels[idx] : dasha_levels[idx]; }
    string get_tara(int idx) const { return telugu_mode ? te_tara_names[idx] : tara_names[idx]; }
    // ==========================================

    double tjd_ut;
    int32 iflag;
    City location;
    
    double local_hour_decimal;
    double sunrise_hour_decimal = 6.0, sunset_hour_decimal = 18.0;
    int current_weekday = 0;
    
    double sun_lon, moon_lon, lagna_lon, vertex_lon; // Added vertex_lon
    double planet_lons[11]; // Expanded from 10 to 11
    int natal_scores[11] = {0}; 
    double house_cusps[13]; 
    string rashi_grid[12] = {"", "", "", "", "", "", "", "", "", "", "", ""};
    int planet_rashis[11];  // Expanded from 10 to 11
    
    // --- New Phase 4 Jaimini Variables ---
    int atmakaraka_idx = 0;
    int darakaraka_idx = 0;

// --- Search Helper Functions ---
int get_planet_idx(string p_name) {
        string p_lower = p_name; transform(p_lower.begin(), p_lower.end(), p_lower.begin(), ::tolower);
        if (p_lower == "lagna" || p_lower == "ascendant" || p_lower == "asc") return 0;
        if (p_lower == "surya" || p_lower == "sun" || p_lower == "ravi") return 1;
        if (p_lower == "chandra" || p_lower == "moon") return 2;
        if (p_lower == "mangal" || p_lower == "mars" || p_lower == "kuja") return 3;
        if (p_lower == "budha" || p_lower == "mercury") return 4;
        if (p_lower == "guru" || p_lower == "jupiter" || p_lower == "brihaspati") return 5;
        if (p_lower == "shukra" || p_lower == "venus" || p_lower == "sukra") return 6;
        if (p_lower == "shani" || p_lower == "saturn") return 7;
        if (p_lower == "rahu") return 8;
        if (p_lower == "ketu") return 9;
        if (p_lower == "vertex" || p_lower == "vx") return 10;
        return -1;
    }
	
    int get_rashi_idx(string s_name) {
        string s_lower = s_name; transform(s_lower.begin(), s_lower.end(), s_lower.begin(), ::tolower);
        if (s_lower == "mesha" || s_lower == "mesh") return 0;
        if (s_lower == "vrishabha" || s_lower == "vrish") return 1;
        if (s_lower == "mithuna" || s_lower == "mitu") return 2;
        if (s_lower == "karka" || s_lower == "karkataka") return 3;
        if (s_lower == "simha" || s_lower == "simh") return 4;
        if (s_lower == "kanya" || s_lower == "kany") return 5;
        if (s_lower == "tula") return 6;
        if (s_lower == "vrishchika" || s_lower == "vrischika") return 7;
        if (s_lower == "dhanu" || s_lower == "dhanus") return 8;
        if (s_lower == "makara" || s_lower == "makar") return 9;
        if (s_lower == "kumbha" || s_lower == "kumbh") return 10;
        if (s_lower == "meena" || s_lower == "meen") return 11;
        return -1;
    }
	
    int get_arudha(int target_house_num) const {
        int lagna = planet_rashis[0];
        int start_sign = (lagna + target_house_num - 1) % 12;
        string lord_name = rashi_lords[start_sign];
        int lord_idx = 1;
        for (int p=1; p<=7; p++) { if (string(p_names_full[p]) == lord_name) lord_idx = p; }
        int lord_sign = planet_rashis[lord_idx];
        int steps = (lord_sign - start_sign + 12) % 12;
        int arudha_sign = (lord_sign + steps) % 12;
        // Jaimini Exceptions: If lord is in its own sign or 7th from it
        if (steps == 0) arudha_sign = (arudha_sign + 9) % 12; // 10th therefrom
        else if (steps == 6) arudha_sign = (arudha_sign + 3) % 12; // 4th therefrom
        return arudha_sign;
    }
    
// --- New Phase 3 Variables ---
    int sav_scores[12] = {0}; 
    int bav_scores[7][12] = {0};
    bool av_calculated = false; 
    int node_calc_type;
	
    string json_output = "{\n";

    JyotishaEngine(int y, int m, int d, int h, int min, int sec, City loc, bool j_mode, bool t_mode = false, bool h_mode = false, bool savana_mode = false, bool use_true_node = false) {
        location = loc; json_mode = j_mode; telugu_mode = t_mode; html_mode = h_mode;
        
        // Dynamically assign True Node or Mean Node
        node_calc_type = use_true_node ? 11 : 10; // 11 = SE_TRUE_NODE, 10 = SE_MEAN_NODE
        
        // Set dynamic dasha year length (360 for Savana, Exact Sidereal otherwise)
        dasha_year_len = savana_mode ? 360.0 : TRUE_SIDEREAL_YEAR;
        
        local_hour_decimal = h + (min / 60.0) + (sec / 3600.0);
        double time_ut = local_hour_decimal - location.tz_offset;
        swe_set_ephe_path((char*)"./ephe"); 
        swe_set_sid_mode(SE_SIDM_LAHIRI, 0, 0);
        tjd_ut = swe_julday(y, m, d, time_ut, SE_GREG_CAL);
        swe_set_topo(location.lon, location.lat, 0.0);
        iflag = SEFLG_SWIEPH | SEFLG_SIDEREAL | SEFLG_SPEED | SEFLG_TRUEPOS;

        if (!json_mode && !html_mode) {
            printf("\n=== PURE ASTRONOMICAL C++ ENGINE OUTPUT ===\n");
            printf("Local Date: %02d/%02d/%04d | Local Time: %02d:%02d:%02d\n", d, m, y, h, min, sec);
            printf("Location: %s (Lat: %f, Lon: %f, TZ: %+.1f)\n", location.name.c_str(), location.lat, location.lon, location.tz_offset);
            printf("Time Protocol: %s Year (%.4f Days)\n", savana_mode ? "Savana" : "Sidereal", dasha_year_len);
            printf("Node Protocol: %s\n", use_true_node ? "True Node" : "Mean Node"); // <--- UI CONFIRMATION
        }
    }
	
    ~JyotishaEngine() { swe_close(); }
	
    string format_time_only(double jd) {
        int y, m, d; double jut;
        swe_revjul(jd + (location.tz_offset / 24.0), SE_GREG_CAL, &y, &m, &d, &jut);
        int h = (int)jut; int min = (int)((jut - h) * 60.0); int sec = (int)round((((jut - h) * 60.0) - min) * 60.0);
        if (sec >= 60) { sec -= 60; min += 1; } if (min >= 60) { min -= 60; h += 1; }
        char buf[32]; snprintf(buf, sizeof(buf), "%02d:%02d:%02d", h, min, sec);
        return string(buf);
    }

    string jd_to_string(double jd) {
        int y, m, d; double jut;
        swe_revjul(jd + (location.tz_offset / 24.0), SE_GREG_CAL, &y, &m, &d, &jut);
        int h = (int)jut; int min = (int)((jut - h) * 60.0); int sec = (int)round((((jut - h) * 60.0) - min) * 60.0);
        if (sec >= 60) { sec -= 60; min += 1; } if (min >= 60) { min -= 60; h += 1; }
        char buf[64]; snprintf(buf, sizeof(buf), "%02d/%02d/%04d %02d:%02d:%02d", d, m, y, h, min, sec);
        return string(buf);
    }

    string format_dms(double decimal_degrees) {
        int d = (int)decimal_degrees; double f_deg = decimal_degrees - d;
        int m = (int)(f_deg * 60.0); int s = (int)round((f_deg * 60.0 - m) * 60.0);
        if (s >= 60) { s -= 60; m += 1; } if (m >= 60) { m -= 60; d += 1; }
        int sign = d / 30; d = d % 30;
        char buf[32]; snprintf(buf, sizeof(buf), "%02d° %s %02d'%02d\"", d, short_rashi[sign], m, s);
        return string(buf);
    }

double get_planet_lon_on_jd(int p_idx, double jd) {
        int planets[] = {SE_SUN, SE_MOON, SE_MARS, SE_MERCURY, SE_JUPITER, SE_VENUS, SE_SATURN, node_calc_type};
        double xx[6]; char serr[256];
        if (p_idx == 0 || p_idx == 10) {
            double cusps[13], ascmc[10];
            swe_houses_ex(jd, iflag, location.lat, location.lon, 'P', cusps, ascmc);
            return (p_idx == 0) ? ascmc[0] : ascmc[3]; // ascmc[3] is the true Vertex
        } else if (p_idx < 9) {
            swe_calc_ut(jd, planets[p_idx-1], iflag, xx, serr);
            return xx[0];
        } else if (p_idx == 9) { 
            swe_calc_ut(jd, node_calc_type, iflag, xx, serr);
            return fmod(xx[0] + 180.0, 360.0);
        }
        return 0.0;
    }

// =========================================================================
    // SINGLE SOURCE OF TRUTH: BPHS / PHALADEEPIKA CORE TABLES & HELPERS
    // =========================================================================
    static double norm_lon_360(double lon) {
        double v = fmod(lon, 360.0);
        if (v < 0.0) v += 360.0;
        if (v >= 360.0) v = 0.0; // Guards against -1e-17 + 360.0 == 360.0
        return v;
    }

    static int get_rashi_lord(int rashi) {
        static const int lords[12] = {3, 6, 4, 2, 1, 4, 6, 3, 5, 7, 7, 5};
        return lords[(rashi % 12 + 12) % 12];
    }

    // BPHS Ch. 3 Naisargika (Natural) Friendship: +1 Friend, 0 Neutral, -1 Enemy (Shukra -> Guru = 0)
    static int get_natural_friendship(int pl, int lord) {
        if (pl < 1 || pl > 7 || lord < 1 || lord > 7) return 0;
        static const int nat_friend[8][8] = {
            {0,  0,  0,  0,  0,  0,  0,  0},
            {0,  0,  1,  1,  0,  1, -1, -1}, // 1: Surya
            {0,  1,  0,  0,  1,  0,  0,  0}, // 2: Chandra
            {0,  1,  1,  0, -1,  1,  0,  0}, // 3: Mangal
            {0,  1, -1,  0,  0,  0,  1,  0}, // 4: Budha
            {0,  1,  1,  1, -1,  0, -1,  0}, // 5: Guru
            {0, -1, -1,  0,  1,  0,  0,  1}, // 6: Shukra
            {0, -1, -1, -1,  1,  0,  1,  0}  // 7: Shani
        };
        return nat_friend[pl][lord];
    }

    // BPHS Ch. 3 Panchadha Maitri (-2 Adhi-Shatru to +2 Adhi-Mitra)
    static int get_panchadha_score(int pl, int lord, const int* rasi_arr) {
        if (pl < 1 || pl > 7 || lord < 1 || lord > 7 || !rasi_arr) return 0;
        int nat = get_natural_friendship(pl, lord);
        int d = (rasi_arr[lord] - rasi_arr[pl] + 12) % 12 + 1;
        int temp = (d == 2 || d == 3 || d == 4 || d == 10 || d == 11 || d == 12) ? 1 : -1;
        return nat + temp;
    }

    int get_panchadha_score(int pl, int lord) const {
        return get_panchadha_score(pl, lord, planet_rashis);
    }

    // BPHS Ch. 7 Vimsopaka 20-point scale: Own=20, AM=18, M=15, S=10, Sh=7, ASh=5
    static int get_vimsopaka_points_20(int pl, int r_lord, const int* rasi_arr) {
        if (pl == r_lord) return 20;
        int pm = get_panchadha_score(pl, r_lord, rasi_arr);
        if (pm >= 2)       return 18;
        else if (pm == 1)  return 15;
        else if (pm == 0)  return 10;
        else if (pm == -1) return 7;
        return 5;
    }

    // Classical 1-indexed Bhaga check: Nth degree = [(N - 1)°00'00", N°00'00")
    static bool is_in_bhaga(double deg_in_rashi, int target_deg) {
        if (target_deg <= 0 || target_deg > 30) return false;
        return (deg_in_rashi >= (target_deg - 1.0)) && (deg_in_rashi < static_cast<double>(target_deg));
    }

    // Pushkara Bhaga — Vidyamadhaviya / C.S. Patel Elemental (Fire 21, Earth 14, Air 24, Water 7)
    static int get_pushkara_bhaga_deg(int rashi) {
        static const int push_deg[12] = {21, 14, 24, 7, 21, 14, 24, 7, 21, 14, 24, 7};
        // Alternate Jataka Parijata 1.58: {21, 14, 18, 8, 19, 9, 24, 11, 23, 14, 19, 9}
        return push_deg[(rashi % 12 + 12) % 12];
    }

    static double get_pushkara_bhaga_midpoint_lon(int rashi) {
        int r = (rashi % 12 + 12) % 12;
        return (r * 30.0) + (get_pushkara_bhaga_deg(r) - 0.5);
    }

    static bool is_pushkara_bhaga(int rashi, double deg_in_rashi) {
        return is_in_bhaga(deg_in_rashi, get_pushkara_bhaga_deg(rashi));
    }

    static bool is_pushkara_bhaga(double lon) {
        double norm = norm_lon_360(lon);
        int r = static_cast<int>(norm / 30.0);
        if (r > 11) r = 11;
        return is_pushkara_bhaga(r, norm - (r * 30.0));
    }

    // Pushkara Navamsha — 24-Pada Table (Fire {6,8}, Earth {2,4}, Air {5,7}, Water {0,2})
    static bool is_pushkara_navamsha(int rashi, double deg_in_rashi) {
        static const int push_nav[4][2] = {
            {6, 8}, // Fire:  Mesha, Simha, Dhanu
            {2, 4}, // Earth: Vrishabha, Kanya, Makara
            {5, 7}, // Air:   Mithuna, Tula, Kumbha
            {0, 2}  // Water: Karka, Vrishchika, Meena
        };
        int elem = (rashi % 4 + 4) % 4;
        int nav_idx = static_cast<int>((deg_in_rashi * 9.0) / 30.0);
        if (nav_idx < 0) nav_idx = 0;
        if (nav_idx > 8) nav_idx = 8;
        return (nav_idx == push_nav[elem][0] || nav_idx == push_nav[elem][1]);
    }

    static bool is_pushkara_navamsha(double lon) {
        double norm = norm_lon_360(lon);
        int r = static_cast<int>(norm / 30.0);
        if (r > 11) r = 11;
        return is_pushkara_navamsha(r, norm - (r * 30.0));
    }

    // Mrityu Bhaga — Phaladeepika Ch. 13 (Moon) + Jataka Parijata Ch. 1.57-61 (Lagna..Ketu)
    static int get_mrityu_bhaga_deg(int p_idx, int rashi) {
        if (p_idx < 0 || p_idx > 9) return -1;
        static const int mb_deg[10][12] = {
            { 1,  9, 22, 22, 25,  2,  4, 23, 18, 20, 24, 10}, // 0: Lagna
            {20,  9, 12,  6,  8, 24, 16, 17, 22,  2,  3, 23}, // 1: Surya
            {26, 12, 13, 25, 24, 11, 26, 14, 13, 25,  5, 12}, // 2: Chandra
            {19, 28, 25, 23, 29, 28, 14, 21,  2, 15, 11,  6}, // 3: Mangal
            {15, 14, 13, 12,  8, 18, 20, 10, 21, 22,  7,  5}, // 4: Budha
            {19, 29, 12, 27,  6,  4, 13, 10, 17, 11, 15, 28}, // 5: Guru
            {28, 15, 11, 17, 10, 13,  4,  6, 27, 12, 29, 19}, // 6: Shukra
            {10,  4,  7,  9, 12, 16,  3, 18, 28, 14, 13, 15}, // 7: Shani
            {14, 13, 12, 11, 24, 23, 22, 21, 10, 20, 18,  8}, // 8: Rahu
            { 8, 18, 20, 10, 21, 22, 23, 24, 11, 12, 13, 14}  // 9: Ketu
        };
        return mb_deg[p_idx][(rashi % 12 + 12) % 12];
    }

    static double get_mrityu_bhaga_midpoint_lon(int p_idx, int rashi) {
        int deg = get_mrityu_bhaga_deg(p_idx, rashi);
        if (deg <= 0) return -1.0;
        int r = (rashi % 12 + 12) % 12;
        return (r * 30.0) + (deg - 0.5);
    }

    static bool is_mrityu_bhaga(int p_idx, int rashi, double deg_in_rashi) {
        return is_in_bhaga(deg_in_rashi, get_mrityu_bhaga_deg(p_idx, rashi));
    }

    static bool is_mrityu_bhaga(int p_idx, double lon) {
        double norm = norm_lon_360(lon);
        int r = static_cast<int>(norm / 30.0);
        if (r > 11) r = 11;
        return is_mrityu_bhaga(p_idx, r, norm - (r * 30.0));
    }
	
// =========================================================================
    // TRUE PARASHARI VARGA (DIVISIONAL CHART) CALCULATOR
    // =========================================================================

int get_varga(int v_num, double lon) const {
        lon = fmod(lon, 360.0);
        if (lon < 0.0) lon += 360.0;
        if (lon >= 360.0) lon = 0.0; // Guards against -1e-17 + 360.0 == 360.0

        int rashi = static_cast<int>(lon / 30.0);
        if (rashi < 0)  rashi = 0;
        if (rashi > 11) rashi = 11;

        double deg = lon - (rashi * 30.0);
        if (deg < 0.0) deg = 0.0;

        int element  = rashi % 4;       // 0=Fire, 1=Earth, 2=Air, 3=Water
        int mobility = rashi % 3;       // 0=Movable, 1=Fixed, 2=Dual
        bool is_odd  = (rashi % 2 == 0);// 0 (Aries), 2 (Gemini), etc. are Odd

        // Multiply before dividing + clamp to [0, n-1] to prevent IEEE-754 cusp drift/overflow
        auto part = [&](int n) {
            int p = static_cast<int>((deg * static_cast<double>(n)) / 30.0);
            if (p < 0)  p = 0;
            if (p >= n) p = n - 1;
            return p;
        };

        switch (v_num) {
            case 1: // Rashi
                return rashi;
            case 2: // Hora (Parashara Traditional)
                return is_odd ? (deg < 15.0 ? 4 : 3) : (deg < 15.0 ? 3 : 4);
            case 3: // Drekkana
                return (rashi + part(3) * 4) % 12;
            case 4: // Chaturthamsa
                return (rashi + part(4) * 3) % 12;
            case 7: // Saptamsa
                return (is_odd ? (rashi + part(7)) : (rashi + 6 + part(7))) % 12;
            case 9: { // Navamsa
                static const int start[4] = {0, 9, 6, 3};
                return (start[element] + part(9)) % 12;
            }
            case 10: // Dasamsa
                return (is_odd ? (rashi + part(10)) : (rashi + 8 + part(10))) % 12;
            case 11: // Rudramsa (JHora / Rath Standard)
                return ((12 - rashi) % 12 + part(11)) % 12;
            case 12: // Dwadasamsa
                return (rashi + part(12)) % 12;
            case 16: { // Shodashamsa
                static const int start[3] = {0, 4, 8};
                return (start[mobility] + part(16)) % 12;
            }
            case 20: { // Vimshamsa
                static const int start[3] = {0, 8, 4};
                return (start[mobility] + part(20)) % 12;
            }
            case 24: // Chaturvimshamsa (JHora Standard)
                return ((is_odd ? 4 : 3) + part(24)) % 12;
            case 27: { // Saptavimshamsa
                static const int start[4] = {0, 3, 6, 9};
                return (start[element] + part(27)) % 12;
            }
            case 30: // Trimsamsa (Parashara Unequal Arcs)
                if (is_odd) {
                    if (deg < 5.0)       return 0;
                    else if (deg < 10.0) return 10;
                    else if (deg < 18.0) return 8;
                    else if (deg < 25.0) return 2;
                    else                 return 6;
                } else {
                    if (deg < 5.0)       return 1;
                    else if (deg < 12.0) return 5;
                    else if (deg < 20.0) return 11;
                    else if (deg < 25.0) return 9;
                    else                 return 7;
                }
            case 40: // Khavedamsa
                return ((is_odd ? 0 : 6) + part(40)) % 12;
            case 45: { // Akshavedamsa
                static const int start[3] = {0, 4, 8};
                return (start[mobility] + part(45)) % 12;
            }
            case 60: // Shashtiamsa
                return (rashi + part(60)) % 12;
            default:
                return rashi;
        }
    }

    double get_varga_absolute_lon(int v_num, double lon) {
        if (v_num == 1) return fmod(lon + 360.0, 360.0);
        
        int rashi = get_varga(v_num, lon);
        double deg_in_d1 = fmod(lon, 30.0);
        if (deg_in_d1 < 0) deg_in_d1 += 30.0;
        
        double v_deg = 0.0;
        if (v_num == 30) {
            int base_rashi = (int)(fmod(lon, 360.0) / 30.0);
            if (base_rashi % 2 == 0) { // Odd Signs
                if (deg_in_d1 < 5.0) v_deg = (deg_in_d1 / 5.0) * 30.0;
                else if (deg_in_d1 < 10.0) v_deg = ((deg_in_d1 - 5.0) / 5.0) * 30.0;
                else if (deg_in_d1 < 18.0) v_deg = ((deg_in_d1 - 10.0) / 8.0) * 30.0;
                else if (deg_in_d1 < 25.0) v_deg = ((deg_in_d1 - 18.0) / 7.0) * 30.0;
                else v_deg = ((deg_in_d1 - 25.0) / 5.0) * 30.0;
            } else { // Even Signs
                if (deg_in_d1 < 5.0) v_deg = (deg_in_d1 / 5.0) * 30.0;
                else if (deg_in_d1 < 12.0) v_deg = ((deg_in_d1 - 5.0) / 7.0) * 30.0;
                else if (deg_in_d1 < 20.0) v_deg = ((deg_in_d1 - 12.0) / 8.0) * 30.0;
                else if (deg_in_d1 < 25.0) v_deg = ((deg_in_d1 - 20.0) / 5.0) * 30.0;
                else v_deg = ((deg_in_d1 - 25.0) / 5.0) * 30.0;
            }
        } else {
            // Harmonic multiplication cleanly isolates the internal degree for equally-divided vargas
            v_deg = fmod(lon * v_num, 30.0);
        }
        return (rashi * 30.0) + v_deg;
    }

void calculate_chart() {
        double ascmc[10];
        if (swe_houses_ex(tjd_ut, iflag, location.lat, location.lon, 'P', house_cusps, ascmc) >= 0) {
            lagna_lon = ascmc[0]; planet_lons[0] = lagna_lon; planet_rashis[0] = (int)(lagna_lon / 30.0); 
            process_planet(0, lagna_lon); 
            
            // --- NEW: EXTRACT VERTEX FOR SYNASTRY FATE ALIGNMENT ---
            vertex_lon = ascmc[3];
            planet_lons[10] = vertex_lon;
            planet_rashis[10] = (int)(vertex_lon / 30.0);
        }

        int planets[] = {SE_SUN, SE_MOON, SE_MARS, SE_MERCURY, SE_JUPITER, SE_VENUS, SE_SATURN, node_calc_type};
        double xx[6]; char serr[256];

        for (int i = 0; i < 8; i++) {
            if (swe_calc_ut(tjd_ut, planets[i], iflag, xx, serr) >= 0) {
                planet_lons[i+1] = xx[0]; planet_rashis[i+1] = (int)(xx[0] / 30.0);
                process_planet(i+1, xx[0]); 
                if (planets[i] == SE_SUN) sun_lon = xx[0]; if (planets[i] == SE_MOON) moon_lon = xx[0]; 
            }
        }
        swe_calc_ut(tjd_ut, node_calc_type, iflag, xx, serr);
        planet_lons[9] = fmod(xx[0] + 180.0, 360.0); planet_rashis[9] = (int)(planet_lons[9] / 30.0);
        process_planet(9, planet_lons[9]);
        
        // Calculate Jaimini Karakas mathematically
        struct Karaka { int p_idx; double deg; };
        std::vector<Karaka> karakas;
        for (int i = 1; i <= 7; i++) karakas.push_back({i, fmod(planet_lons[i], 30.0)});
        std::sort(karakas.begin(), karakas.end(), [](const Karaka& a, const Karaka& b) { return a.deg > b.deg; });
        atmakaraka_idx = karakas[0].p_idx;
        darakaraka_idx = karakas[6].p_idx;
    }
	
	// 1. This function ONLY populates the Rasi Chart Grid during calculation
    void process_planet(int p_idx, double decimal_degrees) {
        int rashi_index = (int)(decimal_degrees / 30.0);
        rashi_grid[rashi_index] += get_short_planet(p_idx) + " ";
    }

    // 2. This function ONLY prints the Planet Positions Table
    void process_planet_print(int p_idx, double decimal_degrees) {
        int rashi_index = (int)(decimal_degrees / 30.0); double rashi_degrees = decimal_degrees - (rashi_index * 30.0);
        int degrees = (int)rashi_degrees; int minutes = (int)((rashi_degrees - degrees) * 60.0);
        int seconds = (int)round((((rashi_degrees - degrees) * 60.0) - minutes) * 60.0);
        if (seconds >= 60) { seconds -= 60; minutes += 1; } if (minutes >= 60) { minutes -= 60; degrees += 1; }
        if (degrees >= 30) { degrees -= 30; rashi_index = (rashi_index + 1) % 12; }

        int d9_rashi_index = ((int)(decimal_degrees / (10.0 / 3.0))) % 12;
        double nak_size = 360.0 / 27.0; int nak_index = (int)(decimal_degrees / nak_size);
        int pada = (int)((decimal_degrees - (nak_index * nak_size)) / (nak_size / 4.0)) + 1;
        int nak_lord_index = nak_index % 9;
        int natal_mo_nak = (int)(moon_lon / (360.0 / 27.0)); int tara_idx = (nak_index - natal_mo_nak + 27) % 9;
        
        string nak_pada = get_nak_name(nak_index) + " " + to_string(pada);
        int r_lord_idx = 1;
        for (int p = 1; p <= 7; p++) { if (string(p_names_full[p]) == rashi_lords[rashi_index]) r_lord_idx = p; }
        
       if (!json_mode) {
            if (html_mode) {
                if (telugu_mode) {
                    printf("<tr><td>%s</td><td>%02d° %s %02d'%02d\"</td><td>%s</td><td>%s</td><td>%s</td><td>%s</td><td>%s</td></tr>", 
                           get_planet_name(p_idx).c_str(), degrees, get_rashi_name(rashi_index).c_str(), minutes, seconds, 
                           get_rashi_name(d9_rashi_index).c_str(), nak_pada.c_str(), get_tara(tara_idx).c_str(), 
                           get_dasha_lord(nak_lord_index).c_str(), get_planet_name(r_lord_idx).c_str());
                } else {
                    // FIX: Use rashi_names instead of short_rashi to print the full English names
                    printf("<tr><td>%s</td><td>%02d° %s %02d'%02d\"</td><td>%s</td><td>%s</td><td>%s</td><td>%s</td><td>%s</td></tr>", 
                           p_names_full[p_idx], degrees, rashi_names[rashi_index], minutes, seconds, 
                           rashi_names[d9_rashi_index], nak_pada.c_str(), tara_names[tara_idx], 
                           dasha_lords[nak_lord_index], p_names_full[r_lord_idx]);
                }
            } else {
                if (telugu_mode) {
                    printf("%-20s | %02d° %-16s %02d' %02d\" | %-18s | %-35s | %-45s | %-18s | %-18s\n", 
                           get_planet_name(p_idx).c_str(), degrees, get_rashi_name(rashi_index).c_str(), minutes, seconds, 
                           get_rashi_name(d9_rashi_index).c_str(), nak_pada.c_str(), get_tara(tara_idx).c_str(), 
                           get_dasha_lord(nak_lord_index).c_str(), get_planet_name(r_lord_idx).c_str());
                } else {
                    printf("%-15s | %02d° %-10s %02d' %02d\" | %-10s | %-25s | %-30s | %-10s | %-10s\n", 
                           p_names_full[p_idx], degrees, short_rashi[rashi_index], minutes, seconds, 
                           short_rashi[d9_rashi_index], nak_pada.c_str(), tara_names[tara_idx], 
                           dasha_lords[nak_lord_index], p_names_full[r_lord_idx]);
                }
            }
        }
    }	

void draw_south_indian_chart() {
        if (html_mode) {
            auto c = [&](int idx) { return rashi_grid[idx]; };
            string title = telugu_mode ? "రాశి చక్రం" : "RASI CHART";
            string r12 = telugu_mode ? "12 మీనం" : "12 Meen"; string r1 = telugu_mode ? "1 మేషం" : "1 Mesh"; string r2 = telugu_mode ? "2 వృషభం" : "2 Vrish"; string r3 = telugu_mode ? "3 మిథునం" : "3 Mitu";
            string r11 = telugu_mode ? "11 కుంభం" : "11 Kumb"; string r4 = telugu_mode ? "4 కర్కాటకం" : "4 Kark";
            string r10 = telugu_mode ? "10 మకరం" : "10 Maka"; string r5 = telugu_mode ? "5 సింహం" : "5 Simh";
            string r9 = telugu_mode ? "9 ధనుస్సు" : "9 Dhan"; string r8 = telugu_mode ? "8 వృశ్చికం" : "8 Vrishch"; string r7 = telugu_mode ? "7 తుల" : "7 Tula"; string r6 = telugu_mode ? "6 కన్య" : "6 Kany";

            printf("<table class='rasi-table'>");
            printf("<tr><td>%s<span class='p-text'>%s</span></td><td>%s<span class='p-text'>%s</span></td><td>%s<span class='p-text'>%s</span></td><td>%s<span class='p-text'>%s</span></td></tr>", 
                    r12.c_str(), c(11).c_str(), r1.c_str(), c(0).c_str(), r2.c_str(), c(1).c_str(), r3.c_str(), c(2).c_str());
            printf("<tr><td>%s<span class='p-text'>%s</span></td><td colspan='2' rowspan='2' class='rasi-center'>%s</td><td>%s<span class='p-text'>%s</span></td></tr>", 
                    r11.c_str(), c(10).c_str(), title.c_str(), r4.c_str(), c(3).c_str());
            printf("<tr><td>%s<span class='p-text'>%s</span></td><td>%s<span class='p-text'>%s</span></td></tr>", 
                    r10.c_str(), c(9).c_str(), r5.c_str(), c(4).c_str());
            printf("<tr><td>%s<span class='p-text'>%s</span></td><td>%s<span class='p-text'>%s</span></td><td>%s<span class='p-text'>%s</span></td><td>%s<span class='p-text'>%s</span></td></tr>", 
                    r9.c_str(), c(8).c_str(), r8.c_str(), c(7).c_str(), r7.c_str(), c(6).c_str(), r6.c_str(), c(5).c_str());
            printf("</table><br><br>");
        } else {
            string p_abbr[11] = {"As", "Su", "Mo", "Ma", "Me", "Ju", "Ve", "Sa", "Ra", "Ke", "Vx"};
            string ansi_colors[11] = {
                "\033[1;36m", "\033[1;31m", "\033[1;37m", "\033[1;31m", "\033[1;32m", 
                "\033[1;33m", "\033[1;37m", "\033[1;34m", "\033[1;35m", "\033[1;35m", "\033[1;36m"
            };

            int p_counts[12] = {0};
            string r_line1[12], r_line2[12];
            int vis1[12] = {0}, vis2[12] = {0};
            for(int r=0; r<12; r++) { r_line1[r] = ""; r_line2[r] = ""; }

            for(int p=0; p<=10; p++) { 
                int r = planet_rashis[p];
                string en_abbr = telugu_mode ? te_short_p_names[p] : p_abbr[p];
                if(p==0) en_abbr = telugu_mode ? "లగ్న" : "As";
                if(p==10) en_abbr = telugu_mode ? "వర్టె" : "Vx";
                
                string color_abbr = ansi_colors[p] + en_abbr + "\033[0m";
                int vis_len = 0; for(char c : en_abbr) if((c & 0xC0) != 0x80) vis_len++;
                
                if (p_counts[r] < 3) {
                    if (p_counts[r] > 0) { r_line1[r] += " "; vis1[r]++; }
                    r_line1[r] += color_abbr; vis1[r] += vis_len;
                } else {
                    if (p_counts[r] > 3) { r_line2[r] += " "; vis2[r]++; }
                    r_line2[r] += color_abbr; vis2[r] += vis_len;
                }
                p_counts[r]++;
            }

            auto pad_cell = [](string raw, int vis_len) {
                string res = " " + raw; 
                int spaces = 14 - vis_len; 
                if (spaces > 0) res.append(spaces, ' ');
                return res;
            };

            for(int r=0; r<12; r++) {
                r_line1[r] = pad_cell(r_line1[r], vis1[r]);
                r_line2[r] = pad_cell(r_line2[r], vis2[r]);
            }

            auto center_text = [](string s, int width) {
                int vis_len = 0;
                for(char c : s) if((c & 0xC0) != 0x80) vis_len++;
                int pad_l = (width - vis_len) / 2;
                int pad_r = width - vis_len - pad_l;
                if(pad_l < 0) pad_l = 0; if(pad_r < 0) pad_r = 0;
                return string(pad_l, ' ') + s + string(pad_r, ' ');
            };

            string sep = "+---------------+---------------+---------------+---------------+";
            string b = "               "; // 15 spaces

            printf("\n[%s]\n", telugu_mode ? "రాశి చక్రం (D1)" : "RASI CHART (D1)");
            printf("%s\n", sep.c_str());
            printf("|%s|%s|%s|%s|\n", b.c_str(), b.c_str(), b.c_str(), b.c_str());
            printf("|%s|%s|%s|%s|\n", r_line1[11].c_str(), r_line1[0].c_str(), r_line1[1].c_str(), r_line1[2].c_str());
            printf("|%s|%s|%s|%s|\n", r_line2[11].c_str(), r_line2[0].c_str(), r_line2[1].c_str(), r_line2[2].c_str());
            printf("%s\n", sep.c_str());
            printf("|%s|                               |%s|\n", b.c_str(), b.c_str());
            
            string title1 = telugu_mode ? "రాశి చక్రం" : "RASI CHART";
            string title2 = "(D1)";
            printf("|%s|%s|%s|\n", r_line1[10].c_str(), center_text(title1, 31).c_str(), r_line1[3].c_str());
            printf("|%s|%s|%s|\n", r_line2[10].c_str(), center_text(title2, 31).c_str(), r_line2[3].c_str());
            
            printf("+---------------+                               +---------------+\n");
            printf("|%s|                               |%s|\n", b.c_str(), b.c_str());
            printf("|%s|                               |%s|\n", r_line1[9].c_str(), r_line1[4].c_str());
            printf("|%s|                               |%s|\n", r_line2[9].c_str(), r_line2[4].c_str());
            printf("%s\n", sep.c_str());
            printf("|%s|%s|%s|%s|\n", b.c_str(), b.c_str(), b.c_str(), b.c_str());
            printf("|%s|%s|%s|%s|\n", r_line1[8].c_str(), r_line1[7].c_str(), r_line1[6].c_str(), r_line1[5].c_str());
            printf("|%s|%s|%s|%s|\n", r_line2[8].c_str(), r_line2[7].c_str(), r_line2[6].c_str(), r_line2[5].c_str());
            printf("%s\n", sep.c_str());
        }
    }
	// =========================================================================
    // COLLISION SWEEPER (UPGRADED: UNIFIED BUBBLE & "ALL" FEATURE)
    // =========================================================================

    double get_dist(double p1, double p2) {
        double d = abs(p1 - p2);
        if (d > 180.0) d = 360.0 - d;
        return d;
    }

// =========================================================================
    // COLLISION SWEEPER (UPGRADED: VARGA GOCHARA SUPPORT)
    // =========================================================================

    void refine_bubble(int p_idx, double target_lon, double approx_jd, double orb, double &e_in, double &e_peak, double &e_out, int v_num = 1) {
        double step = (1.0 / 1440.0) / v_num; // Scale resolution by Varga multiplier
        double cur = approx_jd;
        int safeguard = 0;
        
        while(get_dist(get_varga_absolute_lon(v_num, get_planet_lon_on_jd(p_idx, cur)), target_lon) <= orb && safeguard++ < 50000) { cur -= step; }
        e_in = cur + step;
        
        cur = approx_jd; safeguard = 0;
        while(get_dist(get_varga_absolute_lon(v_num, get_planet_lon_on_jd(p_idx, cur)), target_lon) <= orb && safeguard++ < 50000) { cur += step; }
        e_out = cur - step;
        
        e_peak = e_in;
        double min_d = 999.0;
        for (double d = e_in; d <= e_out; d += step) {
            double dist = get_dist(get_varga_absolute_lon(v_num, get_planet_lon_on_jd(p_idx, d)), target_lon);
            if (dist < min_d) { min_d = dist; e_peak = d; }
        }
    }

    void sweep_collisions(int p_idx, double start_jd, double end_jd, int v_num = 1) {
        double target_lon = get_varga_absolute_lon(v_num, planet_lons[p_idx]);
        int natal_rashi = (int)(target_lon / 30.0); // Sign Gatekeeper
        const double orb = 2.0;
        
        string varga_prefix = (v_num == 1) ? "D1" : "D" + to_string(v_num);
        
        printf("\n=== %s TRANSIT COLLISION SWEEP: %s (Sign: %s) ===\n", varga_prefix.c_str(), p_names_full[p_idx], rashi_names[natal_rashi]);
        printf("Target Natal Degree: %s\n", format_dms(target_lon).c_str());
        
        if (p_idx == 0) {
            printf("Search Window: %s to %s\n", jd_to_string(start_jd).c_str(), jd_to_string(end_jd).c_str());
        }
        printf("-----------------------------------------------------------------------------------------------------------------\n");

        double step = (4.0 / 24.0) / v_num; 
        if (p_idx == 0) step = (5.0 / 1440.0) / v_num; 
        else if (p_idx == 2) step = (1.0 / 24.0) / v_num; 
        
        int hit_count = 0;
        double scan_start = start_jd - (30.0 / v_num);
        double scan_end = end_jd + (30.0 / v_num);
        if (p_idx == 0) { scan_start = start_jd - (1.0 / v_num); scan_end = end_jd + (1.0 / v_num); }
        if (p_idx == 2) { scan_start = start_jd - (5.0 / v_num); scan_end = end_jd + (5.0 / v_num); }

        for (double jd = scan_start; jd <= scan_end; jd += step) {
            double trans_lon = get_varga_absolute_lon(v_num, get_planet_lon_on_jd(p_idx, jd));
            int trans_rashi = (int)(trans_lon / 30.0); 
            
            if (trans_rashi != natal_rashi) continue; 
            
            double dist = get_dist(trans_lon, target_lon);

            if (dist <= orb) {
                double e_in, e_peak, e_out;
                refine_bubble(p_idx, target_lon, jd, orb, e_in, e_peak, e_out, v_num);

                if (e_peak >= start_jd && e_peak <= end_jd) {
                    printf("Hit %d:  ENTER => %-20s | EXACT PEAK => %-20s | EXIT => %-20s\n", 
                           ++hit_count, jd_to_string(e_in).c_str(), jd_to_string(e_peak).c_str(), jd_to_string(e_out).c_str());
                }
                jd = e_out; 
            }
        }

        if (hit_count == 0) {
            printf("No exact peak collisions occurred within the requested timeframe.\n");
            printf("Scanning to find the True Past and Future peaks...\n\n");
            
            double search_limit = (30.0 * 365.25) / v_num;
            if (p_idx == 0) search_limit = 2.0 / v_num;
            if (p_idx == 2) search_limit = 40.0 / v_num;
            
            double search_jd = start_jd; bool found_past = false;
            while (search_jd >= start_jd - search_limit) { 
                search_jd -= step; 
                double trans_lon = get_varga_absolute_lon(v_num, get_planet_lon_on_jd(p_idx, search_jd));
                if ((int)(trans_lon / 30.0) == natal_rashi && get_dist(trans_lon, target_lon) <= orb) {
                    double e_in, e_peak, e_out;
                    refine_bubble(p_idx, target_lon, search_jd, orb, e_in, e_peak, e_out, v_num);
                    printf("Closest Past Hit   : ENTER => %-20s | EXACT PEAK => %-20s | EXIT => %-20s\n", 
                           jd_to_string(e_in).c_str(), jd_to_string(e_peak).c_str(), jd_to_string(e_out).c_str());
                    found_past = true; break;
                }
            }
            if (!found_past) printf("No past hit found within limit.\n");

            search_jd = end_jd; bool found_future = false;
            while (search_jd <= end_jd + search_limit) { 
                search_jd += step;
                double trans_lon = get_varga_absolute_lon(v_num, get_planet_lon_on_jd(p_idx, search_jd));
                if ((int)(trans_lon / 30.0) == natal_rashi && get_dist(trans_lon, target_lon) <= orb) {
                    double e_in, e_peak, e_out;
                    refine_bubble(p_idx, target_lon, search_jd, orb, e_in, e_peak, e_out, v_num);
                    printf("Closest Future Hit : ENTER => %-20s | EXACT PEAK => %-20s | EXIT => %-20s\n", 
                           jd_to_string(e_in).c_str(), jd_to_string(e_peak).c_str(), jd_to_string(e_out).c_str());
                    found_future = true; break;
                }
            }
        }
        printf("-----------------------------------------------------------------------------------------------------------------\n");
    }

void calculate_collisions(string p_name, int t_year, int t_month, int t_day, bool is_year_only, bool is_month_only, int v_num = 1) {
        string p_lower = p_name;
        transform(p_lower.begin(), p_lower.end(), p_lower.begin(), ::tolower);
        
        vector<int> targets;
        if (p_lower == "all") {
            int start_idx = (is_year_only || is_month_only) ? 1 : 0;
            for (int i = start_idx; i <= 9; i++) targets.push_back(i);
        } else {
            int p_idx = -1;
            if (p_lower == "lagna" || p_lower == "ascendant" || p_lower == "asc") p_idx = 0;
            else if (p_lower == "surya" || p_lower == "sun" || p_lower == "ravi") p_idx = 1;
            else if (p_lower == "chandra" || p_lower == "moon") p_idx = 2;
            else if (p_lower == "mangal" || p_lower == "mars" || p_lower == "kuja") p_idx = 3;
            else if (p_lower == "budha" || p_lower == "mercury") p_idx = 4;
            else if (p_lower == "guru" || p_lower == "jupiter" || p_lower == "brihaspati") p_idx = 5;
            else if (p_lower == "shukra" || p_lower == "venus" || p_lower == "sukra") p_idx = 6;
            else if (p_lower == "shani" || p_lower == "saturn") p_idx = 7;
            else if (p_lower == "rahu") p_idx = 8;
            else if (p_lower == "ketu") p_idx = 9;
            
            if (p_idx == -1) { printf("Error: Planet '%s' not recognized.\n", p_name.c_str()); return; }
            
            // --- LAGNA SAFETY GUARDRAIL FOR COLLISION TOOL ---
            if (p_idx == 0 && (is_year_only || is_month_only)) {
                printf("\nError: Scanning Transit Lagna requires an exact Year, Month, and Day (e.g., 'collision lagna 2026 9 8').\n");
                printf("Scanning Lagna over an entire month or year causes severe console data overload.\n");
                return;
            }
            targets.push_back(p_idx);
        }

        double start_jd, end_jd;
        if (is_year_only) {
            start_jd = swe_julday(t_year, 1, 1, 0.0 - location.tz_offset, SE_GREG_CAL);
            end_jd = swe_julday(t_year+1, 1, 1, 0.0 - location.tz_offset, SE_GREG_CAL);
        } else if (is_month_only) {
            start_jd = swe_julday(t_year, t_month, 1, 0.0 - location.tz_offset, SE_GREG_CAL);
            int next_m = t_month == 12 ? 1 : t_month + 1;
            int next_y = t_month == 12 ? t_year + 1 : t_year;
            end_jd = swe_julday(next_y, next_m, 1, 0.0 - location.tz_offset, SE_GREG_CAL);
        } else {
            start_jd = swe_julday(t_year, t_month, t_day, 0.0 - location.tz_offset, SE_GREG_CAL);
            end_jd = start_jd + 1.0;
        }

        if (p_lower == "all") {
            string varga_prefix = (v_num == 1) ? "D1" : "D" + to_string(v_num);
            printf("\n=== GLOBAL COLLISION SWEEP [%s] ===\n", varga_prefix.c_str());
            printf("Search Window: %s to %s\n", jd_to_string(start_jd).c_str(), jd_to_string(end_jd).c_str());
        }

        for (int p_idx : targets) {
            sweep_collisions(p_idx, start_jd, end_jd, v_num);
        }
    }
	
void scan_planetary_collisions(string target_planet, int start_year, int start_month, int start_day, int v_num = 1) {
        vector<int> t_targets;
        string p_lower = target_planet;
        transform(p_lower.begin(), p_lower.end(), p_lower.begin(), ::tolower);
        
        if (p_lower == "all" || p_lower == "") {
            for (int i = 1; i <= 9; i++) t_targets.push_back(i);
        } else {
            int p_idx = -1;
            if (p_lower == "lagna" || p_lower == "ascendant" || p_lower == "asc") p_idx = 0;
            else if (p_lower == "surya" || p_lower == "sun" || p_lower == "ravi") p_idx = 1;
            else if (p_lower == "chandra" || p_lower == "moon") p_idx = 2;
            else if (p_lower == "mangal" || p_lower == "mars" || p_lower == "kuja") p_idx = 3;
            else if (p_lower == "budha" || p_lower == "mercury") p_idx = 4;
            else if (p_lower == "guru" || p_lower == "jupiter" || p_lower == "brihaspati") p_idx = 5;
            else if (p_lower == "shukra" || p_lower == "venus" || p_lower == "sukra") p_idx = 6;
            else if (p_lower == "shani" || p_lower == "saturn") p_idx = 7;
            else if (p_lower == "rahu") p_idx = 8;
            else if (p_lower == "ketu") p_idx = 9;
            
            if (p_idx == -1) { printf("Error: Planet '%s' not recognized.\n", target_planet.c_str()); return; }
            
            // --- LAGNA SAFETY GUARDRAIL ---
            if (p_idx == 0 && (start_month == 0 || start_day == 0)) {
                printf("\nError: Scanning Transit Lagna requires an exact Year, Month, and Day (e.g., 'all lagna 2026 9 8').\n");
                printf("Scanning Lagna over an entire month or year causes severe console data overload.\n");
                return;
            }
            
            t_targets.push_back(p_idx);
        }

        double start_jd, end_jd;
        string scope_desc;
        
        if (start_year > 0 && start_month > 0 && start_day > 0) {
            start_jd = swe_julday(start_year, start_month, start_day, 0.0 - location.tz_offset, SE_GREG_CAL);
            end_jd = start_jd + 1.0; 
            char buf[64]; sprintf(buf, "%02d/%02d/%04d", start_day, start_month, start_year);
            scope_desc = "Exact Day: " + string(buf);
        } 
        else if (start_year > 0 && start_month > 0) {
            start_jd = swe_julday(start_year, start_month, 1, 0.0 - location.tz_offset, SE_GREG_CAL);
            int next_m = (start_month == 12) ? 1 : start_month + 1;
            int next_y = (start_month == 12) ? start_year + 1 : start_year;
            end_jd = swe_julday(next_y, next_m, 1, 0.0 - location.tz_offset, SE_GREG_CAL);
            char buf[64]; sprintf(buf, "%02d/%04d", start_month, start_year);
            scope_desc = "Month: " + string(buf);
        } 
        else {
            int y = (start_year > 0) ? start_year : 2026;
            start_jd = swe_julday(y, 1, 1, 0.0 - location.tz_offset, SE_GREG_CAL);
            end_jd = swe_julday(y + 1, 1, 1, 0.0 - location.tz_offset, SE_GREG_CAL);
            scope_desc = "Year: " + to_string(y);
        }

        string varga_prefix = (v_num == 1) ? "D1" : "D" + to_string(v_num);
        printf("\n=== GLOBAL PRECISION %s TRANSIT SCANNER (YUTI & VEDIC DRISHTI) ===\n", varga_prefix.c_str());
        printf("Scope: %s | Target: %s\n", scope_desc.c_str(), (p_lower == "all" || p_lower == "") ? "All Planets" : (t_targets[0] == 0 ? "Lagna" : p_names_full[t_targets[0]]));
        printf("%-10s | %-14s | %-14s | %-20s | %-20s | %-20s | %-35s\n", 
               "Transit", "Natal", "Aspect Type", "Enter Time", "Peak Time", "Exit Time", "Status & Reason");
        printf("--------------------------------------------------------------------------------------------------------------------------------------------------------------------------\n");
        const double orb = 2.0;
        struct AspectTarget { double lon; string name; };

        for (int t : t_targets) {
            for (int n = 0; n <= 9; n++) {
                
                vector<AspectTarget> targets;
                double n_lon = get_varga_absolute_lon(v_num, planet_lons[n]);
                
                targets.push_back({n_lon, "1st (Yuti)"});
                targets.push_back({fmod(n_lon + 180.0, 360.0), "7th Aspect"});
                
                if (t == 3) { 
                    targets.push_back({fmod(n_lon + 270.0, 360.0), "4th Aspect"}); 
                    targets.push_back({fmod(n_lon + 150.0, 360.0), "8th Aspect"}); 
                }
                else if (t == 5) { 
                    targets.push_back({fmod(n_lon + 240.0, 360.0), "5th Aspect"}); 
                    targets.push_back({fmod(n_lon + 120.0, 360.0), "9th Aspect"}); 
                }
                else if (t == 7) { 
                    targets.push_back({fmod(n_lon + 300.0, 360.0), "3rd Aspect"}); 
                    targets.push_back({fmod(n_lon + 90.0, 360.0),  "10th Aspect"}); 
                }
                else if (t == 8 || t == 9) { 
                    targets.push_back({fmod(n_lon + 240.0, 360.0), "5th Aspect"});
                    targets.push_back({fmod(n_lon + 120.0, 360.0), "9th Aspect"});
                }

                for (const auto& tgt : targets) {
                    int target_rashi = (int)(tgt.lon / 30.0);
                    
                    // --- DYNAMIC STEP SIZE ---
                    double step = ((t == 2) ? 1.0 / 24.0 : 4.0 / 24.0) / v_num; 
                    if (t == 0) step = (5.0 / 1440.0) / v_num; // Lagna uses 5-minute search steps
                    
                    for (double jd = start_jd; jd < end_jd; jd += step) {
                        
                        double trans_lon = get_varga_absolute_lon(v_num, get_planet_lon_on_jd(t, jd));
                        if ((int)(trans_lon / 30.0) != target_rashi) continue; 
                        
                        double dist = std::abs(fmod(trans_lon, 30.0) - fmod(tgt.lon, 30.0));
                        
                        if (dist <= orb) {
                            double e_in, e_peak, e_out;
                            refine_bubble(t, tgt.lon, jd, orb, e_in, e_peak, e_out, v_num);

                            string impact = "";
                            if (n == 0) {
                                bool t_is_malefic = (t == 1 || t == 3 || t == 7 || t == 8 || t == 9);
                                string reason = "[Lagna / Core Physical Body Hit]";
                                impact = (t_is_malefic ? "DANGER " : "OPPORTUNITY ") + reason;
                            } else {
                                string severity = (natal_scores[n] <= -5) ? "High Malefic" : 
                                                  (natal_scores[n] < 0)   ? "Malefic" : 
                                                  (natal_scores[n] >= 5)  ? "High Benefic" : "Neutral/Benefic";
                                
                                string reason = "[Score: " + to_string(natal_scores[n]) + ", " + severity + "]";
                                impact = (natal_scores[n] < 0) ? "DANGER " + reason : "OPPORTUNITY " + reason;
                            }
                            
                            string natal_name = (n == 0) ? "Lagna" : string(p_names_full[n]);
                            if (n >= 1 && n <= 7) {
                                string lordships = "";
                                int v_lagna = get_varga(v_num, planet_lons[0]); 
                                
                                for (int h = 1; h <= 12; h++) {
                                    int rashi_of_house = (v_lagna + h - 1) % 12; 
                                    if (string(rashi_lords[rashi_of_house]) == string(p_names_full[n])) {
                                        if (!lordships.empty()) lordships += ",";
                                        lordships += to_string(h);
                                    }
                                }
                                if (!lordships.empty()) natal_name += " (L" + lordships + ")";
                            }
                            
                            string t_print_name = (t == 0) ? "Lagna" : string(p_names_full[t]);
                            
                            printf("%-10s | %-14s | %-14s | %-20s | %-20s | %-20s | %-35s\n", 
                                   t_print_name.c_str(), natal_name.c_str(), tgt.name.c_str(),
                                   jd_to_string(e_in).c_str(), jd_to_string(e_peak).c_str(), 
                                   jd_to_string(e_out).c_str(), impact.c_str());
                            
                            if (e_out > jd) jd = e_out; 
                        }
                    }
                }
            }
        }
        printf("--------------------------------------------------------------------------------------------------------------------------------------------------------------------------\n");
    }
	
void scan_rasi_tulya_varga_collisions(string target_planet, int start_year, int start_month, int start_day, int v_num) {
        if (v_num == 1) return; // D1 to D1 is already handled by the primary scanner
        
        vector<int> t_targets;
        string p_lower = target_planet;
        transform(p_lower.begin(), p_lower.end(), p_lower.begin(), ::tolower);
        
        if (p_lower == "all" || p_lower == "") {
            for (int i = 1; i <= 9; i++) t_targets.push_back(i);
        } else {
            int p_idx = -1;
            if (p_lower == "lagna" || p_lower == "ascendant" || p_lower == "asc") p_idx = 0;
            else if (p_lower == "surya" || p_lower == "sun" || p_lower == "ravi") p_idx = 1;
            else if (p_lower == "chandra" || p_lower == "moon") p_idx = 2;
            else if (p_lower == "mangal" || p_lower == "mars" || p_lower == "kuja") p_idx = 3;
            else if (p_lower == "budha" || p_lower == "mercury") p_idx = 4;
            else if (p_lower == "guru" || p_lower == "jupiter" || p_lower == "brihaspati") p_idx = 5;
            else if (p_lower == "shukra" || p_lower == "venus" || p_lower == "sukra") p_idx = 6;
            else if (p_lower == "shani" || p_lower == "saturn") p_idx = 7;
            else if (p_lower == "rahu") p_idx = 8;
            else if (p_lower == "ketu") p_idx = 9;
            
            if (p_idx == -1) { printf("Error: Planet '%s' not recognized.\n", target_planet.c_str()); return; }
            
            // --- LAGNA SAFETY GUARDRAIL ---
            if (p_idx == 0 && (start_month == 0 || start_day == 0)) {
                printf("\nError: Scanning Rasi Tulya Lagna requires an exact Year, Month, and Day (e.g., 'all lagna 2026 9 8').\n");
                return;
            }
            
            t_targets.push_back(p_idx);
        }

        double start_jd, end_jd;
        string scope_desc;
        
        if (start_year > 0 && start_month > 0 && start_day > 0) {
            start_jd = swe_julday(start_year, start_month, start_day, 0.0 - location.tz_offset, SE_GREG_CAL);
            end_jd = start_jd + 1.0; 
            char buf[64]; sprintf(buf, "%02d/%02d/%04d", start_day, start_month, start_year);
            scope_desc = "Exact Day: " + string(buf);
        } 
        else if (start_year > 0 && start_month > 0) {
            start_jd = swe_julday(start_year, start_month, 1, 0.0 - location.tz_offset, SE_GREG_CAL);
            int next_m = (start_month == 12) ? 1 : start_month + 1;
            int next_y = (start_month == 12) ? start_year + 1 : start_year;
            end_jd = swe_julday(next_y, next_m, 1, 0.0 - location.tz_offset, SE_GREG_CAL);
            char buf[64]; sprintf(buf, "%02d/%04d", start_month, start_year);
            scope_desc = "Month: " + string(buf);
        } 
        else {
            int y = (start_year > 0) ? start_year : 2026;
            start_jd = swe_julday(y, 1, 1, 0.0 - location.tz_offset, SE_GREG_CAL);
            end_jd = swe_julday(y + 1, 1, 1, 0.0 - location.tz_offset, SE_GREG_CAL);
            scope_desc = "Year: " + to_string(y);
        }

        string varga_name = "D" + to_string(v_num);
        printf("\n=== RASI TULYA %s SCANNER (PHYSICAL D1 TRANSITS OVER NATAL %s) ===\n", varga_name.c_str(), varga_name.c_str());
        printf("Scope: %s | Target: %s\n", scope_desc.c_str(), (p_lower == "all" || p_lower == "") ? "All Planets" : (t_targets[0] == 0 ? "Lagna" : p_names_full[t_targets[0]]));
        printf("%-10s | %-14s | %-14s | %-20s | %-20s | %-20s | %-35s\n", 
               "Transit D1", ("Natal " + varga_name).c_str(), "Aspect Type", "Enter Time", "Peak Time", "Exit Time", "Status & Reason");
        printf("--------------------------------------------------------------------------------------------------------------------------------------------------------------------------\n");

        const double orb = 2.0;
        struct AspectTarget { double lon; string name; };

        for (int t : t_targets) {
            for (int n = 0; n <= 9; n++) {
                
                vector<AspectTarget> targets;
                double n_lon = get_varga_absolute_lon(v_num, planet_lons[n]);
                
                targets.push_back({n_lon, "1st (Yuti)"});
                targets.push_back({fmod(n_lon + 180.0, 360.0), "7th Aspect"});
                
                if (t == 3) { 
                    targets.push_back({fmod(n_lon + 270.0, 360.0), "4th Aspect"}); 
                    targets.push_back({fmod(n_lon + 150.0, 360.0), "8th Aspect"}); 
                }
                else if (t == 5) { 
                    targets.push_back({fmod(n_lon + 240.0, 360.0), "5th Aspect"}); 
                    targets.push_back({fmod(n_lon + 120.0, 360.0), "9th Aspect"}); 
                }
                else if (t == 7) { 
                    targets.push_back({fmod(n_lon + 300.0, 360.0), "3rd Aspect"}); 
                    targets.push_back({fmod(n_lon + 90.0, 360.0),  "10th Aspect"}); 
                }
                else if (t == 8 || t == 9) { 
                    targets.push_back({fmod(n_lon + 240.0, 360.0), "5th Aspect"});
                    targets.push_back({fmod(n_lon + 120.0, 360.0), "9th Aspect"});
                }

                for (const auto& tgt : targets) {
                    int target_rashi = (int)(tgt.lon / 30.0);
                    
                    // --- DYNAMIC STEP SIZE ---
                    double step = (t == 2) ? 1.0 / 24.0 : 4.0 / 24.0; 
                    if (t == 0) step = 5.0 / 1440.0; // Lagna uses 5-minute search steps
                    
                    for (double jd = start_jd; jd < end_jd; jd += step) {
                        
                        double trans_lon = get_varga_absolute_lon(1, get_planet_lon_on_jd(t, jd));
                        if ((int)(trans_lon / 30.0) != target_rashi) continue; 
                        
                        double dist = std::abs(fmod(trans_lon, 30.0) - fmod(tgt.lon, 30.0));
                        
                        if (dist <= orb) {
                            double e_in, e_peak, e_out;
                            refine_bubble(t, tgt.lon, jd, orb, e_in, e_peak, e_out, 1);

                            string impact = "";
                            if (n == 0) {
                                bool t_is_malefic = (t == 1 || t == 3 || t == 7 || t == 8 || t == 9);
                                string reason = "[Lagna / Core Matrix Hit]";
                                impact = (t_is_malefic ? "DANGER " : "OPPORTUNITY ") + reason;
                            } else {
                                string severity = (natal_scores[n] <= -5) ? "High Malefic" : 
                                                  (natal_scores[n] < 0)   ? "Malefic" : 
                                                  (natal_scores[n] >= 5)  ? "High Benefic" : "Neutral/Benefic";
                                
                                string reason = "[Score: " + to_string(natal_scores[n]) + ", " + severity + "]";
                                impact = (natal_scores[n] < 0) ? "DANGER " + reason : "OPPORTUNITY " + reason;
                            }
                            
                            string natal_name = (n == 0) ? "Lagna" : string(p_names_full[n]);
                            if (n >= 1 && n <= 7) {
                                string lordships = "";
                                int v_lagna = get_varga(v_num, planet_lons[0]); 
                                
                                for (int h = 1; h <= 12; h++) {
                                    int rashi_of_house = (v_lagna + h - 1) % 12; 
                                    if (string(rashi_lords[rashi_of_house]) == string(p_names_full[n])) {
                                        if (!lordships.empty()) lordships += ",";
                                        lordships += to_string(h);
                                    }
                                }
                                if (!lordships.empty()) natal_name += " (L" + lordships + ")";
                            }
                            
                            string t_print_name = (t == 0) ? "Lagna" : string(p_names_full[t]);

                            printf("%-10s | %-14s | %-14s | %-20s | %-20s | %-20s | %-35s\n", 
                                   t_print_name.c_str(), natal_name.c_str(), tgt.name.c_str(),
                                   jd_to_string(e_in).c_str(), jd_to_string(e_peak).c_str(), 
                                   jd_to_string(e_out).c_str(), impact.c_str());
                            
                            if (e_out > jd) jd = e_out; 
                        }
                    }
                }
            }
        }
        printf("--------------------------------------------------------------------------------------------------------------------------------------------------------------------------\n");
    }

void run_alert_scanner(int start_year, int end_year) {
        if (json_mode) return;

        if (html_mode) {
            printf("<h2 style='margin-top: 20px; margin-bottom: 10px; color: #e74c3c; border-bottom: 1px solid var(--border); padding-bottom: 5px;'>%s</h2>", 
                   telugu_mode ? "రెడ్ అలర్ట్ (ప్రమాద/నష్ట సూచిక స్కానర్)" : "RED ALERT (Danger & Loss Detonator Scanner)");
        } else {
            printf("\n=================================================================================================================================\n");
            printf("=== ADVANCED 'RED ALERT' KARMIC DETONATOR SCANNER (STRICT MODE) ===\n");
            printf("=================================================================================================================================\n");
        }

        int asc_rashi = planet_rashis[0];
        int h6_rashi = (asc_rashi + 5) % 12;
        int h8_rashi = (asc_rashi + 7) % 12;

        // Find Critical Dusthana Lords (6th and 8th)
        int l6_idx = 1, l8_idx = 1;
        for(int x=1; x<=7; x++) {
            if (string(rashi_lords[h6_rashi]) == p_names_full[x]) l6_idx = x;
            if (string(rashi_lords[h8_rashi]) == p_names_full[x]) l8_idx = x;
        }

        double yogi_point = fmod((sun_lon + moon_lon + (280.0 / 3.0)), 360.0);
        double avayogi_point = fmod((yogi_point + (560.0 / 3.0)), 360.0);
        double avayogi_ni_point = fmod((yogi_point + 80.0), 360.0);

        int av_nak_lord = ((int)(avayogi_point / (360.0 / 27.0))) % 9;
        int ni_av_nak_lord = ((int)(avayogi_ni_point / (360.0 / 27.0))) % 9;

        if (html_mode) {
            printf("<div style='background: #311b1b; padding: 15px; border-radius: 6px; border-left: 4px solid #e74c3c; margin-bottom: 20px;'>");
            printf("<p style='margin: 0 0 5px 0; color: #ccc;'><b>%s</b> %s (6H), %s (8H)</p>", telugu_mode?"ప్రమాద స్థానాలు (దుస్థానాలు):":"Dusthana Zones:", rashi_names[h6_rashi], rashi_names[h8_rashi]);
            printf("<p style='margin: 0; color: #ccc;'><b>%s</b> %s</p>", telugu_mode?"ఫిల్టర్ చేయబడింది:":"Filter:", telugu_mode?"కేవలం తీవ్రమైన ప్రమాద సమయాలు మాత్రమే చూపించబడ్డాయి.":"Showing ONLY Highly Critical physical detonators.");
            printf("</div>\n");
            
            printf("<table class='data-table'><tr><th>%s</th><th>%s</th><th>%s</th><th>%s</th></tr>\n", 
                   telugu_mode?"తేదీ & సమయం":"Date & Time", telugu_mode?"ప్రమాద రకం":"Trigger Type", telugu_mode?"జ్యోతిష సంఘటన":"Astrological Event", telugu_mode?"ప్రభావం":"Archetypal Effect");
        } else {
            printf("Target Variables:\n");
            printf(" - Dusthana Zones    : %s (6th House) & %s (8th House)\n", rashi_names[h6_rashi], rashi_names[h8_rashi]);
            printf(" - Filter Level      : STRICT (Showing ONLY Critical Physical Triggers)\n");
            printf("---------------------------------------------------------------------------------------------------------------------------------\n");
            printf("%-20s | %-16s | %-40s | %-45s\n", "Date & Time", "Trigger Type", "Astrological Event", "Archetypal Effect");
            printf("---------------------------------------------------------------------------------------------------------------------------------\n");
        }

        double start_jd = swe_julday(start_year, 1, 1, 0.0 - location.tz_offset, SE_GREG_CAL);
        double end_jd = swe_julday(end_year, 12, 31, 0.0 - location.tz_offset, SE_GREG_CAL);

        struct AlertEvent { double jd; string type; string event; string effect; };
        vector<AlertEvent> alerts;

        double pada_size = 360.0 / 108.0;
        int prev_padas[10] = {-1,-1,-1,-1,-1,-1,-1,-1,-1,-1};
        int prev_naks[10] = {-1,-1,-1,-1,-1,-1,-1,-1,-1,-1};
        int planets_se[] = {0, SE_SUN, SE_MOON, SE_MARS, SE_MERCURY, SE_JUPITER, SE_VENUS, SE_SATURN, node_calc_type, node_calc_type};
        map<string, double> last_trigger;

        for (double jd = start_jd; jd <= end_jd; jd += 1.0) {
            double xx[10][6]; char serr[256];
            for(int i=1; i<=9; i++) {
                swe_calc_ut(jd, planets_se[i], iflag, xx[i], serr);
                if (i == 9) xx[i][0] = fmod(xx[i][0] + 180.0, 360.0);
            }

            if (jd == start_jd) {
                for(int i=1; i<=9; i++) {
                    prev_padas[i] = (int)(xx[i][0] / pada_size);
                    prev_naks[i] = (int)(xx[i][0] / (360.0 / 27.0));
                }
                continue;
            }

            for (int p=1; p<=9; p++) {
                int curr_pada = (int)(xx[p][0] / pada_size);
                int rashi = (int)(xx[p][0] / 30.0);
                int curr_nak = (int)(xx[p][0] / (360.0 / 27.0));
                
                // 1. PADA SANDHI (Nakshatra borders) inside Dusthanas - STRICTLY CRITICAL ONLY
                if (curr_pada != prev_padas[p]) {
                    if (rashi == h6_rashi || rashi == h8_rashi) {
                        int pada_num = (curr_pada % 4) + 1;
                        
                        string effect = "";
                        if (curr_nak == 26 && pada_num == 1) effect = "CRITICAL: REVATI ENTRY (6H Border Crossing) [72-Hour Danger Window]";
                        else if (curr_nak == 26 && pada_num == 4) effect = "CRITICAL: REVATI END-TRANSIT (High Destruction Risk) [72-Hour Danger Window]";
                        else if (curr_nak == 25 && pada_num == 4) effect = "CRITICAL: UTTARA BHADRA END-TRANSIT (Breakages/Accidents) [72-Hour Danger Window]";
                        else if (curr_nak == 3 && pada_num == 1) effect = "CRITICAL: ROHINI ENTRY (8H Border Crossing) [72-Hour Danger Window]";
                        else if (curr_nak == 3 && pada_num == 4) effect = "CRITICAL: ROHINI END-TRANSIT (Sudden Shocks) [72-Hour Danger Window]";
                        
                        if (effect.find("CRITICAL") != string::npos) {
                            double t_low = jd - 1.0, t_high = jd;
                            for (int iter=0; iter<15; iter++) {
                                double t_mid = (t_low + t_high) / 2.0;
                                double m_xx[6]; swe_calc_ut(t_mid, planets_se[p], iflag, m_xx, serr);
                                double m_lon = (p==9) ? fmod(m_xx[0]+180.0, 360.0) : m_xx[0];
                                if ((int)(m_lon / pada_size) == prev_padas[p]) t_low = t_mid; else t_high = t_mid;
                            }
                            double exact_jd = (t_low + t_high) / 2.0;
                            
                            char buf[128];
                            snprintf(buf, sizeof(buf), "%s enters %s Pada %d (H%d)", p_names_full[p], nak_names[curr_nak], pada_num, (rashi==h6_rashi?6:8));
                            
                            alerts.push_back({exact_jd, "PADA SANDHI", string(buf), effect});
                        }
                    }
                }
                prev_padas[p] = curr_pada;

                // 2. DUSTHANA LORDS SHIFTING NAKSHATRAS (The Missing Trigger)
                if (curr_nak != prev_naks[p]) {
                    if (p == l6_idx || p == l8_idx) {
                        double t_low = jd - 1.0, t_high = jd;
                        for (int iter=0; iter<15; iter++) {
                            double t_mid = (t_low + t_high) / 2.0;
                            double m_xx[6]; swe_calc_ut(t_mid, planets_se[p], iflag, m_xx, serr);
                            double m_lon = (p==9) ? fmod(m_xx[0]+180.0, 360.0) : m_xx[0];
                            if ((int)(m_lon / (360.0 / 27.0)) == prev_naks[p]) t_low = t_mid; else t_high = t_mid;
                        }
                        double exact_jd = (t_low + t_high) / 2.0;
                        
                        char buf[128];
                        snprintf(buf, sizeof(buf), "%s (L%d) enters %s", p_names_full[p], (p==l6_idx?6:8), nak_names[curr_nak]);
                        
                        string effect = "CRITICAL: Carrier of Destruction Shifts Energy Phase";
                        
                        if (p != 2 || (curr_nak == 26 || curr_nak == 25 || curr_nak == 3)) {
                            alerts.push_back({exact_jd, "LORD SANDHI", string(buf), effect});
                        }
                    }
                }
                prev_naks[p] = curr_nak;

                // 3. EXACT NATAL HITS (Transiting Planet hitting Natal Planet)
                int targets[] = {0, 2, l6_idx, l8_idx}; // Lagna, Moon, 6th Lord, 8th Lord
                
                for (int np : targets) {
                    double dist_val = std::abs(xx[p][0] - planet_lons[np]);
                    if (dist_val > 180.0) dist_val = 360.0 - dist_val;
                    
                    bool is_slow = (p==5 || p==7 || p==8 || p==9);
                    double target_orb = is_slow ? 2.0 : 0.5; // 2° for Slow (The Shadow Touch)

                    if (dist_val <= target_orb) {
                        string key = to_string(p) + "_hits_natal_" + to_string(np);
                        
                        // ADAPTIVE COOLDOWN FOR ALERT SCANNER
                        double cooldown = 30.0;
                        if (p == 2) cooldown = 2.0;
                        else if (p == 1 || p == 3 || p == 4 || p == 6) cooldown = 15.0;

                        if (last_trigger.find(key) == last_trigger.end() || (jd - last_trigger[key]) > cooldown) {
                            
                            double e_in, e_peak, e_out;
                            refine_bubble(p, planet_lons[np], jd, target_orb, e_in, e_peak, e_out, 1);
                            
                            string n_name = (np == 0) ? "Lagna" : string(p_names_full[np]);
                            string eff = "CRITICAL: Triggering Body/Mind/Accident Lord [Danger Zone Begins]";
                            
                            // Log the exact day it BREACHES the 2-degree orb (The Shadow Touch)
                            if (is_slow && e_in >= start_jd && e_in <= end_jd) {
                                char buf[128];
                                snprintf(buf, sizeof(buf), "%s breaches 2° Orb of Natal %s", p_names_full[p], n_name.c_str());
                                alerts.push_back({e_in, "ORB BREACH (2°)", string(buf), eff});
                            }
                            
                            // Log the exact 0-degree peak
                            if (e_peak >= start_jd && e_peak <= end_jd) {
                                char buf[128];
                                snprintf(buf, sizeof(buf), "%s exactly conjuncts Natal %s", p_names_full[p], n_name.c_str());
                                alerts.push_back({e_peak, "NATAL PEAK (0°)", string(buf), "CRITICAL: Maximum Karmic Pressure / Physical Shift"});
                            }
                            
                            last_trigger[key] = e_out; // Prevent re-triggering until it leaves the orb
                        }
                    }
                }
            }

            // 4. FAST PLANET HITTING SLOW PLANET IN 6H/8H (Transit-Transit Detonation)
            int slow_planets[] = {5, 7, 8, 9}; 
            int fast_planets[] = {1, 3, 4}; 
            for (int slow : slow_planets) {
                int s_rashi = (int)(xx[slow][0] / 30.0);
                if (s_rashi == h6_rashi || s_rashi == h8_rashi) {
                    for (int fast : fast_planets) {
                        double dist = std::abs(xx[fast][0] - xx[slow][0]);
                        if (dist > 180.0) dist = 360.0 - dist;
                        
                        if (dist < 1.0) { // Tight 1-degree cross
                            double prev_dist = std::abs(get_planet_lon_on_jd(fast, jd-1.0) - get_planet_lon_on_jd(slow, jd-1.0));
                            if (prev_dist > 180.0) prev_dist = 360.0 - prev_dist;
                            double next_dist = std::abs(get_planet_lon_on_jd(fast, jd+1.0) - get_planet_lon_on_jd(slow, jd+1.0));
                            if (next_dist > 180.0) next_dist = 360.0 - next_dist;
                            
                            if (dist <= prev_dist && dist <= next_dist) {
                                char buf[128]; snprintf(buf, sizeof(buf), "Transit %s hits Transit %s", p_names_full[fast], p_names_full[slow]);
                                alerts.push_back({jd, "DETONATION", string(buf), "CRITICAL: Explosive Dusthana Detonation [72-Hour Danger Window]"});
                            }
                        }
                    }
                }
            }
        }

        // Deduplicate and filter 
        vector<AlertEvent> filtered_alerts;
        for (const auto& a : alerts) {
            bool dup = false;
            for (const auto& fa : filtered_alerts) {
                if (a.type == fa.type && a.event == fa.event && abs(a.jd - fa.jd) <= 2.0) {
                    dup = true; break;
                }
            }
            if (!dup) filtered_alerts.push_back(a);
        }

        sort(filtered_alerts.begin(), filtered_alerts.end(), [](const AlertEvent& a, const AlertEvent& b) { return a.jd < b.jd; });

        for (const auto& a : filtered_alerts) {
            string dstr = jd_to_string(a.jd); 
            
            bool is_critical = (a.effect.find("CRITICAL") != string::npos);

            if (html_mode) {
                string html_col = (a.type == "NATAL PEAK (0°)" || a.type == "DETONATION") ? "#e74c3c" : (a.type == "ORB BREACH (2°)" ? "#f39c12" : (a.type == "LORD SANDHI" ? "#9b59b6" : "#3498db"));
                if (is_critical) html_col = "#ff0000"; 
                
                printf("<tr><td><b>%s</b></td><td><b style='color:%s;'>%s</b></td><td>%s</td><td><b style='color:#e74c3c;'>%s</b></td></tr>\n",
                       dstr.c_str(), html_col.c_str(), a.type.c_str(), a.event.c_str(), a.effect.c_str());
            } else {
                string color = (a.type == "NATAL PEAK (0°)" || a.type == "DETONATION") ? "\033[1;31m" : (a.type == "ORB BREACH (2°)" ? "\033[1;33m" : (a.type == "LORD SANDHI" ? "\033[1;35m" : "\033[1;36m"));
                if (is_critical) color = "\033[1;31;1m"; // Bold Red for Critical
                
                printf("%-20s | %s%-16s\033[0m | %-40s | \033[1;31m%s\033[0m\n", 
                       dstr.c_str(), color.c_str(), a.type.c_str(), a.event.c_str(), a.effect.c_str());
            }
        }

        if (filtered_alerts.empty()) {
            if (html_mode) printf("<tr><td colspan='4' style='text-align:center; color:#2ecc71;'>No critical red alerts found in this timeframe.</td></tr>\n");
            else printf(" [OK] No critical red alerts found in this timeframe.\n");
        }

        if (html_mode) printf("</table>\n");
        else printf("---------------------------------------------------------------------------------------------------------------------------------\n");

        if (!filtered_alerts.empty()) {
            if (!html_mode) {
                printf("\n>> SUMMARY OF CRITICAL DANGER ZONES (HIGH PROBABILITY OF INCIDENT) <<\n");
                printf("---------------------------------------------------------------------------------------------------------------------------------\n");
            } else {
                printf("<h3 style='color: #ff0000; margin-top: 25px;'>&gt;&gt; CRITICAL DANGER ZONES DETECTED &lt;&lt;</h3>\n");
                printf("<ul style='color: #ff0000; font-weight: bold; background: #2a0a0a; padding: 15px 35px; border-radius: 6px;'>\n");
            }
            
            int crit_count = 0;
            for (const auto& a : filtered_alerts) {
                if (a.effect.find("CRITICAL") != string::npos) {
                    if (html_mode) {
                        printf("<li style='margin-bottom: 5px;'>%s : %s &rarr; %s</li>\n", jd_to_string(a.jd).c_str(), a.event.c_str(), a.effect.c_str());
                    } else {
                        printf(" [!] %-20s | %-40s | %s\n", jd_to_string(a.jd).c_str(), a.event.c_str(), a.effect.c_str());
                    }
                    crit_count++;
                }
            }
            
            if (crit_count == 0) {
                if (html_mode) printf("<li style='color: #2ecc71;'>No highly critical life-threatening zones detected in this period.</li>\n");
                else printf(" [OK] No highly critical life-threatening zones detected in this period.\n");
            }
            
            if (html_mode) printf("</ul>\n");
            else printf("---------------------------------------------------------------------------------------------------------------------------------\n");
        }
    }
	
// =========================================================================
    // SIGNAL HANDLER FOR GRACEFUL EXIT (RESTORES CURSOR ON CTRL+C)
    // =========================================================================
    static void restore_cursor(int sig) {
        printf("\033[?25h\n"); // Restore cursor visibility
        fflush(stdout);        // Force terminal to process cursor restoration
        exit(0);
    }

    // =========================================================================
    // REAL-TIME ASTRONOMICAL TRANSIT DASHBOARD (LAGNA & PLANETARY TRANSITS)
    // =========================================================================
    void display_lagna_dashboard(int t_year, int t_month, int t_day, int t_hour, int t_min, int t_sec, bool use_current_date) {
        if (json_mode) return;

        bool is_live = use_current_date && !html_mode;

		#ifdef __EMSCRIPTEN__
        is_live = false; 
		#endif
        
		if (is_live) {
            // Hook the Ctrl+C signal to our custom exit function
            signal(SIGINT, restore_cursor);
            // Clear screen ONCE and hide the cursor for smooth, flicker-free rendering
            printf("\033[2J\033[?25l");
        }

        while (true) {
            if (is_live) {
                // DO NOT clear the screen. Move cursor Home (top-left) to overwrite existing text.
                printf("\033[H");
            }

            double cur_jd;
            int cur_y, cur_m, cur_d, cur_h, cur_min, cur_s;

            if (use_current_date) {
                time_t t = time(nullptr);
                tm* now_utc = gmtime(&t);
                double ut_dec = now_utc->tm_hour + (now_utc->tm_min / 60.0) + (now_utc->tm_sec / 3600.0);
                cur_jd = swe_julday(now_utc->tm_year + 1900, now_utc->tm_mon + 1, now_utc->tm_mday, ut_dec, SE_GREG_CAL);
                int y, m, d; double jut;
                swe_revjul(cur_jd + (location.tz_offset / 24.0), SE_GREG_CAL, &y, &m, &d, &jut);
                cur_y = y; cur_m = m; cur_d = d;
                cur_h = (int)jut;
                cur_min = (int)((jut - cur_h) * 60.0);
                cur_s = (int)round((((jut - cur_h) * 60.0) - cur_min) * 60.0);
                if (cur_s >= 60) { cur_s -= 60; cur_min++; }
                if (cur_min >= 60) { cur_min -= 60; cur_h++; }
                if (cur_h >= 24) { cur_h -= 24; }
            } else {
                double ut_dec = t_hour + (t_min / 60.0) + (t_sec / 3600.0) - location.tz_offset;
                cur_jd = swe_julday(t_year, t_month, t_day, ut_dec, SE_GREG_CAL);
                cur_y = t_year; cur_m = t_month; cur_d = t_day; cur_h = t_hour; cur_min = t_min; cur_s = t_sec;
            }

            char now_buf[64];
            snprintf(now_buf, sizeof(now_buf), "%02d/%02d/%04d %02d:%02d:%02d", cur_d, cur_m, cur_y, cur_h, cur_min, cur_s);

            // Colored DMS Formatter for tables
            auto get_dashboard_dms = [&](double lon) {
                int rashi_idx = (int)(lon / 30.0);
                double deg_in_sign = fmod(lon, 30.0);
                int d = (int)deg_in_sign;
                int m = (int)((deg_in_sign - d) * 60.0);
                int s = (int)round((deg_in_sign - d - m/60.0)*3600);
                if(s>=60){s-=60;m++;} if(m>=60){m-=60;d++;}
                
                string r_name = telugu_mode ? te_rashi_names[rashi_idx] : rashi_names[rashi_idx];
                int r_vis_len = 0;
                for (char c : r_name) if ((c & 0xC0) != 0x80) r_vis_len++;
                while(r_vis_len < 10) { r_name += " "; r_vis_len++; } // Force perfect alignment
                
                char buf[256];
                if (html_mode) snprintf(buf, sizeof(buf), "%02d&deg; <b style='color:#00ffff;'>%s</b> %02d'%02d\"", d, r_name.c_str(), m, s);
                else snprintf(buf, sizeof(buf), "%02d° \033[1;36m%s\033[0m %02d'%02d\"", d, r_name.c_str(), m, s);
                return string(buf);
            };

            // ---------------------------------------------------------------------
            // 1. CALCULATE CURRENT LAGNA (ASCENDANT)
            // ---------------------------------------------------------------------
            double cusps[13], ascmc[10];
            swe_houses_ex(cur_jd, iflag, location.lat, location.lon, 'P', cusps, ascmc);
            double cur_lagna_lon = ascmc[0];
            int cur_lagna_rashi = (int)(cur_lagna_lon / 30.0);
            int l_nak_idx = (int)(cur_lagna_lon / (360.0 / 27.0));
            int l_pada = (int)((cur_lagna_lon - (l_nak_idx * (360.0 / 27.0))) / ((360.0 / 27.0) / 4.0)) + 1;

            double step_lagna = 1.0 / 1440.0;
            double jd_scan = cur_jd;
            int limit = 0;
            while (limit++ < 240) {
                jd_scan -= step_lagna;
                double c_tmp[13], a_tmp[10];
                swe_houses_ex(jd_scan, iflag, location.lat, location.lon, 'P', c_tmp, a_tmp);
                if ((int)(a_tmp[0] / 30.0) != cur_lagna_rashi) break;
            }
            double t_low = jd_scan, t_high = jd_scan + step_lagna;
            for (int iter = 0; iter < 20; iter++) {
                double t_mid = (t_low + t_high) / 2.0;
                double c_tmp[13], a_tmp[10];
                swe_houses_ex(t_mid, iflag, location.lat, location.lon, 'P', c_tmp, a_tmp);
                if ((int)(a_tmp[0] / 30.0) != cur_lagna_rashi) t_low = t_mid;
                else t_high = t_mid;
            }
            double lagna_start_jd = t_high;

            jd_scan = cur_jd;
            limit = 0;
            while (limit++ < 240) {
                jd_scan += step_lagna;
                double c_tmp[13], a_tmp[10];
                swe_houses_ex(jd_scan, iflag, location.lat, location.lon, 'P', c_tmp, a_tmp);
                if ((int)(a_tmp[0] / 30.0) != cur_lagna_rashi) break;
            }
            t_low = jd_scan - step_lagna; t_high = jd_scan;
            for (int iter = 0; iter < 20; iter++) {
                double t_mid = (t_low + t_high) / 2.0;
                double c_tmp[13], a_tmp[10];
                swe_houses_ex(t_mid, iflag, location.lat, location.lon, 'P', c_tmp, a_tmp);
                if ((int)(a_tmp[0] / 30.0) == cur_lagna_rashi) t_low = t_mid;
                else t_high = t_mid;
            }
            double lagna_end_jd = t_high;

            double c_nxt[13], a_nxt[10];
            swe_houses_ex(lagna_end_jd + (0.5 / 1440.0), iflag, location.lat, location.lon, 'P', c_nxt, a_nxt);
            int next_lagna_rashi = (int)(a_nxt[0] / 30.0);

            double lagna_rem_days = lagna_end_jd - cur_jd;
            if (lagna_rem_days < 0) lagna_rem_days = 0;
            double lagna_rem_sec = lagna_rem_days * 86400.0;
            int l_rem_h = (int)(lagna_rem_sec / 3600.0);
            int l_rem_m = (int)((lagna_rem_sec - l_rem_h * 3600) / 60.0);
            int l_rem_s = (int)round(lagna_rem_sec - l_rem_h * 3600 - l_rem_m * 60);
            if (l_rem_s >= 60) { l_rem_s -= 60; l_rem_m++; }
            if (l_rem_m >= 60) { l_rem_m -= 60; l_rem_h++; }

            char lagna_rem_str[32];
            snprintf(lagna_rem_str, sizeof(lagna_rem_str), "%02dh %02dm %02ds", l_rem_h, l_rem_m, l_rem_s);

            int vimshottari_lords[9] = {9, 6, 1, 2, 3, 8, 5, 7, 4}; // Ke, Ve, Su, Mo, Ma, Ra, Ju, Sa, Me
            int n_lord_se = vimshottari_lords[l_nak_idx % 9];
            string nak_lord_str = (telugu_mode) ? get_planet_name(n_lord_se) : string(p_names_full[n_lord_se]);

            // ---------------------------------------------------------------------
            // 2. BUILD THE RIGHT PANE: SOUTH INDIAN RASHI CHART (NO RASHI NAMES)
            // ---------------------------------------------------------------------
            string p_abbr[10] = {"As", "Su", "Mo", "Ma", "Me", "Ju", "Ve", "Sa", "Ra", "Ke"};
            int p_counts[12] = {0};
            string r_line1[12], r_line2[12];
            int vis1[12] = {0}, vis2[12] = {0};

            for(int r=0; r<12; r++) { r_line1[r] = ""; r_line2[r] = ""; }

            for(int p=0; p<=9; p++) {
                double lon = (p==0) ? cur_lagna_lon : get_planet_lon_on_jd(p, cur_jd);
                int r = (int)(lon / 30.0);
                
                string en_abbr = p_abbr[p];
                string ansi_col;
                
                if (p == 0) ansi_col = "\033[1;36m"; // As - Cyan
                else if (p == 1) ansi_col = "\033[1;31m"; // Su - Red
                else if (p == 2) ansi_col = "\033[1;37m"; // Mo - White
                else if (p == 3) ansi_col = "\033[1;31m"; // Ma - Red
                else if (p == 4) ansi_col = "\033[1;32m"; // Me - Green
                else if (p == 5) ansi_col = "\033[1;33m"; // Ju - Yellow
                else if (p == 6) ansi_col = "\033[1;37m"; // Ve - White
                else if (p == 7) ansi_col = "\033[1;34m"; // Sa - Blue
                else if (p == 8 || p == 9) ansi_col = "\033[1;35m"; // Ra, Ke - Magenta
                
                string color_abbr = ansi_col + en_abbr + "\033[0m";
                
                if (p_counts[r] < 3) {
                    if (p_counts[r] > 0) { r_line1[r] += " "; vis1[r]++; }
                    r_line1[r] += color_abbr; vis1[r] += 2;
                } else {
                    if (p_counts[r] > 3) { r_line2[r] += " "; vis2[r]++; }
                    r_line2[r] += color_abbr; vis2[r] += 2;
                }
                p_counts[r]++;
            }

            auto pad_cell = [](string raw, int vis_len) {
                string res = raw;
                for(int i=vis_len; i<12; i++) res += " ";
                return res;
            };

            string blank_cell = "            "; // 12 spaces to replace rashi names perfectly
            for(int r=0; r<12; r++) {
                r_line1[r] = pad_cell(r_line1[r], vis1[r]);
                r_line2[r] = pad_cell(r_line2[r], vis2[r]);
            }

            string C[17];
            string sep = "+------------+------------+------------+------------+";
            C[0]  = sep;
            C[1]  = "|" + blank_cell  + "|" + blank_cell  + "|" + blank_cell  + "|" + blank_cell  + "|";
            C[2]  = "|" + r_line1[11] + "|" + r_line1[0]  + "|" + r_line1[1]  + "|" + r_line1[2]  + "|";
            C[3]  = "|" + r_line2[11] + "|" + r_line2[0]  + "|" + r_line2[1]  + "|" + r_line2[2]  + "|";
            C[4]  = sep;
            C[5]  = "|" + blank_cell  + "|                         |" + blank_cell  + "|";
            C[6]  = "|" + r_line1[10] + "|       RASHI CHART       |" + r_line1[3]  + "|";
            C[7]  = "|" + r_line2[10] + "|     (SOUTH INDIAN)      |" + r_line2[3]  + "|";
            C[8]  = "+------------+                         +------------+";
            C[9]  = "|" + blank_cell  + "|                         |" + blank_cell  + "|";
            C[10] = "|" + r_line1[9]  + "|                         |" + r_line1[4]  + "|";
            C[11] = "|" + r_line2[9]  + "|                         |" + r_line2[4]  + "|";
            C[12] = sep;
            C[13] = "|" + blank_cell  + "|" + blank_cell  + "|" + blank_cell  + "|" + blank_cell  + "|";
            C[14] = "|" + r_line1[8]  + "|" + r_line1[7]  + "|" + r_line1[6]  + "|" + r_line1[5]  + "|";
            C[15] = "|" + r_line2[8]  + "|" + r_line2[7]  + "|" + r_line2[6]  + "|" + r_line2[5]  + "|";
            C[16] = sep;

            // ---------------------------------------------------------------------
            // 3. BUILD THE LEFT PANE: LAGNA SYSTEM INFO
            // ---------------------------------------------------------------------
            string L[17];
            int vL[17] = {0};
            
            auto get_vis_len = [](const string& str) {
                int len = 0;
                for (int i = 0; i < str.length(); i++) {
                    if ((str[i] & 0xC0) != 0x80) len++; 
                }
                return len;
            };

            auto set_L = [&](int idx, string ansi_str, string plain_str) {
                L[idx] = ansi_str;
                vL[idx] = get_vis_len(plain_str);
            };

            string r_time_plain = " Reference Time   : " + string(now_buf) + (use_current_date ? " [LIVE CLOCK RUNNING]" : "");
            string r_time_ansi = " Reference Time   : " + string(now_buf) + (use_current_date ? " \033[1;32m[LIVE CLOCK RUNNING]\033[0m" : "");
            set_L(0, r_time_ansi, r_time_plain);

            char b1[128]; snprintf(b1, sizeof(b1), " Location         : %s (Lat: %.4f, Lon: %.4f)", location.name.c_str(), location.lat, location.lon);
            set_L(1, string(b1), string(b1));

            string b2 = telugu_mode ? " Ayanamsa         : లాహిరి (చిత్ర పక్ష)" : " Ayanamsa         : Lahiri (Chitra Paksha)";
            set_L(2, b2, b2);

            set_L(3, "", "");

            string t4_plain = telugu_mode ? " [ప్రస్తుత లగ్నం (CURRENT RUNNING LAGNA)]" : " [CURRENT RUNNING LAGNA (ASCENDANT)]";
            string t4_ansi = "\033[1;33m" + t4_plain + "\033[0m";
            set_L(4, t4_ansi, t4_plain);

            string b5 = "----------------------------------------------------------------------";
            set_L(5, b5, b5);

            int cl_d = (int)fmod(cur_lagna_lon, 30.0);
            int cl_m = (int)((fmod(cur_lagna_lon, 30.0) - cl_d) * 60.0);
            int cl_s = (int)round(((fmod(cur_lagna_lon, 30.0) - cl_d) * 60.0 - cl_m) * 60.0);
            if(cl_s>=60){cl_s-=60;cl_m++;} if(cl_m>=60){cl_m-=60;cl_d++;}
            string r_name_sys = telugu_mode ? te_rashi_names[cur_lagna_rashi] : rashi_names[cur_lagna_rashi];
            
            char c_plain[128], c_ansi[256];
            snprintf(c_plain, sizeof(c_plain), " Current Lagna    : %02d° %-10s %02d'%02d\"", cl_d, r_name_sys.c_str(), cl_m, cl_s);
            snprintf(c_ansi, sizeof(c_ansi), " Current Lagna    : %02d° \033[1;36m%-10s\033[0m %02d'%02d\"", cl_d, r_name_sys.c_str(), cl_m, cl_s);
            set_L(6, string(c_ansi), string(c_plain));

            char n_plain[128];
            snprintf(n_plain, sizeof(n_plain), " Nakshatra        : %s (Pada %d)", get_nak_name(l_nak_idx).c_str(), l_pada);
            set_L(7, string(n_plain), string(n_plain));

            char ll_plain[128];
            snprintf(ll_plain, sizeof(ll_plain), " Nakshatra Lord   : %s", nak_lord_str.c_str());
            set_L(8, string(ll_plain), string(ll_plain));

            set_L(9, "", "");

            char s1_plain[128], s1_ansi[128];
            snprintf(s1_plain, sizeof(s1_plain), " Lagna Start Time : %s", jd_to_string(lagna_start_jd).c_str());
            snprintf(s1_ansi, sizeof(s1_ansi), " Lagna Start Time : \033[1;34m%s\033[0m", jd_to_string(lagna_start_jd).c_str());
            set_L(10, string(s1_ansi), string(s1_plain));

            char s2_plain[128], s2_ansi[128];
            snprintf(s2_plain, sizeof(s2_plain), "                    (Entered %s)", rashi_names[cur_lagna_rashi]);
            snprintf(s2_ansi, sizeof(s2_ansi), "                    \033[0;32m(Entered %s)\033[0m", rashi_names[cur_lagna_rashi]);
            set_L(11, string(s2_ansi), string(s2_plain));

            char e1_plain[128], e1_ansi[128];
            snprintf(e1_plain, sizeof(e1_plain), " Lagna End Time   : %s", jd_to_string(lagna_end_jd).c_str());
            snprintf(e1_ansi, sizeof(e1_ansi), " Lagna End Time   : \033[1;31m%s\033[0m", jd_to_string(lagna_end_jd).c_str());
            set_L(12, string(e1_ansi), string(e1_plain));

            char e2_plain[128], e2_ansi[128];
            snprintf(e2_plain, sizeof(e2_plain), "                    (Exits to %s)", rashi_names[next_lagna_rashi]);
            snprintf(e2_ansi, sizeof(e2_ansi), "                    \033[0;32m(Exits to %s)\033[0m", rashi_names[next_lagna_rashi]);
            set_L(13, string(e2_ansi), string(e2_plain));

            set_L(14, "", "");

            char t1_plain[128], t1_ansi[256];
            snprintf(t1_plain, sizeof(t1_plain), " Time Remaining   : %s  ==> NEXT: %s", lagna_rem_str, rashi_names[next_lagna_rashi]);
            snprintf(t1_ansi, sizeof(t1_ansi), " Time Remaining   : \033[1;32m%s\033[0m  ==> \033[1;33mNEXT: %s\033[0m", lagna_rem_str, rashi_names[next_lagna_rashi]);
            set_L(15, string(t1_ansi), string(t1_plain));

            set_L(16, b5, b5);

            int target_width = 75;
            auto pad_left_panel = [&](int idx) {
                string res = L[idx];
                int spaces = target_width - vL[idx];
                if (spaces < 0) spaces = 0;
                for (int i=0; i<spaces; i++) res += " ";
                return res;
            };

            // ---------------------------------------------------------------------
            // 4. TERMINAL RENDER DISPATCH
            // ---------------------------------------------------------------------
            if (html_mode) {
                printf("<div style='display: flex; flex-wrap: wrap; gap: 20px; align-items: flex-start; font-family: Inter, Arial, sans-serif; background: #0f141c; color: #e0e0e0; padding: 20px; border-radius: 8px;'>");
                
                // Left Panel HTML
                printf("<div style='flex: 1; min-width: 400px; background: #1b2636; border-left: 5px solid #3498db; padding: 15px; border-radius: 6px;'>");
                printf("<h3 style='margin: 0 0 10px 0; color: #3498db;'>%s</h3>", telugu_mode ? "ప్రస్తుత లగ్నం (CURRENT RUNNING LAGNA)" : "CURRENT RUNNING LAGNA (ASCENDANT)");
                printf("<table style='width: 100%%; border-collapse: collapse; font-size: 14px;'>");
                printf("<tr><td style='padding: 4px 0; color: #aaa;'>%s:</td><td style='color: #fff; font-weight: bold;'>%s</td></tr>", telugu_mode ? "ప్రస్తుత లగ్న రాశి" : "Current Lagna", get_dashboard_dms(cur_lagna_lon).c_str());
                printf("<tr><td style='padding: 4px 0; color: #aaa;'>%s:</td><td style='color: #fff;'>%s (%s - %d)</td></tr>", telugu_mode ? "నక్షత్రం" : "Nakshatra", get_nak_name(l_nak_idx).c_str(), telugu_mode?"పాదం":"Pada", l_pada);
                printf("<tr><td style='padding: 4px 0; color: #aaa;'>%s:</td><td style='color: #fff;'>%s</td></tr>", telugu_mode ? "నక్షత్రాధిపతి" : "Nakshatra Lord", nak_lord_str.c_str());
                printf("<tr><td style='padding: 4px 0; color: #aaa;'>%s:</td><td style='color: #3498db;'>%s</td></tr>", telugu_mode ? "లగ్న ప్రారంభం (ENTER)" : "Lagna Start Time", jd_to_string(lagna_start_jd).c_str());
                printf("<tr><td style='padding: 4px 0; color: #aaa;'>%s:</td><td style='color: #e74c3c;'>%s</td></tr>", telugu_mode ? "లగ్న ముగింపు (EXIT)" : "Lagna End Time", jd_to_string(lagna_end_jd).c_str());
                printf("<tr><td style='padding: 4px 0; color: #aaa;'>%s:</td><td style='color: #2ecc71; font-weight: bold; font-size: 1.1em;'>%s &nbsp; <span style='color: #f1c40f;'>(&rarr; %s: %s)</span></td></tr>", telugu_mode ? "మిగిలిన సమయం" : "Time Remaining", lagna_rem_str, telugu_mode ? "తదుపరి లగ్నం" : "Next Lagna", rashi_names[next_lagna_rashi]);
                printf("</table></div>");

                // Right Panel HTML (Rashi Chart without Headers)
                printf("<div style='flex: 0 0 320px;'>");
                printf("<table style='width: 100%%; height: 100%%; border-collapse: collapse; text-align: center; font-size: 14px; background: #0f141c; border: 2px solid #555;'>");
                
                auto html_cell = [&](int r) {
                    string content = "";
                    for(int p=0; p<=9; p++) {
                        double lon = (p==0) ? cur_lagna_lon : get_planet_lon_on_jd(p, cur_jd);
                        if ((int)(lon / 30.0) == r) {
                            string abbr = p_abbr[p];
                            string hex_col;
                            if (p == 0) hex_col = "#00ffff"; // As - Cyan
                            else if (p == 1) hex_col = "#ff4d4d"; // Su - Red
                            else if (p == 2) hex_col = "#ffffff"; // Mo - White
                            else if (p == 3) hex_col = "#ff4d4d"; // Ma - Red
                            else if (p == 4) hex_col = "#2ecc71"; // Me - Green
                            else if (p == 5) hex_col = "#f1c40f"; // Ju - Yellow
                            else if (p == 6) hex_col = "#ffffff"; // Ve - White
                            else if (p == 7) hex_col = "#3498db"; // Sa - Blue
                            else if (p == 8 || p == 9) hex_col = "#9b59b6"; // Ra, Ke - Magenta
                            content += "<span style='color:" + hex_col + "; font-weight:bold; margin-right:4px;'>" + abbr + "</span>";
                        }
                    }
                    return content;
                };

                printf("<tr><td style='border: 1px solid #555; width: 25%%; padding: 15px; height: 60px;'>%s</td>", html_cell(11).c_str());
                printf("<td style='border: 1px solid #555; width: 25%%;'>%s</td>", html_cell(0).c_str());
                printf("<td style='border: 1px solid #555; width: 25%%;'>%s</td>", html_cell(1).c_str());
                printf("<td style='border: 1px solid #555; width: 25%%;'>%s</td></tr>", html_cell(2).c_str());

                printf("<tr><td style='border: 1px solid #555; padding: 15px; height: 60px;'>%s</td>", html_cell(10).c_str());
                printf("<td colspan='2' rowspan='2' style='color:#555; font-weight:bold; font-size:15px; letter-spacing:1px;'>RASHI CHART<br><br><span style='font-size:12px;'>(SOUTH INDIAN)</span></td>");
                printf("<td style='border: 1px solid #555;'>%s</td></tr>", html_cell(3).c_str());

                printf("<tr><td style='border: 1px solid #555; padding: 15px; height: 60px;'>%s</td>", html_cell(9).c_str());
                printf("<td style='border: 1px solid #555;'>%s</td></tr>", html_cell(4).c_str());

                printf("<tr><td style='border: 1px solid #555; padding: 15px; height: 60px;'>%s</td>", html_cell(8).c_str());
                printf("<td style='border: 1px solid #555;'>%s</td>", html_cell(7).c_str());
                printf("<td style='border: 1px solid #555;'>%s</td>", html_cell(6).c_str());
                printf("<td style='border: 1px solid #555;'>%s</td></tr>", html_cell(5).c_str());

                printf("</table></div></div>");

                printf("<h3 style='color: #f39c12; margin-top: 25px; margin-bottom: 10px;'>%s</h3>",
                       telugu_mode ? "సమగ్ర గ్రహ సంచార స్థితి (PLANETARY TRANSIT DASHBOARD)" : "PLANETARY TRANSIT DASHBOARD (GRAHA GOCHARA STATUS)");
                printf("<table class='data-table'><tr>");
                printf("<th>%s</th><th>%s</th><th>%s</th><th>%s</th><th>%s</th><th>%s</th><th>%s</th><th>%s</th></tr>\n",
                       telugu_mode ? "గ్రహం" : "Planet", telugu_mode ? "ప్రస్తుత రాశి" : "Current Sign", telugu_mode ? "నక్షత్రం (పాదం)" : "Nakshatra (Pada)",
                       telugu_mode ? "గమనం" : "Motion", telugu_mode ? "రాశి ప్రవేశం (Starts)" : "Entered Rashi", telugu_mode ? "రాశి నిష్క్రమణ (Ends)" : "Exits Rashi",
                       telugu_mode ? "మిగిలిన కాలం" : "Time Remaining", telugu_mode ? "తదుపరి రాశి" : "Next Sign");
            } else {
                string main_line = string(131, '=');
                string sub_line = string(131, '-');
                printf("\033[1;36m%s\033[0m\n", main_line.c_str());
                printf("=== \033[1;36m%s\033[0m ===\n", telugu_mode ? "ప్రత్యక్ష ఖగోళ గోచార డాష్‌బోర్డ్ (REAL-TIME TRANSIT DASHBOARD)" : "REAL-TIME ASTRONOMICAL TRANSIT DASHBOARD");
                printf("\033[1;36m%s\033[0m\n", main_line.c_str());

                for (int i=0; i<17; i++) {
                    printf("%s \033[1;32m%s\033[0m\n", pad_left_panel(i).c_str(), C[i].c_str());
                }

                printf("\n\033[1;33m[PLANETARY TRANSIT DASHBOARD (GRAHA GOCHARA STATUS)]\033[0m\n");
                printf("\033[1;32m%s\033[0m\n", sub_line.c_str());
                printf("%-9s | %-21s | %-21s | %-12s | %-19s | %-19s | %-18s | %-12s\n",
                       telugu_mode ? "గ్రహం" : "Planet", telugu_mode ? "ప్రస్తుత స్థానం" : "Current Sign", telugu_mode ? "నక్షత్రం (పాదం)" : "Nakshatra (Pada)",
                       telugu_mode ? "గమనం" : "Motion", telugu_mode ? "రాశి ప్రవేశం" : "Entered Rashi", telugu_mode ? "రాశి నిష్క్రమణ" : "Exits Rashi",
                       telugu_mode ? "మిగిలిన కాలం" : "Time Remaining", telugu_mode ? "తదుపరి రాశి" : "Next Sign");
                printf("\033[1;32m%s\033[0m\n", sub_line.c_str());
            }

            // ---------------------------------------------------------------------
            // 5. CALCULATE BOUNDARIES FOR ALL 9 PLANETS (Lower Table)
            // ---------------------------------------------------------------------
            for (int p = 1; p <= 9; p++) {
                double p_lon = get_planet_lon_on_jd(p, cur_jd);
                int p_rashi = (int)(p_lon / 30.0);
                int p_nak = (int)(p_lon / (360.0 / 27.0));
                int p_pada = (int)((p_lon - (p_nak * (360.0 / 27.0))) / ((360.0 / 27.0) / 4.0)) + 1;

                double lon_prev = get_planet_lon_on_jd(p, cur_jd - 0.01);
                double lon_next = get_planet_lon_on_jd(p, cur_jd + 0.01);
                double d_mv = fmod(lon_next - lon_prev + 360.0, 360.0);
                if (d_mv > 180.0) d_mv -= 360.0;
                bool is_retro = (d_mv < 0.0);
                string motion_str = is_retro ? (telugu_mode ? "వక్రం (R)" : "Retro (R)") : (telugu_mode ? "రుజువు (D)" : "Direct (D)");

                double step_p = 0.25;
                double search_limit = 90.0;
                if (p == 2) { step_p = 0.04; search_limit = 5.0; }
                else if (p == 1 || p == 4 || p == 6) { step_p = 0.25; search_limit = 65.0; } 
                else if (p == 3) { step_p = 0.25; search_limit = 120.0; }           
                else if (p == 5) { step_p = 1.0; search_limit = 500.0; }            
                else { step_p = 2.0; search_limit = 1200.0; }                       

                double scan_back = cur_jd;
                int steps_taken = 0;
                while (steps_taken++ < (search_limit / step_p)) {
                    scan_back -= step_p;
                    int r_test = (int)(get_planet_lon_on_jd(p, scan_back) / 30.0);
                    if (r_test != p_rashi) break;
                }
                double b_low = scan_back, b_high = scan_back + step_p;
                for (int iter = 0; iter < 24; iter++) {
                    double mid = (b_low + b_high) / 2.0;
                    int r_mid = (int)(get_planet_lon_on_jd(p, mid) / 30.0);
                    if (r_mid != p_rashi) b_low = mid;
                    else b_high = mid;
                }
                double p_start_jd = b_high;

                double scan_fwd = cur_jd;
                steps_taken = 0;
                while (steps_taken++ < (search_limit / step_p)) {
                    scan_fwd += step_p;
                    int r_test = (int)(get_planet_lon_on_jd(p, scan_fwd) / 30.0);
                    if (r_test != p_rashi) break;
                }
                double f_low = scan_fwd - step_p, f_high = scan_fwd;
                for (int iter = 0; iter < 24; iter++) {
                    double mid = (f_low + f_high) / 2.0;
                    int r_mid = (int)(get_planet_lon_on_jd(p, mid) / 30.0);
                    if (r_mid == p_rashi) f_low = mid;
                    else f_high = mid;
                }
                double p_end_jd = f_high;

                int next_rashi_idx = (int)(get_planet_lon_on_jd(p, p_end_jd + 0.005) / 30.0);

                double rem_days = p_end_jd - cur_jd;
                if (rem_days < 0) rem_days = 0;

                char rem_buf[64];
                if (rem_days >= 1.0) {
                    int d_cnt = (int)rem_days;
                    double h_rem = (rem_days - d_cnt) * 24.0;
                    int h_cnt = (int)h_rem;
                    int m_cnt = (int)round((h_rem - h_cnt) * 60.0);
                    if (m_cnt >= 60) { m_cnt -= 60; h_cnt++; }
                    if (h_cnt >= 24) { h_cnt -= 24; d_cnt++; }
                    snprintf(rem_buf, sizeof(rem_buf), "%dd %dh %dm", d_cnt, h_cnt, m_cnt);
                } else {
                    double h_rem = rem_days * 24.0;
                    int h_cnt = (int)h_rem;
                    int m_cnt = (int)round((h_rem - h_cnt) * 60.0);
                    if (m_cnt >= 60) { m_cnt -= 60; h_cnt++; }
                    snprintf(rem_buf, sizeof(rem_buf), "%02dh %02dm", h_cnt, m_cnt);
                }

                // Get Planet Base Color ANSI
                string ansi_col;
                if (p == 1) ansi_col = "\033[1;31m"; // Su - Red
                else if (p == 2) ansi_col = "\033[1;37m"; // Mo - White
                else if (p == 3) ansi_col = "\033[1;31m"; // Ma - Red
                else if (p == 4) ansi_col = "\033[1;32m"; // Me - Green
                else if (p == 5) ansi_col = "\033[1;33m"; // Ju - Yellow
                else if (p == 6) ansi_col = "\033[1;37m"; // Ve - White
                else if (p == 7) ansi_col = "\033[1;34m"; // Sa - Blue
                else if (p == 8 || p == 9) ansi_col = "\033[1;35m"; // Ra, Ke - Magenta

                // Robust string padding for table formatting to prevent terminal column collapse
                string p_raw_name = telugu_mode ? get_planet_name(p) : string(p_names_full[p]);
                int p_vis_len = 0; for (char c : p_raw_name) if ((c & 0xC0) != 0x80) p_vis_len++;
                while (p_vis_len < 9) { p_raw_name += " "; p_vis_len++; }
                string p_str_name = ansi_col + p_raw_name + "\033[0m";

                string cur_sign_str = get_dashboard_dms(p_lon); // Perfectly exactly 21 visible chars.
                
                string nak_raw = get_nak_name(p_nak) + " (" + to_string(p_pada) + ")";
                int n_vis_len = 0; for (char c : nak_raw) if ((c & 0xC0) != 0x80) n_vis_len++;
                while (n_vis_len < 21) { nak_raw += " "; n_vis_len++; }
                string nak_pada_str = "\033[1;32m" + nak_raw + "\033[0m";
                
                string next_sign_str = rashi_names[next_rashi_idx];

                if (html_mode) {
                    string motion_badge = is_retro ? "<span style='color:#f39c12; font-weight:bold;'>Retro (R)</span>" : "<span style='color:#2ecc71;'>Direct (D)</span>";
                    string html_p_name = telugu_mode ? get_planet_name(p) : string(p_names_full[p]);
                    printf("<tr><td><b><span style='color:%s;'>%s</span></b></td><td>%s</td><td>%s</td><td>%s</td><td><b style='color:#3498db;'>%s</b></td><td><b style='color:#e74c3c;'>%s</b></td><td><b style='color:#2ecc71;'>%s</b></td><td><b>%s</b></td></tr>\n",
                           (p==1||p==3)?"#ff4d4d":(p==4)?"#2ecc71":(p==5)?"#f1c40f":(p==7)?"#3498db":(p==8||p==9)?"#9b59b6":"#ffffff",
                           html_p_name.c_str(), cur_sign_str.c_str(), (get_nak_name(p_nak) + " (" + to_string(p_pada) + ")").c_str(), motion_badge.c_str(),
                           jd_to_string(p_start_jd).c_str(), jd_to_string(p_end_jd).c_str(), rem_buf, next_sign_str.c_str());
                } else {
                    string motion_color = is_retro ? "\033[1;33m" : "\033[0;37m";
                    string motion_raw = motion_str;
                    int m_vis_len = 0; for (char c : motion_raw) if ((c & 0xC0) != 0x80) m_vis_len++;
                    while (m_vis_len < 12) { motion_raw += " "; m_vis_len++; }
                    string motion_fmt = motion_color + motion_raw + "\033[0m";

                    printf("%s | %s | %s | %s | \033[1;34m%-19s\033[0m | \033[1;31m%-19s\033[0m | \033[1;32m%-18s\033[0m | %-12s\n",
                           p_str_name.c_str(), cur_sign_str.c_str(), nak_pada_str.c_str(), motion_fmt.c_str(),
                           jd_to_string(p_start_jd).c_str(), jd_to_string(p_end_jd).c_str(), rem_buf, next_sign_str.c_str());
                }
            }

            if (html_mode) {
                printf("</table></div>\n");
            } else {
                string sub_line = string(131, '-');
                printf("\033[1;32m%s\033[0m\n", sub_line.c_str());
            }

            if (!is_live) break;

            printf("\n\033[1;33m[!] Press Ctrl+C to stop the Live Dashboard Clock.\033[0m\n");
            printf("\033[J"); // Clear from cursor to end of screen to erase any ghosting
            fflush(stdout);
            
            std::this_thread::sleep_for(std::chrono::seconds(1));
        }

        if (is_live) {
            // Restore cursor if loop breaks normally
            printf("\033[?25h");
        }
    }

void print_birth_chart_ui() {
        if (json_mode) return;

        int se_map[10] = {-1, SE_SUN, SE_MOON, SE_MARS, SE_MERCURY, SE_JUPITER, SE_VENUS, SE_SATURN, node_calc_type, node_calc_type};

        // Precompute retrograde, combustion, Pushkara Bhaga/Navamsha & Mrityu Bhaga states once
        bool is_retro[11]   = {false};
        bool is_combust[11] = {false};
        bool is_pb[11]      = {false};
        bool is_pn[11]      = {false};
        bool is_mb[11]      = {false};

        for (int i = 1; i <= 9; i++) {
            double xx[6]; char serr[256];
            swe_calc_ut(tjd_ut, se_map[i], iflag | SEFLG_SPEED, xx, serr);
            if (xx[3] < 0.0) is_retro[i] = true;
        }

        double sun_l = norm_lon_360(planet_lons[1]);
        for (int i = 2; i <= 7; i++) {
            double sep = std::abs(norm_lon_360(planet_lons[i]) - sun_l);
            if (sep > 180.0) sep = 360.0 - sep;

            double orb = 0.0;
            if (i == 2)      orb = 12.0;                            // Chandra
            else if (i == 3) orb = 17.0;                            // Mangal
            else if (i == 4) orb = is_retro[4] ? 12.0 : 14.0;       // Budha
            else if (i == 5) orb = 11.0;                            // Guru
            else if (i == 6) orb = is_retro[6] ? 8.0 : 10.0;        // Shukra
            else if (i == 7) orb = 15.0;                            // Shani

            if (sep <= orb) is_combust[i] = true;
        }

        for (int i = 0; i <= 9; i++) {
            if (is_pushkara_bhaga(planet_lons[i])) {
                is_pb[i] = true;
            } else if (is_pushkara_navamsha(planet_lons[i])) {
                is_pn[i] = true;
            }
            if (is_mrityu_bhaga(i, planet_lons[i])) {
                is_mb[i] = true;
            }
        }

        auto get_dignity = [&](int p_idx, int rashi, double deg_in_rashi, string& html_col) -> string {
            html_col = "#cccccc";
            if (p_idx == 0) return "-";

            // Rahu & Ketu Dignity Scheme (BPHS Ch. 47 / Taurus-Scorpio Exaltation School)
            if (p_idx == 8) {
                if (rashi == 1)  { html_col = "#2ecc71"; return telugu_mode ? "ఉచ్చ" : "Exalted"; }
                if (rashi == 7)  { html_col = "#e74c3c"; return telugu_mode ? "నీచ" : "Debilitated"; }
                if (rashi == 2)  { html_col = "#1abc9c"; return telugu_mode ? "మూలత్రికోణ" : "Moolatrikona"; } // Mithuna
                if (rashi == 10) { html_col = "#3498db"; return telugu_mode ? "స్వక్షేత్రం" : "Own Sign"; }    // Kumbha
                return "-";
            }
            if (p_idx == 9) {
                if (rashi == 7)  { html_col = "#2ecc71"; return telugu_mode ? "ఉచ్చ" : "Exalted"; }
                if (rashi == 1)  { html_col = "#e74c3c"; return telugu_mode ? "నీచ" : "Debilitated"; }
                if (rashi == 8)  { html_col = "#1abc9c"; return telugu_mode ? "మూలత్రికోణ" : "Moolatrikona"; } // Dhanu
                return "-";
            }

            // Exaltation (Uchcha) & Debilitation (Neecha) Rashis for planets 1..7
            static const int exalt_r[8] = {-1, 0, 1, 9, 5, 3, 11, 6};
            static const int debil_r[8] = {-1, 6, 7, 3, 11, 9, 5, 0};

            // Dual-status signs per BPHS Ch. 3
            if (p_idx == 2 && rashi == 1) {
                if (deg_in_rashi <= 3.0) { html_col = "#2ecc71"; return telugu_mode ? "ఉచ్చ" : "Exalted"; }
                html_col = "#1abc9c"; return telugu_mode ? "మూలత్రికోణ" : "Moolatrikona";
            }
            if (p_idx == 4 && rashi == 5) {
                if (deg_in_rashi <= 15.0) { html_col = "#2ecc71"; return telugu_mode ? "ఉచ్చ" : "Exalted"; }
                if (deg_in_rashi <= 20.0) { html_col = "#1abc9c"; return telugu_mode ? "మూలత్రికోణ" : "Moolatrikona"; }
                html_col = "#3498db"; return telugu_mode ? "స్వక్షేత్రం" : "Own Sign";
            }

            if (rashi == exalt_r[p_idx]) { html_col = "#2ecc71"; return telugu_mode ? "ఉచ్చ" : "Exalted"; }
            if (rashi == debil_r[p_idx]) { html_col = "#e74c3c"; return telugu_mode ? "నీచ" : "Debilitated"; }

            // Moolatrikona exact degree ranges (BPHS Ch. 3)
            bool is_mt = false;
            if (p_idx == 1 && rashi == 4  && deg_in_rashi <= 20.0) is_mt = true;
            if (p_idx == 3 && rashi == 0  && deg_in_rashi <= 12.0) is_mt = true;
            if (p_idx == 5 && rashi == 8  && deg_in_rashi <= 10.0) is_mt = true;
            if (p_idx == 6 && rashi == 6  && deg_in_rashi <= 15.0) is_mt = true;
            if (p_idx == 7 && rashi == 10 && deg_in_rashi <= 20.0) is_mt = true;
            if (is_mt) { html_col = "#1abc9c"; return telugu_mode ? "మూలత్రికోణ" : "Moolatrikona"; }

            int lord = get_rashi_lord(rashi);
            if (lord == p_idx) { html_col = "#3498db"; return telugu_mode ? "స్వక్షేత్రం" : "Own Sign"; }

            // Full BPHS Ch. 3 Panchadha Maitri (Natural + D1 Tatkalika) via centralized helper
            int pm = get_panchadha_score(p_idx, lord);
            if (pm >= 2)       { html_col = "#58d68d"; return telugu_mode ? "అధిమిత్ర" : "Great Friend (AM)"; }
            else if (pm == 1)  { html_col = "#a3e4d7"; return telugu_mode ? "మిత్ర"    : "Friend (M)"; }
            else if (pm == 0)  { html_col = "#cccccc"; return telugu_mode ? "సమ"       : "Neutral (S)"; }
            else if (pm == -1) { html_col = "#e67e22"; return telugu_mode ? "శత్రు"    : "Enemy (Sh)"; }
            else               { html_col = "#e74c3c"; return telugu_mode ? "అధిశత్రు" : "Great Enemy (ASh)"; }
        };

        int y, m, d; double jut;
        swe_revjul(tjd_ut + (location.tz_offset / 24.0), SE_GREG_CAL, &y, &m, &d, &jut);

        int th = (int)local_hour_decimal;
        int tmin = (int)((local_hour_decimal - th) * 60.0);
        int tsec = (int)round((((local_hour_decimal - th) * 60.0) - tmin) * 60.0);
        if (tsec >= 60) { tsec -= 60; tmin += 1; }
        if (tmin >= 60) { tmin -= 60; th += 1; }
        if (th >= 24) { th -= 24; }

        if (html_mode) {
            printf("<div style='background: #1e1e24; padding: 20px; border-radius: 8px; margin-bottom: 20px; border-left: 4px solid var(--accent);'>");
            printf("<h2 style='margin-top: 0; color: var(--accent);'>%s</h2>", telugu_mode ? "జనన వివరాలు" : "Birth Details");
            printf("<table style='width: 100%%; border-collapse: collapse;'>");
            printf("<tr><td style='padding: 5px 0; color: #aaa;'>%s</td><td style='padding: 5px 0; font-weight: bold;'>%02d/%02d/%04d</td></tr>", telugu_mode ? "తేదీ (Date)" : "Date of Birth", d, m, y);
            printf("<tr><td style='padding: 5px 0; color: #aaa;'>%s</td><td style='padding: 5px 0; font-weight: bold;'>%02d:%02d:%02d</td></tr>", telugu_mode ? "సమయం (Time)" : "Time of Birth", th, tmin, tsec);
            printf("<tr><td style='padding: 5px 0; color: #aaa;'>%s</td><td style='padding: 5px 0; font-weight: bold;'>%s</td></tr>", telugu_mode ? "ప్రదేశం (Place)" : "Place of Birth", location.name.c_str());
            printf("<tr><td style='padding: 5px 0; color: #aaa;'>%s</td><td style='padding: 5px 0; font-weight: bold;'>%.4f, %.4f</td></tr>", telugu_mode ? "అక్షాంశం/రేఖాంశం" : "Lat/Lon", location.lat, location.lon);
            printf("<tr><td style='padding: 5px 0; color: #aaa;'>%s</td><td style='padding: 5px 0; font-weight: bold;'>%s</td></tr>", telugu_mode ? "అయనంశ" : "Ayanamsa", "Lahiri (Chitra Paksha)");
            printf("</table></div>\n");

            printf("<h2 style='color: var(--accent); border-bottom: 1px solid var(--border); padding-bottom: 5px;'>%s</h2>", telugu_mode ? "గ్రహ స్థితులు (Planet Positions)" : "Planet Positions");
            printf("<table class='data-table'><tr>");
            printf("<th>%s</th><th>%s</th><th>%s</th><th>%s</th><th>%s</th><th>%s</th><th>%s</th></tr>",
                   telugu_mode ? "గ్రహం" : "Planet",
                   telugu_mode ? "డిగ్రీలు" : "Degrees",
                   telugu_mode ? "రాశి" : "Rashi",
                   telugu_mode ? "నక్షత్రం" : "Nakshatra",
                   telugu_mode ? "పాదం" : "Pada",
                   telugu_mode ? "అధిపతి" : "Lord",
                   telugu_mode ? "స్థితి (పంచధా మైత్రి)" : "Dignity (Panchadha)");
        } else {
            if (telugu_mode) {
                printf("\n=================================================================\n");
                printf("=== జనన వివరాలు (BIRTH DETAILS) ===\n");
                printf("=================================================================\n");
                printf(" తేదీ (Date)    : %02d/%02d/%04d\n", d, m, y);
                printf(" సమయం (Time)   : %02d:%02d:%02d\n", th, tmin, tsec);
                printf(" ప్రదేశం (Place): %s (Lat: %.4f, Lon: %.4f, TZ: %.1f)\n", location.name.c_str(), location.lat, location.lon, location.tz_offset);
                printf(" అయనంశ          : లాహిరి (చిత్ర పక్ష)\n");

                printf("\n===============================================================================================================================\n");
                printf("=== గ్రహ స్థితులు (PLANET POSITIONS) ===\n");
                printf("===============================================================================================================================\n");
                printf("%-26s | %-12s | %-18s | %-22s | %-5s | %-10s | %-18s\n", "గ్రహం", "డిగ్రీలు", "రాశి", "నక్షత్రం", "పాదం", "అధిపతి", "స్థితి (పంచధా)");
            } else {
                printf("\n=================================================================\n");
                printf("=== BIRTH DETAILS ===\n");
                printf("=================================================================\n");
                printf(" Date           : %02d/%02d/%04d\n", d, m, y);
                printf(" Time           : %02d:%02d:%02d\n", th, tmin, tsec);
                printf(" Place          : %s (Lat: %.4f, Lon: %.4f, TZ: %.1f)\n", location.name.c_str(), location.lat, location.lon, location.tz_offset);
                printf(" Ayanamsa       : Lahiri (Chitra Paksha)\n");

                printf("\n===============================================================================================================================\n");
                printf("=== PLANET POSITIONS ===\n");
                printf("===============================================================================================================================\n");
                printf("%-22s | %-11s | %-15s | %-20s | %-5s | %-10s | %-18s\n", "Planet", "Degrees", "Rashi", "Nakshatra", "Pada", "Lord", "Dignity (Panchadha)");
            }
            printf("-------------------------------------------------------------------------------------------------------------------------------\n");
        }

        for (int i = 0; i <= 9; i++) {
            double norm_l = norm_lon_360(planet_lons[i]);
            int rashi     = planet_rashis[i];
            double deg    = norm_l - (rashi * 30.0);
            if (deg < 0.0 || deg >= 30.0) deg = fmod(norm_l, 30.0);

            int nak_idx = static_cast<int>(norm_l / (40.0 / 3.0));
            if (nak_idx >= 27) nak_idx = 26;
            int pada = static_cast<int>((norm_l - (nak_idx * (40.0 / 3.0))) / (10.0 / 3.0)) + 1;
            if (pada < 1) pada = 1;
            if (pada > 4) pada = 4;

            int p_lord_idx = get_rashi_lord(rashi);
            string p_lord_name = telugu_mode ? get_planet_name(p_lord_idx) : string(p_names_full[p_lord_idx]);

            int deg_d = static_cast<int>(deg);
            int deg_m = static_cast<int>((deg - deg_d) * 60.0);
            int deg_s = static_cast<int>(round((((deg - deg_d) * 60.0) - deg_m) * 60.0));
            if (deg_s >= 60) { deg_s -= 60; deg_m += 1; }
            if (deg_m >= 60) { deg_m -= 60; deg_d += 1; }
            if (deg_d >= 30) { deg_d = 29; deg_m = 59; deg_s = 59; }

            char deg_str[48];
            snprintf(deg_str, sizeof(deg_str), "%02d° %02d' %02d\"", deg_d, deg_m, deg_s);
			
            string base_name = (i == 0) ? (telugu_mode ? "లగ్నం" : "Lagna")
                                        : (telugu_mode ? get_planet_name(i) : string(p_names_full[i]));

            bool has_any_tag = (is_retro[i] || is_combust[i] || is_pb[i] || is_pn[i] || is_mb[i]);
            string cli_name  = base_name;
            string html_tags = "";

            if (has_any_tag) {
                cli_name += " ";
                if (is_retro[i]) {
                    cli_name  += "(R)";
                    html_tags += " <span style='color:#f39c12; font-size:0.85em;'>(R)</span>";
                }
                if (is_combust[i]) {
                    cli_name  += "(C)";
                    html_tags += " <span style='color:#e67e22; font-size:0.85em;'>(C)</span>";
                }
                if (is_pb[i]) {
                    cli_name  += "(PB)";
                    html_tags += " <span style='color:#f1c40f; font-size:0.85em; font-weight:bold;'>(PB)</span>";
                } else if (is_pn[i]) {
                    cli_name  += "(PN)";
                    html_tags += " <span style='color:#1abc9c; font-size:0.85em;'>(PN)</span>";
                }
                if (is_mb[i]) {
                    cli_name  += "(MB)";
                    html_tags += " <span style='color:#e74c3c; font-size:0.85em; font-weight:bold;'>(MB)</span>";
                }
            }

            string dig_col;
            string dignity = get_dignity(i, rashi, deg, dig_col);

            string r_name = telugu_mode ? te_rashi_names[rashi] : rashi_names[rashi];
            string n_name = telugu_mode ? te_nak_names[nak_idx] : nak_names[nak_idx];

            if (html_mode) {
                printf("<tr><td><b>%s</b>%s</td><td>%s</td><td>%s</td><td>%s</td><td>%d</td><td>%s</td><td style='color:%s; font-weight:bold;'>%s</td></tr>\n",
                       base_name.c_str(), html_tags.c_str(), deg_str, r_name.c_str(), n_name.c_str(), pada, p_lord_name.c_str(), dig_col.c_str(), dignity.c_str());
            } else {
                if (telugu_mode) printf("%-26s | %-12s | %-18s | %-22s | %-5d | %-10s | %s\n", cli_name.c_str(), deg_str, r_name.c_str(), n_name.c_str(), pada, p_lord_name.c_str(), dignity.c_str());
                else             printf("%-22s | %-11s | %-15s | %-20s | %-5d | %-10s | %s\n", cli_name.c_str(), deg_str, r_name.c_str(), n_name.c_str(), pada, p_lord_name.c_str(), dignity.c_str());
            }
        }

		if (html_mode) {
            printf("</table>\n");
            printf("<p style='font-size:12px; color:#888; margin-top:6px; line-height:1.6;'>%s<br>%s</p>\n",
                   telugu_mode
                       ? "<b>సూచికలు:</b> (R) = వక్ర గతి &nbsp;|&nbsp; (C) = అస్తంగతం &nbsp;|&nbsp; <b style='color:#f1c40f;'>(PB)</b> = పుష్కర భాగ &nbsp;|&nbsp; <span style='color:#1abc9c;'>(PN)</span> = పుష్కర నవాంశ &nbsp;|&nbsp; <b style='color:#e74c3c;'>(MB)</b> = మృత్యు భాగ"
                       : "<b>Tags:</b> (R) = Retrograde &nbsp;|&nbsp; (C) = Combust &nbsp;|&nbsp; <b style='color:#f1c40f;'>(PB)</b> = Pushkara Bhaga &nbsp;|&nbsp; <span style='color:#1abc9c;'>(PN)</span> = Pushkara Navamsha &nbsp;|&nbsp; <b style='color:#e74c3c;'>(MB)</b> = Mrityu Bhaga",
                   telugu_mode
                       ? "<b>పంచధా మైత్రి (D1):</b> <span style='color:#58d68d;'>AM</span> = అధిమిత్ర (+2) &nbsp;|&nbsp; <span style='color:#a3e4d7;'>M</span> = మిత్ర (+1) &nbsp;|&nbsp; <span style='color:#ccc;'>S</span> = సమ (0) &nbsp;|&nbsp; <span style='color:#e67e22;'>Sh</span> = శత్రు (-1) &nbsp;|&nbsp; <span style='color:#e74c3c;'>ASh</span> = అధిశత్రు (-2)"
                       : "<b>Panchadha Maitri (D1):</b> <span style='color:#58d68d;'>AM</span> = Adhi-Mitra / Great Friend (+2) &nbsp;|&nbsp; <span style='color:#a3e4d7;'>M</span> = Mitra / Friend (+1) &nbsp;|&nbsp; <span style='color:#ccc;'>S</span> = Sama / Neutral (0) &nbsp;|&nbsp; <span style='color:#e67e22;'>Sh</span> = Shatru / Enemy (-1) &nbsp;|&nbsp; <span style='color:#e74c3c;'>ASh</span> = Adhi-Shatru / Great Enemy (-2)");
        } else {
            printf("-------------------------------------------------------------------------------------------------------------------------------\n");
            if (telugu_mode) {
                printf("Tags     : (R) = వక్ర గతి | (C) = అస్తంగతం | (PB) = పుష్కర భాగ | (PN) = పుష్కర నవాంశ | (MB) = మృత్యు భాగ\n");
                printf("Panchadha: AM = అధిమిత్ర (+2) | M = మిత్ర (+1) | S = సమ (0) | Sh = శత్రు (-1) | ASh = అధిశత్రు (-2)\n");
            } else {
                printf("Tags     : (R) = Retrograde | (C) = Combust | (PB) = Pushkara Bhaga | (PN) = Pushkara Navamsha | (MB) = Mrityu Bhaga\n");
                printf("Panchadha: AM = Adhi-Mitra (Great Friend, +2) | M = Mitra (Friend, +1) | S = Sama (Neutral, 0) | Sh = Shatru (Enemy, -1) | ASh = Adhi-Shatru (Great Enemy, -2)\n");
            }
        }
		
        // --- 17-CHAR DYNAMIC COLORED RASI CHART GENERATOR (WITH RETROGRADE MARKERS) ---
        if (html_mode) {
            auto get_planets = [&](int rashi) -> string {
                string res = "";
                const char* p_colors[] = {
                    "#f1c40f", "#ff6b81", "#ffffff", "#e84118", "#2ed573",
                    "#f1c40f", "#ff9ff3", "#1e90ff", "#a29bfe", "#ced6e0", "#3498db"
                };

                if (planet_rashis[0] == rashi) {
                    res += "<span style='color:" + string(p_colors[0]) + ";'>" + (telugu_mode ? "లగ్న" : "Asc") + "</span> ";
                }
                for (int i = 1; i <= 10; i++) {
                    if (planet_rashis[i] == rashi) {
                        string p_label = get_short_planet(i);
                        if (i == 10) p_label = telugu_mode ? "వర్టె" : "Vx";
                        if (i <= 9 && is_retro[i]) p_label += "(R)";
                        res += "<span style='color:" + string(p_colors[i]) + ";'>" + p_label + "</span> ";
                    }
                }
                if (!res.empty() && res.back() == ' ') res.pop_back();
                return res;
            };

            printf("<h3 style='color: var(--accent); margin-top: 25px; margin-bottom: 10px;'>%s</h3>", telugu_mode ? "రాశి చక్రం (D1)" : "Rasi Chart (D1)");
            printf("<table class='rasi-table'>");
            printf("<tr><td><div style='font-weight:bold; font-size:1.05em; letter-spacing:0.5px;'>%s</div></td><td><div style='font-weight:bold; font-size:1.05em; letter-spacing:0.5px;'>%s</div></td><td><div style='font-weight:bold; font-size:1.05em; letter-spacing:0.5px;'>%s</div></td><td><div style='font-weight:bold; font-size:1.05em; letter-spacing:0.5px;'>%s</div></td></tr>",
                   get_planets(11).c_str(), get_planets(0).c_str(), get_planets(1).c_str(), get_planets(2).c_str());
            printf("<tr><td><div style='font-weight:bold; font-size:1.05em; letter-spacing:0.5px;'>%s</div></td><td colspan='2' rowspan='2' class='rasi-center'><b>%s</b></td><td><div style='font-weight:bold; font-size:1.05em; letter-spacing:0.5px;'>%s</div></td></tr>",
                   get_planets(10).c_str(), telugu_mode ? "రాశి చక్రం<br>(D1)" : "RASI CHART<br>(D1)", get_planets(3).c_str());
            printf("<tr><td><div style='font-weight:bold; font-size:1.05em; letter-spacing:0.5px;'>%s</div></td><td><div style='font-weight:bold; font-size:1.05em; letter-spacing:0.5px;'>%s</div></td></tr>",
                   get_planets(9).c_str(), get_planets(4).c_str());
            printf("<tr><td><div style='font-weight:bold; font-size:1.05em; letter-spacing:0.5px;'>%s</div></td><td><div style='font-weight:bold; font-size:1.05em; letter-spacing:0.5px;'>%s</div></td><td><div style='font-weight:bold; font-size:1.05em; letter-spacing:0.5px;'>%s</div></td><td><div style='font-weight:bold; font-size:1.05em; letter-spacing:0.5px;'>%s</div></td></tr>",
                   get_planets(8).c_str(), get_planets(7).c_str(), get_planets(6).c_str(), get_planets(5).c_str());
            printf("</table>\n");
        } else {
            string p_abbr[11] = {"As", "Su", "Mo", "Ma", "Me", "Ju", "Ve", "Sa", "Ra", "Ke", "Vx"};
            string ansi_colors[11] = {
                "\033[1;36m", "\033[1;31m", "\033[1;37m", "\033[1;31m", "\033[1;32m",
                "\033[1;33m", "\033[1;37m", "\033[1;34m", "\033[1;35m", "\033[1;35m", "\033[1;36m"
            };

            string cell_raw[12][3];
            int cell_vis[12][3] = {{0}};

            for (int p = 0; p <= 10; p++) {
                int r = planet_rashis[p];
                if (r < 0 || r >= 12) continue;

                string en_abbr = telugu_mode ? te_short_p_names[p] : p_abbr[p];
                if (p == 0)  en_abbr = telugu_mode ? "లగ్న" : "As";
                if (p == 10) en_abbr = telugu_mode ? "వర్టె" : "Vx";
                if (p >= 1 && p <= 9 && is_retro[p]) en_abbr += "(R)";

                string color_abbr = ansi_colors[p] + en_abbr + "\033[0m";
                int vis_len = 0;
                for (char c : en_abbr) if ((c & 0xC0) != 0x80) vis_len++;

                int target_row = 2;
                for (int row = 0; row < 3; row++) {
                    int needed = (cell_vis[r][row] == 0) ? vis_len : (cell_vis[r][row] + 1 + vis_len);
                    if (needed <= 15) {
                        target_row = row;
                        break;
                    }
                }

                if (cell_vis[r][target_row] > 0) {
                    cell_raw[r][target_row] += " ";
                    cell_vis[r][target_row] += 1;
                }
                cell_raw[r][target_row] += color_abbr;
                cell_vis[r][target_row] += vis_len;
            }

            auto pad_cell = [](string raw, int vis_len) {
                string res = " " + raw;
                int spaces = 16 - vis_len;
                if (spaces > 0) res.append(spaces, ' ');
                return res;
            };

            string r_top[12], r_mid[12], r_bot[12];
            string b = "                 ";
            for (int r = 0; r < 12; r++) {
                if (cell_vis[r][2] > 0) {
                    r_top[r] = pad_cell(cell_raw[r][0], cell_vis[r][0]);
                    r_mid[r] = pad_cell(cell_raw[r][1], cell_vis[r][1]);
                    r_bot[r] = pad_cell(cell_raw[r][2], cell_vis[r][2]);
                } else {
                    r_top[r] = b;
                    r_mid[r] = pad_cell(cell_raw[r][0], cell_vis[r][0]);
                    r_bot[r] = pad_cell(cell_raw[r][1], cell_vis[r][1]);
                }
            }

            auto center_text = [](string s, int width) {
                int vis_len = 0;
                for (char c : s) if ((c & 0xC0) != 0x80) vis_len++;
                int pad_l = (width - vis_len) / 2;
                int pad_r = width - vis_len - pad_l;
                if (pad_l < 0) pad_l = 0; if (pad_r < 0) pad_r = 0;
                return string(pad_l, ' ') + s + string(pad_r, ' ');
            };

            string sep = "+-----------------+-----------------+-----------------+-----------------+";
            string center_gap = "                                   ";

            printf("\n[%s]\n", telugu_mode ? "రాశి చక్రం (D1)" : "RASI CHART (D1)");
            printf("%s\n", sep.c_str());
            printf("|%s|%s|%s|%s|\n", r_top[11].c_str(), r_top[0].c_str(), r_top[1].c_str(), r_top[2].c_str());
            printf("|%s|%s|%s|%s|\n", r_mid[11].c_str(), r_mid[0].c_str(), r_mid[1].c_str(), r_mid[2].c_str());
            printf("|%s|%s|%s|%s|\n", r_bot[11].c_str(), r_bot[0].c_str(), r_bot[1].c_str(), r_bot[2].c_str());
            printf("%s\n", sep.c_str());
            printf("|%s|%s|%s|\n", r_top[10].c_str(), center_gap.c_str(), r_top[3].c_str());

            string title1 = telugu_mode ? "రాశి చక్రం" : "RASI CHART";
            string title2 = "(D1)";
            printf("|%s|%s|%s|\n", r_mid[10].c_str(), center_text(title1, 35).c_str(), r_mid[3].c_str());
            printf("|%s|%s|%s|\n", r_bot[10].c_str(), center_text(title2, 35).c_str(), r_bot[3].c_str());

            printf("+-----------------+                                   +-----------------+\n");
            printf("|%s|                                   |%s|\n", r_top[9].c_str(), r_top[4].c_str());
            printf("|%s|                                   |%s|\n", r_mid[9].c_str(), r_mid[4].c_str());
            printf("|%s|                                   |%s|\n", r_bot[9].c_str(), r_bot[4].c_str());
            printf("%s\n", sep.c_str());
            printf("|%s|%s|%s|%s|\n", r_top[8].c_str(), r_top[7].c_str(), r_top[6].c_str(), r_top[5].c_str());
            printf("|%s|%s|%s|%s|\n", r_mid[8].c_str(), r_mid[7].c_str(), r_mid[6].c_str(), r_mid[5].c_str());
            printf("|%s|%s|%s|%s|\n", r_bot[8].c_str(), r_bot[7].c_str(), r_bot[6].c_str(), r_bot[5].c_str());
            printf("%s\n", sep.c_str());
        }
    }
void print_varga_positions_and_grid(int v_num, string varga_str, int v_lagna, int* v_planets) {
        const char* rashi_lords_te_local[] = {"కుజ", "శుక్ర", "బుధ", "చంద్ర", "సూర్య", "బుధ", "శుక్ర", "కుజ", "గురు", "శని", "శని", "గురు"};

        // 1. Planet Positions Table
        if (html_mode) {
            string pos_title = telugu_mode ? (varga_str + " గ్రహ స్థితులు") : (varga_str + " Planet Positions");
            printf("<h3 style='color: var(--accent); margin-top: 20px; margin-bottom: 10px;'>%s</h3>", pos_title.c_str());
            printf("<table class='data-table'><tr>");
            if (v_num == 1) {
                printf("<th>%s</th><th>%s</th><th>%s</th><th>%s</th><th>%s</th><th>%s</th></tr>\n", 
                       telugu_mode ? "గ్రహం" : "Planet", telugu_mode ? "డిగ్రీలు" : "Degrees", telugu_mode ? "రాశి" : "Rashi", telugu_mode ? "నక్షత్రం" : "Nakshatra", telugu_mode ? "పాదం" : "Pada", telugu_mode ? "అధిపతి" : "Lord");
            } else {
                printf("<th>%s</th><th>%s</th><th>%s</th><th>%s</th></tr>\n", 
                       telugu_mode ? "గ్రహం" : "Planet", telugu_mode ? "డిగ్రీలు" : "Degrees", telugu_mode ? "రాశి" : "Rashi", telugu_mode ? "అధిపతి" : "Lord");
            }
        } else {
            if (telugu_mode) printf("\n[%s గ్రహ స్థితులు]\n", varga_str.c_str());
            else printf("\n[%s PLANET POSITIONS]\n", varga_str.c_str());
            
            printf("-------------------------------------------------------------------------------------------------\n");
            if (v_num == 1) {
                if (telugu_mode) printf("%-12s | %-12s | %-18s | %-22s | %-5s | %-10s\n", "గ్రహం", "డిగ్రీలు", "రాశి", "నక్షత్రం", "పాదం", "అధిపతి");
                else printf("%-10s | %-12s | %-15s | %-20s | %-5s | %-10s\n", "Planet", "Degrees", "Rashi", "Nakshatra", "Pada", "Lord");
            } else {
                if (telugu_mode) printf("%-12s | %-12s | %-18s | %-10s\n", "గ్రహం", "డిగ్రీలు", "రాశి", "అధిపతి");
                else printf("%-10s | %-12s | %-15s | %-10s\n", "Planet", "Degrees", "Rashi", "Lord");
            }
            printf("-------------------------------------------------------------------------------------------------\n");
        }

        for (int i = 0; i <= 9; i++) {
            int rashi = v_planets[i];
            int p_lord_idx = -1;
            for(int p=1; p<=7; p++) {
                if (rashi_lords[rashi] == string(p_names_full[p])) { p_lord_idx = p; break; }
            }
            string p_lord_name = p_lord_idx != -1 ? (telugu_mode ? get_planet_name(p_lord_idx) : p_names_full[p_lord_idx]) : (telugu_mode ? rashi_lords_te_local[rashi] : rashi_lords[rashi]);
            string p_name = (i == 0) ? (telugu_mode ? "లగ్నం" : "Lagna") : (telugu_mode ? get_planet_name(i) : p_names_full[i]);
            string r_name = telugu_mode ? te_rashi_names[rashi] : rashi_names[rashi];

            double deg_in_d1 = fmod(planet_lons[i], 30.0);
            double v_deg = 0.0;
            
            if (v_num == 30) {
                int base_rashi = (int)(planet_lons[i] / 30.0);
                if (base_rashi % 2 == 0) { // Even Signs
                    if (deg_in_d1 < 5.0) v_deg = (deg_in_d1 / 5.0) * 30.0;
                    else if (deg_in_d1 < 10.0) v_deg = ((deg_in_d1 - 5.0) / 5.0) * 30.0;
                    else if (deg_in_d1 < 18.0) v_deg = ((deg_in_d1 - 10.0) / 8.0) * 30.0;
                    else if (deg_in_d1 < 25.0) v_deg = ((deg_in_d1 - 18.0) / 7.0) * 30.0;
                    else v_deg = ((deg_in_d1 - 25.0) / 5.0) * 30.0;
                } else { // Odd Signs
                    if (deg_in_d1 < 5.0) v_deg = (deg_in_d1 / 5.0) * 30.0;
                    else if (deg_in_d1 < 12.0) v_deg = ((deg_in_d1 - 5.0) / 7.0) * 30.0;
                    else if (deg_in_d1 < 20.0) v_deg = ((deg_in_d1 - 12.0) / 8.0) * 30.0;
                    else if (deg_in_d1 < 25.0) v_deg = ((deg_in_d1 - 20.0) / 5.0) * 30.0;
                    else v_deg = ((deg_in_d1 - 25.0) / 5.0) * 30.0;
                }
            } else {
                v_deg = fmod(planet_lons[i] * v_num, 30.0);
            }
            
            char v_deg_str[16];
            snprintf(v_deg_str, sizeof(v_deg_str), "%02d° %02d' %02d\"", (int)v_deg, (int)((v_deg - (int)v_deg) * 60), (int)((((v_deg - (int)v_deg) * 60) - (int)((v_deg - (int)v_deg) * 60)) * 60));

            if (v_num == 1) {
                int nak_idx = (int)(planet_lons[i] / (360.0 / 27.0));
                int pada = (int)((planet_lons[i] - (nak_idx * (360.0 / 27.0))) / ((360.0 / 27.0) / 4.0)) + 1;
                string n_name = telugu_mode ? te_nak_names[nak_idx] : nak_names[nak_idx];
                
                if (html_mode) {
                    printf("<tr><td><b>%s</b></td><td>%s</td><td>%s</td><td>%s</td><td>%d</td><td>%s</td></tr>\n", 
                           p_name.c_str(), v_deg_str, r_name.c_str(), n_name.c_str(), pada, p_lord_name.c_str());
                } else {
                    if (telugu_mode) printf("%-12s | %-12s | %-18s | %-22s | %-5d | %-10s\n", p_name.c_str(), v_deg_str, r_name.c_str(), n_name.c_str(), pada, p_lord_name.c_str());
                    else printf("%-10s | %-12s | %-15s | %-20s | %-5d | %-10s\n", p_name.c_str(), v_deg_str, r_name.c_str(), n_name.c_str(), pada, p_lord_name.c_str());
                }
            } else {
                if (html_mode) {
                    printf("<tr><td><b>%s</b></td><td>%s</td><td>%s</td><td>%s</td></tr>\n", p_name.c_str(), v_deg_str, r_name.c_str(), p_lord_name.c_str());
                } else {
                    if (telugu_mode) printf("%-12s | %-12s | %-18s | %-10s\n", p_name.c_str(), v_deg_str, r_name.c_str(), p_lord_name.c_str());
                    else printf("%-10s | %-12s | %-15s | %-10s\n", p_name.c_str(), v_deg_str, r_name.c_str(), p_lord_name.c_str());
                }
            }
        }
        
        if (html_mode) printf("</table>\n");
        else printf("-------------------------------------------------------------------------------------------------\n");

        if (html_mode) {
            auto get_planets = [&](int rashi) -> string {
                string res = "";
                const char* p_colors[] = {
                    "#f1c40f", "#ff6b81", "#ffffff", "#e84118", "#2ed573", 
                    "#f1c40f", "#ff9ff3", "#1e90ff", "#a29bfe", "#ced6e0", "#3498db"
                };

                if (v_lagna == rashi) {
                    res += "<span style='color:" + string(p_colors[0]) + ";'>" + (telugu_mode ? "లగ్న" : "Asc") + "</span> ";
                }
                for (int i = 1; i <= 9; i++) {
                    if (v_planets[i] == rashi) {
                        res += "<span style='color:" + string(p_colors[i]) + ";'>" + get_short_planet(i) + "</span> ";
                    }
                }
                if (!res.empty() && res.back() == ' ') res.pop_back();
                return res;
            };

            string grid_title = telugu_mode ? (varga_str + " రాశి చక్రం") : (varga_str + " Rasi Chart");
            printf("<h3 style='color: var(--accent); margin-top: 25px; margin-bottom: 10px;'>%s</h3>", grid_title.c_str());
            printf("<table class='rasi-table'>");
            printf("<tr><td><div style='font-weight:bold; font-size:1.05em; letter-spacing:0.5px;'>%s</div></td><td><div style='font-weight:bold; font-size:1.05em; letter-spacing:0.5px;'>%s</div></td><td><div style='font-weight:bold; font-size:1.05em; letter-spacing:0.5px;'>%s</div></td><td><div style='font-weight:bold; font-size:1.05em; letter-spacing:0.5px;'>%s</div></td></tr>", 
                get_planets(11).c_str(), get_planets(0).c_str(), get_planets(1).c_str(), get_planets(2).c_str());
            printf("<tr><td><div style='font-weight:bold; font-size:1.05em; letter-spacing:0.5px;'>%s</div></td><td colspan='2' rowspan='2' class='rasi-center'><b>%s</b></td><td><div style='font-weight:bold; font-size:1.05em; letter-spacing:0.5px;'>%s</div></td></tr>", 
                get_planets(10).c_str(), telugu_mode ? (varga_str + "<br>చక్రం").c_str() : (varga_str + "<br>CHART").c_str(), get_planets(3).c_str());
            printf("<tr><td><div style='font-weight:bold; font-size:1.05em; letter-spacing:0.5px;'>%s</div></td><td><div style='font-weight:bold; font-size:1.05em; letter-spacing:0.5px;'>%s</div></td></tr>", 
                get_planets(9).c_str(), get_planets(4).c_str());
            printf("<tr><td><div style='font-weight:bold; font-size:1.05em; letter-spacing:0.5px;'>%s</div></td><td><div style='font-weight:bold; font-size:1.05em; letter-spacing:0.5px;'>%s</div></td><td><div style='font-weight:bold; font-size:1.05em; letter-spacing:0.5px;'>%s</div></td><td><div style='font-weight:bold; font-size:1.05em; letter-spacing:0.5px;'>%s</div></td></tr>", 
                get_planets(8).c_str(), get_planets(7).c_str(), get_planets(6).c_str(), get_planets(5).c_str());
            printf("</table>\n");
        } else {
            string p_abbr[11] = {"As", "Su", "Mo", "Ma", "Me", "Ju", "Ve", "Sa", "Ra", "Ke", "Vx"};
            string ansi_colors[11] = {
                "\033[1;36m", "\033[1;31m", "\033[1;37m", "\033[1;31m", "\033[1;32m", 
                "\033[1;33m", "\033[1;37m", "\033[1;34m", "\033[1;35m", "\033[1;35m", "\033[1;36m"
            };

            int p_counts[12] = {0};
            string r_line1[12], r_line2[12];
            int vis1[12] = {0}, vis2[12] = {0};
            for(int r=0; r<12; r++) { r_line1[r] = ""; r_line2[r] = ""; }

            for(int p=0; p<=10; p++) { 
                int r = (p==0) ? v_lagna : v_planets[p];
                if (p == 10 && v_num != 1) continue; // Only draw Vertex in D1
                
                string en_abbr = telugu_mode ? te_short_p_names[p] : p_abbr[p];
                if(p==0) en_abbr = telugu_mode ? "లగ్న" : "As";
                if(p==10) en_abbr = telugu_mode ? "వర్టె" : "Vx";
                
                string color_abbr = ansi_colors[p] + en_abbr + "\033[0m";
                int vis_len = 0; for(char c : en_abbr) if((c & 0xC0) != 0x80) vis_len++;
                
                if (p_counts[r] < 3) {
                    if (p_counts[r] > 0) { r_line1[r] += " "; vis1[r]++; }
                    r_line1[r] += color_abbr; vis1[r] += vis_len;
                } else {
                    if (p_counts[r] > 3) { r_line2[r] += " "; vis2[r]++; }
                    r_line2[r] += color_abbr; vis2[r] += vis_len;
                }
                p_counts[r]++;
            }

            auto pad_cell = [](string raw, int vis_len) {
                string res = " " + raw; 
                int spaces = 16 - vis_len; 
                if (spaces > 0) res.append(spaces, ' ');
                return res;
            };

            for(int r=0; r<12; r++) {
                r_line1[r] = pad_cell(r_line1[r], vis1[r]);
                r_line2[r] = pad_cell(r_line2[r], vis2[r]);
            }

            auto center_text = [](string s, int width) {
                int vis_len = 0;
                for(char c : s) if((c & 0xC0) != 0x80) vis_len++;
                int pad_l = (width - vis_len) / 2;
                int pad_r = width - vis_len - pad_l;
                if(pad_l < 0) pad_l = 0; if(pad_r < 0) pad_r = 0;
                return string(pad_l, ' ') + s + string(pad_r, ' ');
            };

            string sep = "+-----------------+-----------------+-----------------+-----------------+";
            string b = "                 "; // 17 spaces
            string center_gap = "                                   "; // 35 spaces

            printf("\n[%s %s]\n", varga_str.c_str(), telugu_mode ? "రాశి చక్రం" : "CHART");
            printf("%s\n", sep.c_str());
            printf("|%s|%s|%s|%s|\n", b.c_str(), b.c_str(), b.c_str(), b.c_str());
            printf("|%s|%s|%s|%s|\n", r_line1[11].c_str(), r_line1[0].c_str(), r_line1[1].c_str(), r_line1[2].c_str());
            printf("|%s|%s|%s|%s|\n", r_line2[11].c_str(), r_line2[0].c_str(), r_line2[1].c_str(), r_line2[2].c_str());
            printf("%s\n", sep.c_str());
            printf("|%s|%s|%s|\n", b.c_str(), center_gap.c_str(), b.c_str());
            
            string title1 = varga_str + " CHART";
            if (telugu_mode) title1 = varga_str + " చక్రం";
            string title2 = ""; 
            
            printf("|%s|%s|%s|\n", r_line1[10].c_str(), center_text(title1, 35).c_str(), r_line1[3].c_str());
            printf("|%s|%s|%s|\n", r_line2[10].c_str(), center_text(title2, 35).c_str(), r_line2[3].c_str());
            
            printf("+-----------------+                                   +-----------------+\n");
            printf("|%s|                                   |%s|\n", b.c_str(), b.c_str());
            printf("|%s|                                   |%s|\n", r_line1[9].c_str(), r_line1[4].c_str());
            printf("|%s|                                   |%s|\n", r_line2[9].c_str(), r_line2[4].c_str());
            printf("%s\n", sep.c_str());
            printf("|%s|%s|%s|%s|\n", b.c_str(), b.c_str(), b.c_str(), b.c_str());
            printf("|%s|%s|%s|%s|\n", r_line1[8].c_str(), r_line1[7].c_str(), r_line1[6].c_str(), r_line1[5].c_str());
            printf("|%s|%s|%s|%s|\n", r_line2[8].c_str(), r_line2[7].c_str(), r_line2[6].c_str(), r_line2[5].c_str());
            printf("%s\n", sep.c_str());
        }
    }
	
	// =========================================================================
    // PHASE 1: INTERPRETATION ENGINE (D1 OUTCOMES + VARGA FATE)
    // =========================================================================

void analyze_chart(string varga_str, bool skip_grid = false) {
        int v_num = 1;
        if (varga_str.length() > 1 && varga_str[0] == 'D') v_num = stoi(varga_str.substr(1));

        int v_lagn_rasi = get_varga(v_num, planet_lons[0]);
        int v_planets[10];
        for(int i=0; i<10; i++) v_planets[i] = get_varga(v_num, planet_lons[i]);

        if (html_mode) {
            printf("<h2 style='margin-top: 20px; margin-bottom: 15px; color: var(--accent); border-bottom: 1px solid var(--border); padding-bottom: 5px;'>%s CHART ANALYSIS (Lagna: %s)</h2>", varga_str.c_str(), telugu_mode ? te_rashi_names[v_lagn_rasi] : rashi_names[v_lagn_rasi]);
        } else {
            printf("\n================================================================================\n");
            if (telugu_mode) printf("=== %s చక్ర విశ్లేషణ (లగ్నం: %s) ===\n", varga_str.c_str(), te_rashi_names[v_lagn_rasi]);
            else printf("=== %s CHART ANALYSIS (Lagna: %s) ===\n", varga_str.c_str(), rashi_names[v_lagn_rasi]);
            printf("================================================================================\n");
        }
        
        // --- NEW: INJECT PLANET POSITIONS AND GRID BEFORE ANALYSIS ---
        if (!skip_grid) {
            print_varga_positions_and_grid(v_num, varga_str, v_lagn_rasi, v_planets);
        }

        if (v_num == 1) {
            analyze_general_personality();
            analyze_yogas(v_planets, v_lagn_rasi);
            analyze_doshas(v_planets, v_lagn_rasi);
            analyze_placements(v_planets, v_lagn_rasi);
            analyze_lordships(v_lagn_rasi, v_planets);
            analyze_auspiciousness(v_lagn_rasi, v_planets);            
            analyze_conjunctions(v_planets, v_lagn_rasi);
            analyze_final_outcomes(v_lagn_rasi, v_planets);
        } else {
            analyze_varga_synthesis(v_num, planet_rashis[0], v_lagn_rasi, planet_rashis, v_planets);
            analyze_varga_fate(v_num, v_lagn_rasi, v_planets);
            analyze_lordships(v_lagn_rasi, v_planets); 
            analyze_conjunctions(v_planets, v_lagn_rasi);
        }
    }
void analyze_lordships(int lagna_rasi, int* p_rasi) {
        if (html_mode) {
            printf("<h3 style='color: var(--accent); margin-top: 25px; margin-bottom: 10px;'>%s</h3>", telugu_mode ? "భావ ఆధిపత్యాలు (పరాశర పద్ధతిలో ఫలితాలు)" : "Bhava Lordships (Specific BPHS House Interpretations)");
            printf("<div style='display: grid; gap: 10px; grid-template-columns: repeat(auto-fit, minmax(300px, 1fr));'>");
        } else {
            if (telugu_mode) printf("\n[భావ ఆధిపత్యాలు (పరాశర పద్ధతిలో ఫలితాలు)]\n");
            else printf("\n[BHAVA LORDSHIPS (Specific BPHS House Interpretations)]\n");
        }
        
        for (int h = 1; h <= 12; h++) {
            int house_rashi = (lagna_rasi + h - 1) % 12;
            string lord_name = rashi_lords[house_rashi];
            
            int p_idx = -1;
            for (int i = 1; i <= 7; i++) { 
                if (string(p_names_full[i]) == lord_name) { p_idx = i; break; }
            }
            
            if (p_idx != -1) {
                int placed_h = (p_rasi[p_idx] - lagna_rasi + 12) % 12 + 1;
                
                if (html_mode) {
                    printf("<div style='background: #1e1e24; padding: 15px; border-radius: 6px; border: 1px solid var(--border);'>");
                    printf("<b style='color: #3498db;'>%s</b><br>", telugu_mode ? (to_string(h) + "వ భావ అధిపతి (" + get_planet_name(p_idx) + ") " + to_string(placed_h) + "వ భావంలో ఉన్నాడు.").c_str() : ("Lord of House " + to_string(h) + " (" + lord_name + ") is in House " + to_string(placed_h) + ".").c_str());
                    printf("<span style='font-size: 14px; color:#aaa; display:block; margin-top:5px;'>%s</span>", telugu_mode ? te_get_lord_in_house_text(h, placed_h).c_str() : get_lord_in_house_text(h, placed_h).c_str());
                    printf("</div>\n");
                } else {
                    if (telugu_mode) {
                        printf("  - %dవ భావ అధిపతి (%s) %dవ భావంలో ఉన్నాడు.\n", h, get_planet_name(p_idx).c_str(), placed_h);
                        printf("    * విశ్లేషణ: %s\n", te_get_lord_in_house_text(h, placed_h).c_str());
                    } else {
                        printf("  - Lord of House %d (%s) is placed in House %d.\n", h, lord_name.c_str(), placed_h);
                        printf("    * Synthesis: %s\n", get_lord_in_house_text(h, placed_h).c_str());
                    }
                }
            }
        }
        if (html_mode) printf("</div>\n");
    }

// =========================================================================
    // SHODASHAVARGA VIMSOPAKA BALA DEBUG TABLE (JHORA VERIFICATION)
    // =========================================================================
    void print_vimsopaka_shodashavarga_debug(const int* p_rasi) const {
        if (json_mode) return;

        static const int v_nums[16] = {1, 2, 3, 4, 7, 9, 10, 12, 16, 20, 24, 27, 30, 40, 45, 60};
        static const char* v_labels[16] = {
            "D1  Rashi",         "D2  Hora",          "D3  Drekkana",      "D4  Chaturthamsha",
            "D7  Saptamsha",     "D9  Navamsha",      "D10 Dashamsha",     "D12 Dwadashamsha",
            "D16 Shodashamsha",  "D20 Vimshamsha",    "D24 Chaturvimsha",  "D27 Saptavimsha",
            "D30 Trimshamsha",   "D40 Khavedamsha",   "D45 Akshavedamsha", "D60 Shashtiamsha"
        };

        // Exact BPHS Ch. 7 weight tables (each row sums to 20.0)
        static const double wt_shad[16]    = {6.0, 2.0, 4.0, 0.0, 0.0, 5.0, 0.0, 2.0, 0.0, 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0};
        static const double wt_sapta[16]   = {5.0, 2.0, 3.0, 0.0, 2.5, 4.5, 0.0, 2.0, 0.0, 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0};
        static const double wt_dasa[16]    = {3.0, 1.5, 1.5, 0.0, 1.5, 1.5, 1.5, 1.5, 1.5, 0.0, 0.0, 0.0, 1.5, 0.0, 0.0, 5.0};
        static const double wt_shodasa[16] = {3.5, 1.0, 1.0, 0.5, 0.5, 3.0, 0.5, 0.5, 2.0, 0.5, 0.5, 0.5, 1.0, 0.5, 0.5, 4.0};

        static const char* p_short[8] = {"", "Su", "Mo", "Ma", "Me", "Ju", "Ve", "Sa"};

        // 1. D1 PANCHADHA MAITRI VERIFICATION MATRIX (7x7)
        if (html_mode) {
            printf("<h2 style='color: var(--accent); margin-top: 30px; border-bottom: 1px solid var(--border); padding-bottom: 5px;'>%s</h2>\n",
                   telugu_mode ? "పంచధా మైత్రి & షోడశవర్గ వింశోపక బల పరిశీలన (JHora Verification)"
                               : "SHODASHAVARGA VIMSOPAKA BALA BREAKDOWN (JHORA VERIFICATION)");
            printf("<h3 style='color: #ccc; margin-top: 15px;'>1. D1 Panchadha Maitri Matrix (Row Planet &rarr; Column Lord)</h3>\n");
            printf("<table class='data-table'><tr><th>Planet \\ Lord</th>");
            for (int l = 1; l <= 7; l++) printf("<th>%s</th>", p_names_full[l]);
            printf("</tr>\n");
            for (int p = 1; p <= 7; p++) {
                printf("<tr><td><b>%s</b></td>", telugu_mode ? get_planet_name(p).c_str() : p_names_full[p]);
                for (int l = 1; l <= 7; l++) {
                    if (p == l) {
                        printf("<td style='color:#3498db; font-weight:bold;'>Own (20)</td>");
                    } else {
                        int pm = get_panchadha_score(p, l, p_rasi);
                        const char* lbl = (pm >= 2) ? "AM (18)" : (pm == 1) ? "M (15)" : (pm == 0) ? "S (10)" : (pm == -1) ? "Sh (7)" : "ASh (5)";
                        const char* col = (pm >= 2) ? "#2ecc71" : (pm == 1) ? "#a3e4d7" : (pm == 0) ? "#ccc" : (pm == -1) ? "#e67e22" : "#e74c3c";
                        printf("<td style='color:%s;'>%s</td>", col, lbl);
                    }
                }
                printf("</tr>\n");
            }
            printf("</table>\n");
        } else {
            printf("\n========================================================================================================\n");
            printf("=== SHODASHAVARGA VIMSOPAKA BALA DEBUG (D1-D60 VERIFICATION FOR JAGANNATHA HORA) ===\n");
            printf("========================================================================================================\n");
            printf("[1. D1 PANCHADHA MAITRI MATRIX (Row Planet -> Column Lord | Points out of 20)]\n");
            printf("--------------------------------------------------------------------------------------------------------\n");
            printf("%-10s | %-10s | %-10s | %-10s | %-10s | %-10s | %-10s | %-10s\n",
                   "Planet", "Surya", "Chandra", "Mangal", "Budha", "Guru", "Shukra", "Shani");
            printf("--------------------------------------------------------------------------------------------------------\n");
            for (int p = 1; p <= 7; p++) {
                printf("%-10s", p_names_full[p]);
                for (int l = 1; l <= 7; l++) {
                    if (p == l) {
                        printf(" | %-10s", "Own (20)");
                    } else {
                        int pm = get_panchadha_score(p, l, p_rasi);
                        const char* lbl = (pm >= 2) ? "AM  (18)" : (pm == 1) ? "M   (15)" : (pm == 0) ? "S   (10)" : (pm == -1) ? "Sh  (7)" : "ASh (5)";
                        printf(" | %-10s", lbl);
                    }
                }
                printf("\n");
            }
            printf("--------------------------------------------------------------------------------------------------------\n");
        }

        double sum_shad[8] = {0}, sum_sapta[8] = {0}, sum_dasa[8] = {0}, sum_shodasa[8] = {0};

        // 2. PER-PLANET 16-VARGA BREAKDOWN (D1 THROUGH D60)
        for (int p = 1; p <= 7; p++) {
            string p_label = telugu_mode ? get_planet_name(p) : string(p_names_full[p]);

            if (html_mode) {
                printf("<h3 style='color: var(--accent); margin-top: 22px;'>%s &mdash; 16 Shodashavargas (D1&ndash;D60)</h3>\n", p_label.c_str());
                printf("<table class='data-table'><tr><th>Varga</th><th>Weight</th><th>Sign</th><th>Lord</th><th>Panchadha</th><th>Scale</th><th>Points</th></tr>\n");
            } else {
                printf("\n[2.%d %s (%s) — 16 SHODASHAVARGAS (D1-D60)]\n", p, p_names_full[p], p_short[p]);
                printf("--------------------------------------------------------------------------------------------------------\n");
                printf("%-19s | %-6s | %-12s | %-9s | %-15s | %-7s | %-8s\n",
                       "Varga", "Weight", "Sign", "Lord", "Panchadha", "Scale", "Points");
                printf("--------------------------------------------------------------------------------------------------------\n");
            }

            double wt_check = 0.0;
            for (int i = 0; i < 16; i++) {
                int vr     = get_varga(v_nums[i], planet_lons[p]);
                int r_lord = get_rashi_lord(vr);
                int pts_20 = get_vimsopaka_points_20(p, r_lord, p_rasi);

                const char* rel_en = (pts_20 == 20) ? "Own (Swakshetra)" :
                                     (pts_20 == 18) ? "Adhi-Mitra"       :
                                     (pts_20 == 15) ? "Mitra"            :
                                     (pts_20 == 10) ? "Sama"             :
                                     (pts_20 == 7)  ? "Shatru"           : "Adhi-Shatru";
                const char* col    = (pts_20 == 20) ? "#3498db" :
                                     (pts_20 == 18) ? "#2ecc71" :
                                     (pts_20 == 15) ? "#a3e4d7" :
                                     (pts_20 == 10) ? "#cccccc" :
                                     (pts_20 == 7)  ? "#e67e22" : "#e74c3c";

                double mult = pts_20 / 20.0;
                double w16  = wt_shodasa[i];
                double pts  = w16 * mult;

                sum_shad[p]    += wt_shad[i]  * mult;
                sum_sapta[p]   += wt_sapta[i] * mult;
                sum_dasa[p]    += wt_dasa[i]  * mult;
                sum_shodasa[p] += pts;
                wt_check       += w16;

                char scale_buf[16];
                snprintf(scale_buf, sizeof(scale_buf), "%2d/20", pts_20);

                const char* sign_str = telugu_mode ? te_rashi_names[vr] : rashi_names[vr];
                string lord_str = telugu_mode ? get_planet_name(r_lord) : string(p_names_full[r_lord]);

                if (html_mode) {
                    printf("<tr><td>%s</td><td>%.1f</td><td>%s</td><td>%s</td><td style='color:%s; font-weight:bold;'>%s</td><td>%s</td><td><b>%.3f</b></td></tr>\n",
                           v_labels[i], w16, sign_str, lord_str.c_str(), col, rel_en, scale_buf, pts);
                } else {
                    printf("%-19s | %6.1f | %-12s | %-9s | %-15s | %-7s | %8.3f\n",
                           v_labels[i], w16, rashi_names[vr], p_names_full[r_lord], rel_en, scale_buf, pts);
                }
            }

            double pct = (sum_shodasa[p] / 20.0) * 100.0;
            if (html_mode) {
                printf("<tr style='background:#262630;'><td><b>TOTAL</b></td><td><b>%.1f</b></td><td colspan='4' style='text-align:right;'><b>Shodashavarga Vimsopaka (%.1f%%)</b></td><td><b style='color:#f1c40f;'>%.2f / 20</b></td></tr>\n",
                       wt_check, pct, sum_shodasa[p]);
                printf("</table>\n");
            } else {
                printf("--------------------------------------------------------------------------------------------------------\n");
                printf("%-19s | %6.1f | %-41s | %8.3f  (%.2f / 20 | %.1f%%)\n",
                       "TOTAL SHODASHAVARGA", wt_check, "", sum_shodasa[p], sum_shodasa[p], pct);
                printf("--------------------------------------------------------------------------------------------------------\n");
            }
        }

        // 3. ALL 4 BPHS VIMSOPAKA SCHEMES SUMMARY (JHORA SIDE-BY-SIDE CHECK)
        if (html_mode) {
            printf("<h3 style='color: var(--accent); margin-top: 25px;'>3. All 4 BPHS Vimsopaka Schemes Summary (Out of 20.00)</h3>\n");
            printf("<table class='data-table'><tr><th>Planet</th><th>Shadvarga (6)</th><th>Saptavarga (7)</th><th>Dashavarga (10)</th><th>Shodashavarga (16)</th><th>Shodashavarga %%</th></tr>\n");
            for (int p = 1; p <= 7; p++) {
                printf("<tr><td><b>%s</b></td><td>%.2f</td><td>%.2f</td><td>%.2f</td><td><b style='color:#f1c40f;'>%.2f</b></td><td>%.1f%%</td></tr>\n",
                       telugu_mode ? get_planet_name(p).c_str() : p_names_full[p],
                       sum_shad[p], sum_sapta[p], sum_dasa[p], sum_shodasa[p], (sum_shodasa[p] / 20.0) * 100.0);
            }
            printf("</table>\n");
        } else {
            printf("\n[3. ALL 4 BPHS VIMSOPAKA SCHEMES SUMMARY (OUT OF 20.00)]\n");
            printf("--------------------------------------------------------------------------------------------------------\n");
            printf("%-10s | %-15s | %-16s | %-16s | %-19s | %-8s\n",
                   "Planet", "Shadvarga (6)", "Saptavarga (7)", "Dashavarga (10)", "Shodashavarga (16)", "Percent");
            printf("--------------------------------------------------------------------------------------------------------\n");
            for (int p = 1; p <= 7; p++) {
                printf("%-10s | %15.2f | %16.2f | %16.2f | %19.2f | %6.1f%%\n",
                       p_names_full[p], sum_shad[p], sum_sapta[p], sum_dasa[p], sum_shodasa[p], (sum_shodasa[p] / 20.0) * 100.0);
            }
            printf("--------------------------------------------------------------------------------------------------------\n");
        }
    }

    // =========================================================================
    // SHASHTIAMSHA (D60) DEITIES TABLE (BPHS CH. 6 SHLOKAS 35-42 / JHORA)
    // =========================================================================
    struct D60DeityResult {
        int amsha_num;          // 1..60 classical BPHS deity index
        int part_idx;           // 0..59 half-degree segment within Rashi
        int d60_rashi;          // 0..11 D60 sign
        const char* name_en;
        const char* name_te;
        const char* meaning_en;
        bool is_benefic;        // true = Shubha (33), false = Krura (27)
    };

    D60DeityResult get_d60_deity(double lon) const {
        struct D60Entry {
            const char* name_en;
            const char* name_te;
            bool is_benefic;
            const char* meaning_en;
        };

        static const D60Entry d60_table[60] = {
            {"Ghora",          "ఘోర",          false, "Fierce, intense karmic strain"},          //  1
            {"Rakshasa",       "రాక్షస",       false, "Harsh drive, demonic/unruly impulse"},    //  2
            {"Deva",           "దేవ",          true,  "Divine grace, dharmic alignment"},        //  3
            {"Kubera",         "కుబేర",        true,  "Wealth stewardship, prosperity"},         //  4
            {"Yaksha",         "యక్ష",         true,  "Hidden resources, protective spirit"},    //  5
            {"Kinnara",        "కిన్నర",       true,  "Artistry, music, aesthetic charm"},       //  6
            {"Bhrashta",       "భ్రష్ట",       false, "Fall from path, moral lapse"},            //  7
            {"Kulaghna",       "కులఘ్న",       false, "Lineage friction, family burden"},        //  8
            {"Garala",         "గరళ",          false, "Poison, bitterness, toxic strife"},       //  9
            {"Vahni",          "వహ్ని",        false, "Consuming fire, volatile energy"},        // 10
            {"Maya",           "మాయ",          false, "Illusion, deception, obscured truth"},    // 11
            {"Purishaka",      "పురీషక",       false, "Impurity, restless discontent"},          // 12
            {"Apampati",       "అపాంపతి",      true,  "Lord of waters, emotional abundance"},    // 13
            {"Marutwan",       "మరుత్వాన్",    true,  "Wind deity, swift force & vitality"},     // 14
            {"Kala",           "కాల",          false, "Time's severity, karmic reckoning"},      // 15
            {"Sarpa",          "సర్ప",         false, "Serpentine intrigue, hidden venom"},      // 16
            {"Amrita",         "అమృత",         true,  "Immortal nectar, rejuvenation"},          // 17
            {"Indu",           "ఇందు",         true,  "Lunar serenity, nourishment"},            // 18
            {"Mridu",          "మృదు",         true,  "Soft, gentle, harmonious nature"},        // 19
            {"Komala",         "కోమల",         true,  "Tender, refined, graceful"},              // 20
            {"Heramba",        "హేరంబ",        true,  "Ganesha, obstacle remover"},              // 21
            {"Brahma",         "బ్రహ్మ",       true,  "Creative intellect, Vedic wisdom"},       // 22
            {"Vishnu",         "విష్ణు",       true,  "Preservation, order, sustenance"},        // 23
            {"Maheshwara",     "మహేశ్వర",      true,  "Shiva, supreme spiritual power"},         // 24
            {"Deva",           "దేవ",          true,  "Luminous, auspicious protection"},        // 25
            {"Ardra",          "ఆర్ద్ర",       true,  "Moist, compassionate, renewal"},          // 26
            {"Kalinasha",      "కలినాశ",       true,  "Destroyer of strife and discord"},        // 27
            {"Kshitishwara",   "క్షితీశ్వర",    true,  "Lord of earth, authority, leadership"},   // 28
            {"Kamalakara",     "కమలాకర",       true,  "Lotus pond, beauty & auspiciousness"},    // 29
            {"Gulika",         "గుళిక",        false, "Saturn's son, chronic karmic weight"},    // 30
            {"Mrityu",         "మృత్యు",       false, "Mortality, sudden endings/crises"},       // 31
            {"Kala",           "కాల",          false, "Unforgiving time, severe trials"},        // 32
            {"Davagni",        "దావాగ్ని",     false, "Forest fire, sudden destructive heat"},   // 33
            {"Ghora",          "ఘోర",          false, "Dreadful, extreme friction"},             // 34
            {"Yama",           "యమ",           false, "Strict karmic justice, austerity"},       // 35
            {"Kantaka",        "కంటక",         false, "Thorn, persistent sharp obstacles"},      // 36
            {"Sudha",          "సుధ",          true,  "Pure nectar, healing & longevity"},       // 37
            {"Amrita",         "అమృత",         true,  "Ambrosia, enduring merit"},               // 38
            {"Purnachandra",   "పూర్ణచంద్ర",   true,  "Full Moon, radiance & fulfillment"},      // 39
            {"Vishadagdha",    "విషదగ్ధ",      false, "Burned by venom, sharp affliction"},      // 40
            {"Kulanasha",      "కులనాశ",       false, "Ruin of clan, lineage disruption"},       // 41
            {"Vamshakshaya",   "వంశక్షయ",      false, "Decay of lineage, hereditary strain"},    // 42
            {"Utpata",         "ఉత్పాత",       false, "Calamity, sudden upheaval"},              // 43
            {"Kala",           "కాల",          false, "Karmic restriction, hard lessons"},       // 44
            {"Saumya",         "సౌమ్య",        true,  "Gentle, auspicious, balanced"},           // 45
            {"Komala",         "కోమల",         true,  "Delicate, pleasant, cultured"},           // 46
            {"Sheetala",       "శీతల",         true,  "Cool, soothing, composed"},               // 47
            {"Karaladamshtra", "కరాళదంష్ట్ర",  false, "Fierce fangs, harsh confrontation"},      // 48
            {"Chandramukhi",   "చంద్రముఖి",    true,  "Moon-faced, charm & grace"},              // 49
            {"Praveena",       "ప్రవీణ",       true,  "Skilled, adept, master of craft"},        // 50
            {"Kalapavaka",     "కాలపావక",      false, "Fire of dissolution, intense burnout"},   // 51
            {"Dandayudha",     "దండాయుధ",      false, "Staff of punishment, harsh authority"},   // 52
            {"Nirmala",        "నిర్మల",       true,  "Spotless, pure integrity"},               // 53
            {"Saumya",         "సౌమ్య",        true,  "Benevolent, serene disposition"},         // 54
            {"Krura",          "క్రూర",        false, "Cruel, severe, unyielding"},              // 55
            {"Atisheetala",    "అతిశీతల",      true,  "Deeply calming, tranquil grace"},         // 56
            {"Amrita",         "అమృత",         true,  "Nectar of merit, divine support"},        // 57
            {"Payodhi",        "పయోధి",        true,  "Ocean of milk, vast abundance"},          // 58
            {"Bhramana",       "భ్రమణ",        false, "Wandering, instability, restlessness"},   // 59
            {"Chandrarekha",   "చంద్రరేఖ",     true,  "Crescent Moon, luminous blessing"}        // 60
        };

        double norm = fmod(lon, 360.0);
        if (norm < 0.0) norm += 360.0;
        if (norm >= 360.0) norm = 0.0;

        int rashi = static_cast<int>(norm / 30.0);
        if (rashi < 0)  rashi = 0;
        if (rashi > 11) rashi = 11;

        double deg = norm - (rashi * 30.0);
        if (deg < 0.0) deg = 0.0;

        int part = static_cast<int>((deg * 60.0) / 30.0);
        if (part < 0)  part = 0;
        if (part > 59) part = 59;

        // Odd signs (Mesha=0, Mithuna=2, ...) count 0..59; Even signs reverse 59..0
        bool is_odd   = (rashi % 2 == 0);
        int deity_idx = is_odd ? part : (59 - part);
        int d60_sign  = (rashi + part) % 12;

        const D60Entry& e = d60_table[deity_idx];
        return {deity_idx + 1, part, d60_sign, e.name_en, e.name_te, e.meaning_en, e.is_benefic};
    }

    void print_d60_deity_table() const {
        if (json_mode) return;

        int shubha_cnt = 0, krura_cnt = 0;

        if (html_mode) {
            printf("<h2 style='color: var(--accent); margin-top: 30px; border-bottom: 1px solid var(--border); padding-bottom: 5px;'>%s</h2>\n",
                   telugu_mode ? "షష్ట్యంశ (D60) దేవతలు & శుభ/క్రూర విశ్లేషణ (BPHS Ch. 6)"
                               : "SHASHTIAMSHA (D60) DEITIES & BENEFIC / MALEFIC CLASSIFICATION (BPHS CH. 6)");
            printf("<table class='data-table'><tr><th>%s</th><th>%s</th><th>%s</th><th>%s</th><th>%s</th><th>%s</th><th>%s</th></tr>\n",
                   telugu_mode ? "గ్రహం" : "Planet",
                   telugu_mode ? "రాశి స్థానం (D1)" : "D1 Position",
                   telugu_mode ? "D60 రాశి" : "D60 Sign",
                   telugu_mode ? "అంశ #" : "D60 #",
                   telugu_mode ? "షష్ట్యంశ దేవత" : "Shashtiamsha Deity",
                   telugu_mode ? "స్వభావం" : "Nature",
                   telugu_mode ? "సూచన" : "Karmic Theme");
        } else {
            printf("\n========================================================================================================================\n");
            printf("=== %s ===\n",
                   telugu_mode ? "షష్ట్యంశ (D60) దేవతలు & శుభ/క్రూర వర్గీకరణ (BPHS CH. 6)"
                               : "SHASHTIAMSHA (D60) DEITIES & BENEFIC / MALEFIC CLASSIFICATION (BPHS CH. 6)");
            printf("========================================================================================================================\n");
            printf("%-10s | %-18s | %-11s | %-5s | %-16s | %-16s | %s\n",
                   telugu_mode ? "గ్రహం" : "Planet",
                   telugu_mode ? "D1 స్థానం" : "D1 Position",
                   telugu_mode ? "D60 రాశి" : "D60 Sign",
                   "#",
                   telugu_mode ? "దేవత" : "D60 Deity",
                   telugu_mode ? "స్వభావం" : "Nature",
                   telugu_mode ? "సూచన" : "Karmic Theme");
            printf("------------------------------------------------------------------------------------------------------------------------\n");
        }

        for (int i = 0; i <= 9; i++) {
            double lon = planet_lons[i];
            int r = planet_rashis[i];
            double deg = fmod(lon + 360.0, 30.0);
            int d = static_cast<int>(deg);
            int m = static_cast<int>((deg - d) * 60.0);
            int s = static_cast<int>(round(((deg - d) * 60.0 - m) * 60.0));
            if (s >= 60) { s -= 60; m += 1; }
            if (m >= 60) { m -= 60; d += 1; }
            if (d >= 30) { d -= 30; r = (r + 1) % 12; }

            D60DeityResult res = get_d60_deity(lon);
            if (i >= 1) {
                if (res.is_benefic) shubha_cnt++;
                else krura_cnt++;
            }

            char pos_buf[48];
            snprintf(pos_buf, sizeof(pos_buf), "%02d°%02d'%02d\" %s",
                     d, m, s, telugu_mode ? te_short_rashi[r] : short_rashi[r]);

            string p_name = (i == 0) ? (telugu_mode ? "లగ్నం" : "Lagna")
                                     : (telugu_mode ? get_planet_name(i) : string(p_names_full[i]));
            const char* d60_sign_str = telugu_mode ? te_rashi_names[res.d60_rashi] : rashi_names[res.d60_rashi];
            const char* deity_str    = telugu_mode ? res.name_te : res.name_en;
            const char* nat_str      = res.is_benefic
                                     ? (telugu_mode ? "శుభ (Benefic)" : "Shubha (Benefic)")
                                     : (telugu_mode ? "క్రూర (Malefic)" : "Krura (Malefic)");

            if (html_mode) {
                const char* col = res.is_benefic ? "#2ecc71" : "#e74c3c";
                printf("<tr><td><b>%s</b></td><td>%s</td><td>%s</td><td>#%02d</td><td><b>%s</b></td><td style='color:%s; font-weight:bold;'>%s</td><td>%s</td></tr>\n",
                       p_name.c_str(), pos_buf, d60_sign_str, res.amsha_num, deity_str, col, nat_str, res.meaning_en);
            } else {
                const char* ansi = res.is_benefic ? "\033[1;32m" : "\033[1;31m";
                printf("%-10s | %-18s | %-11s | #%02d   | %-16s | %s%-16s\033[0m | %s\n",
                       p_name.c_str(), pos_buf, d60_sign_str, res.amsha_num, deity_str, ansi, nat_str, res.meaning_en);
            }
        }

        if (html_mode) {
            printf("</table>\n");
            printf("<p style='color:#888; font-size:13px; margin-top:6px;'>Navagraha Balance (Sun&ndash;Ketu): <b style='color:#2ecc71;'>%d Shubha</b> / <b style='color:#e74c3c;'>%d Krura</b> &nbsp;|&nbsp; Odd signs: 1&rarr;60, Even signs: 60&rarr;1 (BPHS Ch. 6). Lagna D60 shifts every ~2 minutes.</p>\n",
                   shubha_cnt, krura_cnt);
        } else {
            printf("------------------------------------------------------------------------------------------------------------------------\n");
            printf("Navagraha Balance (Sun-Ketu): %d Shubha (Benefic) / %d Krura (Malefic) | Odd: 1->60, Even: 60->1 (BPHS Ch. 6)\n",
                   shubha_cnt, krura_cnt);
            printf("Note: Lagna D60 changes roughly every 2 minutes of birth time; verify birth time before relying on Lagna D60.\n");
        }
    }

void analyze_auspiciousness(int lagna_rasi, int* p_rasi) {
        if (!json_mode) {
            if (html_mode) {
                printf("<h2 style='margin-top: 30px; margin-bottom: 10px; color: var(--accent);'>%s</h2>",
                       telugu_mode ? "సమగ్ర గ్రహ విశ్లేషణ (8-Step Engine)" : "Comprehensive Planetary Matrix (8-Step Engine)");
                printf("<table class='data-table' style='margin-top: 0;'><tr>");
                printf("<th>%s</th><th>%s</th><th>%s</th><th>%s</th></tr>",
                       telugu_mode ? "గ్రహం" : "Graha",
                       telugu_mode ? "బలం/ఉద్దేశ్యం" : "Power/Intent",
                       telugu_mode ? "స్థితి (Status)" : "Status",
                       telugu_mode ? "పరిహార విధానం" : "Remedy Phase");
            } else {
                if (telugu_mode) {
                    printf("\n[సమగ్ర గ్రహ శుభ/అశుభ & పరిహార విశ్లేషణ (8-STEP AUSPICIOUSNESS MATRIX)]\n");
                    printf("----------------------------------------------------------------------------------------------------------------------\n");
                    printf("%-10s | %-15s | %-35s | %-45s\n", "గ్రహం", "బలం/ఉద్దేశ్యం", "స్థితి", "పరిహార విధానం");
                } else {
                    printf("\n[COMPREHENSIVE PLANETARY MATRIX (8-STEP ENGINE)]\n");
                    printf("----------------------------------------------------------------------------------------------------------------------\n");
                    printf("%-8s | %-15s | %-35s | %-45s\n", "Graha", "Power / Intent", "Status", "Remedy Phase");
                }
                printf("----------------------------------------------------------------------------------------------------------------------\n");
            }
        }

        // --- GLOBAL CONSTANTS ---
        int natal_mo_nak = static_cast<int>(norm_lon_360(planet_lons[2]) / (40.0 / 3.0)) % 27;

        static const int ex_signs[8]  = {-1, 0, 1, 9, 5, 3, 11, 6};
        static const int deb_signs[8] = {-1, 6, 7, 3, 11, 9, 5, 0};
        static const int own_1[8]     = {-1, 4, 3, 0, 2, 8, 1, 9};
        static const int own_2[8]     = {-1, 4, 3, 7, 5, 11, 6, 10};

        // --- GEOMETRIC HELPER LAMBDAS ---
        auto is_kendra_from = [](int r1, int r2) {
            int d = (r1 - r2 + 12) % 12 + 1;
            return (d == 1 || d == 4 || d == 7 || d == 10);
        };
        auto is_dusthana_from = [](int r1, int r2) {
            int d = (r1 - r2 + 12) % 12 + 1;
            return (d == 6 || d == 8 || d == 12);
        };
        auto has_drishti = [&](int p_source, int r_target) {
            int src_r = p_rasi[p_source];
            int d = (r_target - src_r + 12) % 12 + 1;
            if (d == 7) return true;
            if (p_source == 3 && (d == 4 || d == 8)) return true;
            if (p_source == 5 && (d == 5 || d == 9)) return true;
            if (p_source == 7 && (d == 3 || d == 10)) return true;
            return false;
        };

        // --- JAIMINI ATMAKARAKA / AMATYAKARAKA (7-Planet Scheme) ---
        vector<pair<int, double>> jaimini_deg;
        for (int i = 1; i <= 7; i++) {
            double deg = fmod(norm_lon_360(planet_lons[i]), 30.0);
            jaimini_deg.push_back({i, deg});
        }
        sort(jaimini_deg.begin(), jaimini_deg.end(),
             [](const pair<int, double>& a, const pair<int, double>& b) { return a.second > b.second; });
        int atmakaraka   = jaimini_deg[0].first;
        int amatyakaraka = jaimini_deg[1].first;

        // --- EXACT YOGI / SAHAYOGI (DUPLICATE YOGI) / AVAYOGI (Seshadri Iyer / JHora) ---
        double yogi_point = norm_lon_360(planet_lons[1] + planet_lons[2] + (280.0 / 3.0));
        int y_nak_idx = static_cast<int>(yogi_point / (40.0 / 3.0));
        if (y_nak_idx >= 27) y_nak_idx = 26;
        int ay_nak_idx = (y_nak_idx + 14) % 27; // Exact +186°40' (+14 Nakshatras)

        static const int lord_map[9] = {9, 6, 1, 2, 3, 8, 5, 7, 4};
        int yogi_planet     = lord_map[y_nak_idx % 9];
        int avayogi_planet  = lord_map[ay_nak_idx % 9];
        int sahayogi_planet = get_rashi_lord(static_cast<int>(yogi_point / 30.0) % 12);

        // --- FALLBACK ISHTA / KASHTA PHALA (used only if ShadbalaEngine::calculate was not called yet) ---
        double p_uchcha[8] = {0}, p_ishta[8] = {0}, p_kashta[8] = {0};
        static const double exaltation_deg[7] = {10.0, 33.0, 298.0, 165.0, 95.0, 357.0, 200.0};

        for (int i = 0; i < 7; i++) {
            int p = i + 1;
            double dist_ex = std::abs(norm_lon_360(planet_lons[p]) - exaltation_deg[i]);
            if (dist_ex > 180.0) dist_ex = 360.0 - dist_ex;
            p_uchcha[p] = (180.0 - dist_ex) / 3.0;

            double cheshta = 30.0;
            if (p != 1 && p != 2) {
                double elongation = std::abs(norm_lon_360(planet_lons[p]) - norm_lon_360(planet_lons[1]));
                if (elongation > 180.0) elongation = 360.0 - elongation;
                cheshta = (elongation / 180.0) * 60.0;
            }
            if (cheshta == 0.0) cheshta = 30.0;

            p_ishta[p]  = std::sqrt(p_uchcha[p] * cheshta);
            p_kashta[p] = std::sqrt((60.0 - p_uchcha[p]) * (60.0 - cheshta));
        }

        // ========================================================
        // PRE-PASS: SPEED, LATITUDE, COMBUSTION, VIMSOPAKA & MALEFIC FLAGS (1..7)
        // Ensures cross-planet yogas read finalized values without loop-order bugs.
        // ========================================================
        double vimsopaka_raw_scores[8] = {0.0};
        bool   is_retro_all[8]         = {false};
        bool   is_combust_all[8]       = {false};
        double sun_sep_all[8]          = {0.0};
        double max_orb_all[8]          = {0.0};
        double p_lat[8]                = {0.0};

        static const int    pre_se_map[8]     = {-1, SE_SUN, SE_MOON, SE_MARS, SE_MERCURY, SE_JUPITER, SE_VENUS, SE_SATURN};
        // Exact BPHS Ch. 7 Shodashavarga weights (Sum = 20.0; D30 = 1.0, D60 = 4.0)
        static const double pre_vargas_16[16] = {3.5, 1.0, 1.0, 0.5, 0.5, 3.0, 0.5, 0.5, 2.0, 0.5, 0.5, 0.5, 1.0, 0.5, 0.5, 4.0};
        static const int    pre_v_nums[16]    = {1, 2, 3, 4, 7, 9, 10, 12, 16, 20, 24, 27, 30, 40, 45, 60};

        double sun_lon_norm = norm_lon_360(planet_lons[1]);

        for (int p = 1; p <= 7; p++) {
            double xx[6]; char serr[256];
            swe_calc_ut(tjd_ut, pre_se_map[p], iflag | SEFLG_SPEED, xx, serr);
            p_lat[p]        = xx[1]; // Ecliptic latitude (+North / -South) for Graha Yuddha
            is_retro_all[p] = (xx[3] < 0.0) && (p != 1 && p != 2);

            if (p != 1) {
                double sep = std::abs(norm_lon_360(planet_lons[p]) - sun_lon_norm);
                if (sep > 180.0) sep = 360.0 - sep;
                sun_sep_all[p] = sep;

                double max_orb = (p == 2) ? 12.0 :
                                 (p == 3) ? 17.0 :
                                 (p == 4) ? (is_retro_all[4] ? 12.0 : 14.0) :
                                 (p == 5) ? 11.0 :
                                 (p == 6) ? (is_retro_all[6] ? 8.0 : 10.0) : 15.0;
                max_orb_all[p]    = max_orb;
                is_combust_all[p] = (sep <= max_orb);
            }

            // Strict BPHS Ch. 7 Shodashavarga Vimsopaka Bala via centralized helper
            double vim_score = 0.0;
            for (int i = 0; i < 16; i++) {
                int vr     = get_varga(pre_v_nums[i], planet_lons[p]);
                int r_lord = get_rashi_lord(vr);
                double mult = get_vimsopaka_points_20(p, r_lord, p_rasi) / 20.0;
                vim_score += (pre_vargas_16[i] * mult);
            }
            vimsopaka_raw_scores[p] = vim_score;
        }

        // Global Moon Paksha & Conditional Malefic Budha (BPHS Ch. 3)
        double global_lunar_phase = norm_lon_360(planet_lons[2] - planet_lons[1]);
        bool   global_moon_is_mal = (global_lunar_phase < 60.0 || global_lunar_phase > 300.0);

        bool global_merc_is_mal = false;
        for (int k = 1; k <= 9; k++) {
            if (k == 4 || p_rasi[k] != p_rasi[4]) continue;
            if (k == 1 || k == 3 || k == 7 || k == 8 || k == 9 || (k == 2 && global_moon_is_mal)) {
                global_merc_is_mal = true;
                break;
            }
        }

        // ========================================================
        // GRAHA YUDDHA (PLANETARY WAR) — TARA GRAHAS (3..7), <= 1.0°
        // ========================================================
        int yuddha_status[8] = {0}; // +1 = Winner, -1 = Loser, 0 = None
        string yuddha_info_en[8], yuddha_info_te[8];

        for (int i = 3; i <= 7; i++) {
            for (int j = i + 1; j <= 7; j++) {
                double sep = std::abs(norm_lon_360(planet_lons[i]) - norm_lon_360(planet_lons[j]));
                if (sep > 180.0) sep = 360.0 - sep;

                if (sep <= 1.0) {
                    // Surya Siddhanta Ch. 7: Higher Northern Ecliptic Latitude wins; circular lower-lon tie-breaker
                    double signed_diff = fmod(planet_lons[j] - planet_lons[i] + 540.0, 360.0) - 180.0;
                    bool i_wins = (std::abs(p_lat[i] - p_lat[j]) > 1e-6)
                                ? (p_lat[i] > p_lat[j])
                                : (signed_diff > 0.0);
                    // Uncomment below to enforce BPHS lower-longitude rule instead of Northern Latitude:
                    // i_wins = (signed_diff > 0.0);

                    int winner = i_wins ? i : j;
                    int loser  = i_wins ? j : i;

                    if (yuddha_status[winner] != -1) yuddha_status[winner] = 1;
                    yuddha_status[loser] = -1;

                    char w_en[160], w_te[160], l_en[160], l_te[160];
                    snprintf(w_en, sizeof(w_en), "Graha Yuddha Winner (vs %s, %.2f°)", p_names_full[loser], sep);
                    snprintf(w_te, sizeof(w_te), "గ్రహ యుద్ధ విజయం (%s పై, %.2f°)", get_planet_name(loser).c_str(), sep);
                    snprintf(l_en, sizeof(l_en), "Graha Yuddha Loser (defeated by %s, %.2f°)", p_names_full[winner], sep);
                    snprintf(l_te, sizeof(l_te), "గ్రహ యుద్ధ ఓటమి (%s చేతిలో, %.2f°)", get_planet_name(winner).c_str(), sep);

                    yuddha_info_en[winner] = w_en; yuddha_info_te[winner] = w_te;
                    yuddha_info_en[loser]  = l_en; yuddha_info_te[loser]  = l_te;
                }
            }
        }

        // ========================================================
        // EXACT-LONGITUDE KALA SARPA / KALA AMRITA CHECK
        // ========================================================
        bool all_rahu_to_ketu = true;
        bool all_ketu_to_rahu = true;
        for (int i = 1; i <= 7; i++) {
            double arc = norm_lon_360(planet_lons[i] - planet_lons[8]);
            if (arc > 180.0 && arc < 360.0) all_rahu_to_ketu = false;
            if (arc > 0.0   && arc < 180.0) all_ketu_to_rahu = false;
        }
        bool has_kala_sarpa  = all_ketu_to_rahu && !all_rahu_to_ketu;
        bool has_kala_amrita = all_rahu_to_ketu && !all_ketu_to_rahu;

        bool ks_mitigated = false;
        if (has_kala_sarpa || has_kala_amrita) {
            bool guru_strong_kendra   = is_kendra_from(p_rasi[5], lagna_rasi) &&
                                        (p_rasi[5] == ex_signs[5] || p_rasi[5] == own_1[5] || p_rasi[5] == own_2[5]);
            bool shukra_strong_kendra = is_kendra_from(p_rasi[6], lagna_rasi) &&
                                        (p_rasi[6] == ex_signs[6] || p_rasi[6] == own_1[6] || p_rasi[6] == own_2[6]);
            bool guru_on_axis         = (p_rasi[5] == p_rasi[8] || p_rasi[5] == p_rasi[9]);
            if (guru_strong_kendra || shukra_strong_kendra || guru_on_axis) {
                ks_mitigated = true;
            }
        }

        struct PlanetEval {
            double power = 0.0;
            double intent = 0.0;
            string status_text;
            string remedy_text;
            vector<string> breakdown;
        };
        PlanetEval p_details[10];

        // ========================================================
        // CORE PHYSICAL PLANETS LOOP (SURYA TO SHANI: 1..7)
        // ========================================================
        for (int p = 1; p <= 7; p++) {
            double &pow  = p_details[p].power;
            double &intt = p_details[p].intent;

            auto add_pow = [&](double pts, string en_txt, string te_txt) {
                pow += pts;
                char buf[256];
                snprintf(buf, sizeof(buf), "%s (%s%.1f)", telugu_mode ? te_txt.c_str() : en_txt.c_str(), pts >= 0 ? "+" : "", pts);
                p_details[p].breakdown.push_back(string(buf) + " [Power]");
            };
            auto add_int = [&](double pts, string en_txt, string te_txt) {
                intt += pts;
                char buf[256];
                snprintf(buf, sizeof(buf), "%s (%s%.1f)", telugu_mode ? te_txt.c_str() : en_txt.c_str(), pts >= 0 ? "+" : "", pts);
                p_details[p].breakdown.push_back(string(buf) + " [Intent]");
            };
            auto add_over = [&](double pts, string en_txt, string te_txt) {
                pow += pts;
                char buf[256];
                snprintf(buf, sizeof(buf), "<b>%s (%s%.1f)</b>", telugu_mode ? te_txt.c_str() : en_txt.c_str(), pts >= 0 ? "+" : "", pts);
                p_details[p].breakdown.push_back(string(buf) + (pts < 0 ? " <b style='color:#e74c3c;'>[OVERRIDE]</b>" : " <b style='color:#f39c12;'>[OVERRIDE]</b>"));
            };

            int    r           = p_rasi[p];
            double deg         = fmod(norm_lon_360(planet_lons[p]), 30.0);
            int    h           = (r - lagna_rasi + 12) % 12 + 1;
            bool   in_dusthana = (h == 6 || h == 8 || h == 12);
            bool   is_retro    = is_retro_all[p];
            bool   is_combust  = is_combust_all[p];

            bool is_benefic_planet = (p == 5 || p == 6) ||
                                     (p == 2 && !global_moon_is_mal) ||
                                     (p == 4 && !global_merc_is_mal);

            // ==========================================
            // STEP 1 & 2: PURE BPHS VIMSOPAKA BALA (SHODASHAVARGA)
            // ==========================================
            double vim_score = vimsopaka_raw_scores[p];
            char v_buf[64];
            snprintf(v_buf, sizeof(v_buf), "Vimsopaka Bala [%.1f/20]", vim_score);

            if (vim_score >= 18.0)      add_pow(2.5,  v_buf, "పూర్ణ వింశోపక బలం");
            else if (vim_score >= 15.0) add_pow(1.5,  v_buf, "ఉత్కృష్ట వింశోపక బలం");
            else if (vim_score >= 10.0) add_pow(0.0,  v_buf, "మధ్యమ వింశోపక బలం");
            else if (vim_score >= 7.0)  add_pow(-1.5, v_buf, "అల్ప వింశోపక బలం");
            else                        add_pow(-2.5, v_buf, "కష్ట వింశోపక బలం");

            // ==========================================
            // STEP 2B: D1 DIGNITY, NEECHA BHANGA & PANCHADHA SHATRU (BPHS CH. 3)
            // ==========================================
            bool is_d1_exalt = false, is_d1_mt = false, is_d1_own = false;
            if (p == 2 && r == 1) {
                if (deg <= 3.0) is_d1_exalt = true;
                else is_d1_mt = true;
            } else if (p == 4 && r == 5) {
                if (deg <= 15.0)      is_d1_exalt = true;
                else if (deg <= 20.0) is_d1_mt = true;
                else                  is_d1_own = true;
            } else if (r == ex_signs[p]) {
                is_d1_exalt = true;
            } else {
                if (p == 1 && r == 4  && deg <= 20.0) is_d1_mt = true;
                if (p == 3 && r == 0  && deg <= 12.0) is_d1_mt = true;
                if (p == 5 && r == 8  && deg <= 10.0) is_d1_mt = true;
                if (p == 6 && r == 6  && deg <= 15.0) is_d1_mt = true;
                if (p == 7 && r == 10 && deg <= 20.0) is_d1_mt = true;
                if (!is_d1_mt && (r == own_1[p] || r == own_2[p])) is_d1_own = true;
            }

            if (is_d1_exalt)    add_pow(2.0, "D1 Exalted (Uchcha)", "రాశి ఉచ్చ స్థితి");
            else if (is_d1_mt)  add_pow(1.5, "D1 Moolatrikona", "మూలత్రికోణ స్థితి");
            else if (is_d1_own) add_pow(1.0, "D1 Own Sign (Swakshetra)", "స్వక్షేత్ర స్థితి");

            bool has_strong_dignity = (is_d1_exalt || is_d1_mt || is_d1_own);
            bool is_neecha          = (r == deb_signs[p]);

            if (is_neecha) {
                add_pow(-2.5, "Debilitated (Neecha)", "నీచ స్థితి");
                add_int(-1.5, "Debilitated (Neecha)", "నీచ స్థితి");

                int disp = get_rashi_lord(r);
                int disp_ex = -1;
                for (int i = 1; i <= 7; i++) { if (ex_signs[i] == r) disp_ex = i; }

                bool disp_in_kendra       = is_kendra_from(p_rasi[disp], lagna_rasi) || is_kendra_from(p_rasi[disp], p_rasi[2]);
                bool neecha_lord_exalted  = (p_rasi[disp] == ex_signs[disp]);
                bool exalt_lord_in_kendra = (disp_ex != -1) &&
                                            (is_kendra_from(p_rasi[disp_ex], lagna_rasi) || is_kendra_from(p_rasi[disp_ex], p_rasi[2]));

                if (disp_in_kendra || neecha_lord_exalted || exalt_lord_in_kendra) {
                    add_pow(2.0, "Neecha Bhanga (Cancellation)", "నీచ భంగం (రద్దు)");
                    add_int(1.5, "Neecha Bhanga (Cancellation)", "నీచ భంగం (రద్దు)");
                }
            } else if (!has_strong_dignity) {
                int d1_lord = get_rashi_lord(r);
                int pm = get_panchadha_score(p, d1_lord, p_rasi);
                if (pm == -2) {
                    add_pow(-1.5, "Adhi-Shatru Kshetra (Bitter Enemy Sign)", "అధిశత్రు క్షేత్రం");
                } else if (pm == -1) {
                    add_pow(-1.0, "Shatru Kshetra (Enemy Sign)", "శత్రు క్షేత్రం");
                }
            }

            // ==========================================
            // STEP 3: ORB-SCALED MAKE-OR-BREAK FILTERS (Overrides)
            // ==========================================
            // 3a. Gandanta scaled by exact distance from water-fire junction (0° / 30°)
            double g_dist = 99.0;
            if ((r == 3 || r == 7 || r == 11) && deg >= 26.6667) g_dist = 30.0 - deg;
            else if ((r == 0 || r == 4 || r == 8) && deg <= 3.3333) g_dist = deg;

            if (g_dist <= 3.3333) {
                double g_pen = 0.0;
                const char *g_tier_en = "", *g_tier_te = "";
                if (g_dist <= 1.0) {
                    g_pen = (p == 2) ? -3.5 : (has_strong_dignity ? -1.5 : -2.5);
                    g_tier_en = "Deep Core"; g_tier_te = "తీవ్ర";
                } else if (g_dist <= 2.0) {
                    g_pen = (p == 2) ? -2.0 : (has_strong_dignity ? -1.0 : -1.5);
                    g_tier_en = "Moderate"; g_tier_te = "మధ్యమ";
                } else {
                    g_pen = (p == 2) ? -1.0 : -0.5;
                    g_tier_en = "Mild Tail"; g_tier_te = "స్వల్ప";
                }
                char g_en[160], g_te[160];
                snprintf(g_en, sizeof(g_en), "Gandanta [%s, %.2f° from junction]", g_tier_en, g_dist);
                snprintf(g_te, sizeof(g_te), "గండాంత దోషం [%s, %.2f°]", g_tier_te, g_dist);
                add_over(g_pen, g_en, g_te);
            } else {
                add_over(0.0, "Gandanta Checked (Safe)", "గండాంత దోషం లేదు");
            }

            // 3b. Surya Siddhanta Combustion scaled by exact separation ratio
            if (p != 1) {
                if (is_combust) {
                    double ratio = sun_sep_all[p] / max_orb_all[p];
                    double c_pen = 0.0;
                    const char *c_tier_en = "", *c_tier_te = "";
                    if (ratio <= 0.25) {
                        c_pen = (p == 4) ? -1.5 : -3.0;
                        c_tier_en = "Deep"; c_tier_te = "తీవ్ర";
                    } else if (ratio <= 0.50) {
                        c_pen = (p == 4) ? -1.0 : -2.0;
                        c_tier_en = "Moderate"; c_tier_te = "మధ్యమ";
                    } else if (ratio <= 0.75) {
                        c_pen = (p == 4) ? -0.5 : -1.0;
                        c_tier_en = "Mild"; c_tier_te = "స్వల్ప";
                    } else {
                        c_pen = -0.5;
                        c_tier_en = "Edge"; c_tier_te = "అంచు";
                    }
                    char c_en[160], c_te[160];
                    snprintf(c_en, sizeof(c_en), "Combust [%s, %.2f° / %.0f° orb%s]",
                             c_tier_en, sun_sep_all[p], max_orb_all[p], (p == 4) ? ", Budha 50%" : "");
                    snprintf(c_te, sizeof(c_te), "అస్తంగత దోషం [%s, %.2f° / %.0f°]",
                             c_tier_te, sun_sep_all[p], max_orb_all[p]);
                    add_over(c_pen, c_en, c_te);
                } else {
                    add_over(0.0, "Combustion Checked (Safe)", "అస్తంగత దోషం లేదు");
                }
            }

            // 3c. Graha Yuddha (Surya Siddhanta Northern Latitude)
            if (p >= 3 && p <= 7) {
                if (yuddha_status[p] < 0)      add_over(-3.0, yuddha_info_en[p], yuddha_info_te[p]);
                else if (yuddha_status[p] > 0) add_over(1.0,  yuddha_info_en[p], yuddha_info_te[p]);
                else                           add_over(0.0,  "Graha Yuddha Checked (Safe)", "గ్రహ యుద్ధం లేదు");
            }

            // 3d. Marana Karaka Sthana (MKS)
            bool is_mks = (p == 1 && h == 12) || (p == 2 && h == 8) || (p == 3 && h == 7) ||
                          (p == 4 && (h == 4 || h == 7)) || (p == 5 && h == 3) ||
                          (p == 6 && h == 6) || (p == 7 && h == 1);
            if (is_mks) add_over(-3.0, "Marana Karaka Sthana (MKS)", "మారణ కారక స్థానం (MKS)");
            else        add_over(0.0,  "MKS Checked (Safe)", "MKS దోషం లేదు");

            // 3e. Shadbala Ratio Sanity Thresholds
            double sr = ShadbalaEngine::final_ratios[p];
            char sr_buf[160];
            if (sr > 0.0 && sr < 0.80) {
                add_pow(-1.0, "Weak Shadbala (<0.80)", "తక్కువ షడ్బలం (<0.80)");
                snprintf(sr_buf, sizeof(sr_buf), "%s: %.2f <b style='color:#e74c3c;'>[Counted: -1.0 Power]</b>",
                         telugu_mode ? "షడ్బల నిష్పత్తి" : "Shadbala Ratio", sr);
            } else if (sr >= 1.50) {
                add_pow(0.5, "Strong Shadbala (>=1.50)", "అధిక షడ్బలం (>=1.50)");
                snprintf(sr_buf, sizeof(sr_buf), "%s: %.2f <b style='color:#2ecc71;'>[Counted: +0.5 Power]</b>",
                         telugu_mode ? "షడ్బల నిష్పత్తి" : "Shadbala Ratio", sr);
            } else {
                snprintf(sr_buf, sizeof(sr_buf), "%s: %.2f <b style='color:#95a5a6;'>[Info - Not Counted]</b>",
                         telugu_mode ? "షడ్బల నిష్పత్తి" : "Shadbala Ratio", sr);
            }
            p_details[p].breakdown.push_back(string(sr_buf));

            // ==========================================
            // STEP 4: AVASTHA, DIGBALA, PUSHKARA & MRITYU BHAGA (Power)
            // ==========================================
            if (is_retro) {
                add_pow(2.0, "Retrograde (Vakra)", "వక్ర గమనం");
                if (is_benefic_planet) add_int(-0.5, "Retrograde Benefic (Internalized)", "వక్ర శుభ గ్రహం (అంతర్ముఖం)");
                else                   add_int(-2.0, "Retrograde Malefic", "వక్ర పాప గ్రహం");
            } else if (p != 1 && p != 2) {
                add_pow(0.0, "Direct Motion (Margi)", "రుజు గమనం");
            }

            if (p != atmakaraka) {
                bool is_odd = (r % 2 == 0);
                if (deg >= 24.0)      add_pow(is_odd ? -2.0 :  0.0, is_odd ? "Mrita Avastha (Dead)" : "Bala Avastha (Infant)", is_odd ? "మృత అవస్థ" : "బాల అవస్థ");
                else if (deg >= 18.0) add_pow(is_odd ? -1.0 : +1.0, is_odd ? "Vriddha Avastha (Old)" : "Kumara Avastha (Youth)", is_odd ? "వృద్ధ అవస్థ" : "కుమార అవస్థ");
                else if (deg >= 12.0) add_pow(+2.0, "Yuva Avastha (Prime)", "యువ అవస్థ");
                else if (deg >= 6.0)  add_pow(is_odd ? +1.0 : -1.0, is_odd ? "Kumara Avastha" : "Vriddha Avastha", is_odd ? "కుమార అవస్థ" : "వృద్ధ అవస్థ");
                else                  add_pow(is_odd ?  0.0 : -2.0, is_odd ? "Bala Avastha" : "Mrita Avastha", is_odd ? "బాల అవస్థ" : "మృత అవస్థ");
            } else {
                add_pow(0.0, "Avastha Ignored (Atmakaraka Exception)", "ఆత్మకారక మినహాయింపు");
            }

            int strong_h = (p == 1 || p == 3) ? 10 : (p == 2 || p == 6) ? 4 : (p == 4 || p == 5) ? 1 : 7;
            int d_dist = std::abs(h - strong_h);
            if (d_dist > 6) d_dist = 12 - d_dist;

            if (d_dist == 0) {
                if (in_dusthana) add_pow(0.0, "Digbala (Neutral - Dusthana)", "సాధారణ దిగ్బలం (దుస్థాన)");
                else             add_pow(2.0, "Digbala (High)", "పూర్ణ దిగ్బలం");
            } else if (d_dist == 1) {
                if (in_dusthana) add_pow(0.0, "Digbala (Neutral - Dusthana)", "సాధారణ దిగ్బలం (దుస్థాన)");
                else             add_pow(1.0, "Digbala (Medium)", "మధ్యస్థ దిగ్బలం");
            } else if (d_dist == 2) {
                add_pow(0.0, "Digbala (Neutral)", "సాధారణ దిగ్బలం");
            } else if (d_dist == 3 || d_dist == 4) {
                add_pow(-1.0, "Digbala (Low)", "తక్కువ దిగ్బలం");
            } else {
                add_pow(-1.5, "Digbala (Very Low)", "దిగ్బల హీనం");
            }

            // Centralized Pushkara Bhaga / Pushkara Navamsha & Mrityu Bhaga checks
            if (is_pushkara_bhaga(r, deg)) {
                add_pow(2.0, "Pushkara Bhaga", "పుష్కర భాగ");
            } else if (is_pushkara_navamsha(r, deg)) {
                add_pow(1.0, "Pushkara Navamsha", "పుష్కర నవాంశ");
            }

            if (is_mrityu_bhaga(p, r, deg)) {
                add_pow(-2.0, "Mrityu Bhaga (Fatal Deg)", "మృత్యు భాగ");
            }

            // ==========================================
            // STEP 5: INTENT LAYER (Live Shadbala Ishta/Kashta + Deferred Lordship/Placement + Kartari + Kemadruma + Tara + SAV)
            // ==========================================
            bool has_sb_ik = (ShadbalaEngine::final_ishta[p] > 0.0 || ShadbalaEngine::final_kashta[p] > 0.0);
            double ik_diff = has_sb_ik
                           ? (ShadbalaEngine::final_ishta[p] - ShadbalaEngine::final_kashta[p])
                           : (p_ishta[p] - p_kashta[p]);
            char ik_buf[160];
            snprintf(ik_buf, sizeof(ik_buf), "%s: %.1f <b style='color:#95a5a6;'>[Info - Not Counted]</b>",
                     telugu_mode ? "ఇష్ట/కష్ట ఫల నిష్పత్తి" : "Ishta/Kashta Variance", ik_diff);
            p_details[p].breakdown.push_back(string(ik_buf));

            int  lagnesh    = get_rashi_lord(lagna_rasi);
            bool is_lagnesh = (p == lagnesh);

            bool is_trine = false, is_kendra = false, is_dust = false, is_badh = false, is_mar = false;
            for (int hs = 1; hs <= 12; hs++) {
                int hr = (lagna_rasi + hs - 1) % 12;
                if (get_rashi_lord(hr) == p) {
                    if (hs == 1 || hs == 5 || hs == 9) is_trine = true;
                    if (hs == 1 || hs == 4 || hs == 7 || hs == 10) is_kendra = true;
                    if (hs == 6 || hs == 8 || hs == 12) is_dust = true;
                    if (hs == 2 || hs == 7) is_mar = true;

                    if (lagna_rasi % 3 == 0 && hs == 11) is_badh = true; // Chara: 11H
                    if (lagna_rasi % 3 == 1 && hs == 9)  is_badh = true; // Sthira: 9H
                    if (lagna_rasi % 3 == 2 && hs == 7)  is_badh = true; // Dual: 7H
                }
            }

            bool is_yogakaraka = (is_trine && is_kendra && !is_lagnesh);

            // 5a. Lordship Calculation (Deferred Addition + Pure VRY Gate + Badhaka Nuance)
            double lord_intent = 0.0;
            string lord_label_en = "", lord_label_te = "";
            bool has_pure_vry = (!is_lagnesh && is_dust && in_dusthana && !is_kendra && !is_trine && !is_combust && !is_mks && !is_neecha);

            if (is_lagnesh) {
                lord_intent = 3.0; lord_label_en = "Lagna Lord (Supreme Protector)"; lord_label_te = "లగ్నాధిపతి (రక్షకుడు)";
            } else if (has_pure_vry) {
                lord_intent = 2.0; lord_label_en = "Vipareeta Raja Yoga"; lord_label_te = "విపరీత రాజయోగం";
            } else {
                if (is_yogakaraka) { lord_intent = 3.0; lord_label_en = "Yogakaraka Lord"; lord_label_te = "యోగకారక ఆధిపత్యం"; }
                else if (is_trine) { lord_intent = 2.0; lord_label_en = "Trikona Lord";    lord_label_te = "త్రికోణాధిపతి"; }
                else if (is_kendra){ lord_intent = 1.0; lord_label_en = "Kendra Lord";     lord_label_te = "కేంద్రాధిపతి"; }

                if (is_mar) {
                    lord_intent -= 2.0;
                    if (lord_label_en.empty()) { lord_label_en = "Maraka Lord"; lord_label_te = "మారకాధిపతి"; }
                    else { lord_label_en += " (Maraka)"; lord_label_te += " (మారక)"; }
                }
                if (is_badh && !is_yogakaraka) {
                    lord_intent -= (is_trine ? 1.0 : 2.0);
                    if (lord_label_en.empty()) { lord_label_en = "Badhaka Lord (Obstruction)"; lord_label_te = "బాధకాధిపతి (అవరోధం)"; }
                    else { lord_label_en += " (Badhaka)"; lord_label_te += " (బాధక)"; }
                }
                if (is_dust) {
                    lord_intent -= 2.0;
                    if (lord_label_en.empty()) { lord_label_en = "Dusthana Lord"; lord_label_te = "దుస్థానాధిపతి"; }
                    else { lord_label_en += " (Dusthana Lord)"; lord_label_te += " (దుస్థానాధిపతి)"; }
                }
            }

            double lord_intent_added = 0.0;
            if (lord_intent != 0.0) {
                if (lord_label_en.empty()) { lord_label_en = "Functional Lordship"; lord_label_te = "భావ ఆధిపత్యం"; }
                lord_intent_added = lord_intent;
            }

            // 5b. Placement Calculation (Deferred Addition)
            double place_intent_added = 0.0;
            if (!in_dusthana) {
                double place_intent = 0.0;
                if (h == 1 || h == 5 || h == 9)       place_intent = 2.0;
                else if (h == 4 || h == 7 || h == 10) place_intent = 1.0;
                if (place_intent > 0.0) {
                    if (is_yogakaraka || is_trine || is_kendra) place_intent *= 0.5;
                    place_intent_added = place_intent;
                }
            } else {
                if (!has_pure_vry) place_intent_added = -2.0;
            }

            // 5c. Kartari Yoga (Strict Two-Sided Hemming + Internal Affliction Check)
            int r_2  = (r + 1) % 12;
            int r_12 = (r + 11) % 12;
            int m_2 = 0, b_2 = 0, m_12 = 0, b_12 = 0;
            int co_malefics = 0, co_benefics = 0;
            bool flank_benefic_debilitated = false;

            for (int i = 1; i <= 9; i++) {
                if (i == p) continue;
                bool is_m = (i == 1 || i == 3 || i == 7 || i == 8 || i == 9) ||
                            (i == 2 && global_moon_is_mal) || (i == 4 && global_merc_is_mal);
                bool is_b = (i == 5 || i == 6) ||
                            (i == 2 && !global_moon_is_mal) || (i == 4 && !global_merc_is_mal);

                if (p_rasi[i] == r_2) {
                    if (is_m) m_2++;
                    if (is_b) { b_2++; if (i <= 7 && p_rasi[i] == deb_signs[i]) flank_benefic_debilitated = true; }
                } else if (p_rasi[i] == r_12) {
                    if (is_m) m_12++;
                    if (is_b) { b_12++; if (i <= 7 && p_rasi[i] == deb_signs[i]) flank_benefic_debilitated = true; }
                } else if (p_rasi[i] == r) {
                    if (is_m) co_malefics++;
                    if (is_b) co_benefics++;
                }
            }

            bool true_papakartari   = (m_2 > 0 && m_12 > 0 && b_2 == 0 && b_12 == 0);
            bool true_shubhakartari = (b_2 > 0 && b_12 > 0 && m_2 == 0 && m_12 == 0);

            if (true_papakartari) {
                if (co_benefics > 0) add_int(-1.0, "Papakartari Yoga (Mitigated by Co-Benefic)", "పాపకర్తరి యోగం (శుభ యుతి ఉపశమనం)");
                else                 add_int(-2.0, "Papakartari Yoga (Hemmed by Malefics)", "పాపకర్తరి యోగం");
            } else if (true_shubhakartari) {
                if (co_malefics >= 2)                                   add_int(0.5, "Shubhakartari Yoga (Diluted - Malefic Cluster)", "శుభకర్తరి యోగం (పాప యుతి బలహీనం)");
                else if (co_malefics == 1 || flank_benefic_debilitated) add_int(1.0, "Shubhakartari Yoga (Partial - Mild Blemish)", "పాక్షిక శుభకర్తరి యోగం");
                else                                                    add_int(2.0, "Shubhakartari Yoga (Pure - Hemmed by Benefics)", "పూర్ణ శుభకర్తరి యోగం");
            }

            // 5d. Kemadruma Yoga & Classical Cancellation (Phaladeepika Ch. 6 / BPHS)
            if (p == 2) {
                bool has_flank = false;
                for (int i = 3; i <= 7; i++) {
                    int dist = (p_rasi[i] - r + 12) % 12 + 1;
                    if (dist == 2 || dist == 12) { has_flank = true; break; }
                }
                if (!has_flank) {
                    bool bhanga_moon_kendra = false, bhanga_lagna_kendra = false;
                    for (int i = 3; i <= 7; i++) {
                        if (is_kendra_from(p_rasi[i], r))          bhanga_moon_kendra  = true;
                        if (is_kendra_from(p_rasi[i], lagna_rasi)) bhanga_lagna_kendra = true;
                    }
                    bool bhanga_guru_drishti = has_drishti(5, r);
                    bool bhanga_strong_moon  = (r == ex_signs[2] || r == own_1[2]) && is_kendra_from(r, lagna_rasi);

                    if (bhanga_moon_kendra || bhanga_lagna_kendra || bhanga_guru_drishti || bhanga_strong_moon) {
                        add_pow(0.0,  "Kemadruma Bhanga (Cancelled via Kendra/Guru)", "కేమద్రుమ భంగం (కేంద్ర/గురు రద్దు)");
                        add_int(-0.5, "Kemadruma Bhanga (Mild Early Fluctuation)", "కేమద్రుమ భంగం (స్వల్ప ప్రభావం)");
                    } else {
                        add_pow(-2.0, "Kemadruma Yoga (Uncancelled Isolated Moon)", "కేమద్రుమ యోగం (ఏకాకి చంద్రుడు)");
                        add_int(-1.5, "Kemadruma Yoga (Uncancelled Isolated Moon)", "కేమద్రుమ యోగం (ఏకాకి చంద్రుడు)");
                    }
                } else {
                    add_pow(0.0, "Kemadruma Checked (Not Formed)", "కేమద్రుమ యోగం లేదు");
                }
            }

            // 5e. Tara Bala & Sarvashtakavarga (SAV)
            int nak_idx  = static_cast<int>(norm_lon_360(planet_lons[p]) / (40.0 / 3.0)) % 27;
            int tara_idx = (nak_idx - natal_mo_nak + 27) % 9;
            if (tara_idx == 2)      add_int(-2.0, "Vipat Tara (Danger)", "విపత్ తార");
            else if (tara_idx == 4) add_int(-1.5, "Pratyak Tara (Obstacles)", "ప్రత్యక్ తార");
            else if (tara_idx == 6) add_int(-2.5, "Vadha Tara (Destruction)", "వధ తార");
            else if (tara_idx == 1) add_int(2.0,  "Sampat Tara (Wealth)", "సంపత్ తార");

            int sav = sav_scores[r];
            if (sav < 25)       add_int(-1.5, "Weak SAV (<25 points)", "అష్టకవర్గ దోషం (<25 SAV)");
            else if (sav >= 28) add_int(1.5,  "Strong SAV (>=28 points)", "బలమైన అష్టకవర్గ (>=28 SAV)");

            // ==========================================
            // STEP 8: CLASSICAL YOGAS (Overrides / Additions)
            // ==========================================

            // B. Raja Yogas (Clean vs. Blemished Tracking + Non-Destructive Lordship Handling)
            bool has_clean_raja = false, has_clean_lagna_raja = false, has_blemished_raja = false;
            bool self_dust_taint = (!is_lagnesh && is_dust);

            for (int q = 1; q <= 7; q++) {
                if (p == q) continue;
                bool q_is_kl = false, q_is_tl = false, q_is_dust = false;
                bool q_is_lagnesh = (q == lagnesh);
                for (int hs = 1; hs <= 12; hs++) {
                    if (get_rashi_lord((lagna_rasi + hs - 1) % 12) == q) {
                        if (hs == 1 || hs == 4 || hs == 7 || hs == 10) q_is_kl = true;
                        if (hs == 1 || hs == 5 || hs == 9) q_is_tl = true;
                        if (hs == 6 || hs == 8 || hs == 12) q_is_dust = true;
                    }
                }
                bool q_dust_taint = (!q_is_lagnesh && q_is_dust);
                bool connected = (p_rasi[p] == p_rasi[q] || has_drishti(p, p_rasi[q]) || has_drishti(q, p_rasi[p]));
                if (!connected) continue;

                if ((is_kendra && q_is_tl) || (is_trine && q_is_kl)) {
                    if (!self_dust_taint && !q_dust_taint) has_clean_raja = true;
                    else has_blemished_raja = true;
                }
                if (is_lagnesh && (q_is_kl || q_is_tl)) {
                    if (!q_dust_taint) has_clean_lagna_raja = true;
                    else has_blemished_raja = true;
                }
            }

            bool forms_raja         = has_clean_raja || has_blemished_raja;
            bool forms_lagna_raja   = has_clean_lagna_raja;
            bool severe_raja_bhanga = (self_dust_taint && in_dusthana) ||
                                      (is_mks && is_combust) ||
                                      (is_neecha && in_dusthana);

            if ((forms_raja || forms_lagna_raja) && !severe_raja_bhanga) {
                bool low_vim = (vimsopaka_raw_scores[p] < 10.0);

                if (lord_intent_added < 0.0) {
                    // Malefic/Maraka/Badhaka/Dusthana lordships are NEVER erased by a Raja Yoga;
                    // keep real lordship & placement, and apply Raja Yoga as partial mitigation only.
                    add_int(lord_intent_added, lord_label_en, lord_label_te);
                    if (place_intent_added != 0.0) {
                        if (place_intent_added > 0.0) add_int(place_intent_added, "Placed in Kendra/Trikona", "కేంద్ర/త్రికోణ స్థితి");
                        else                          add_int(place_intent_added, "Placed in Dusthana", "దుస్థాన స్థితి");
                    }
                    double mit = (!in_dusthana && (has_clean_raja || has_clean_lagna_raja)) ? 1.0 : 0.5;
                    add_int(mit, "Raja Yoga Connection (Partial Mitigation)", "రాజయోగ సంబంధం (పాక్షిక ఉపశమనం)");
                } else if (is_lagnesh || is_yogakaraka) {
                    // Lagnesh & Yogakaraka keep full +3.0 lordship + placement, plus Raja Yoga synergy bonus
                    add_int(lord_intent_added, lord_label_en, lord_label_te);
                    if (place_intent_added != 0.0) {
                        if (place_intent_added > 0.0) add_int(place_intent_added, "Placed in Kendra/Trikona", "కేంద్ర/త్రికోణ స్థితి");
                        else                          add_int(place_intent_added, "Placed in Dusthana", "దుస్థాన స్థితి");
                    }
                    double syn = in_dusthana ? (has_strong_dignity ? 0.5 : 0.0)
                               : ((has_clean_raja || has_clean_lagna_raja) ? 1.5 : 0.5);
                    if (syn > 0.0) add_int(syn, "Raja Yoga Synergy (Lagnesh/Yogakaraka)", "రాజయోగ బలం (లగ్నాధిపతి/యోగకారక)");
                } else {
                    // Standard benefic/neutral Kendra or Trikona lord
                    p_details[p].breakdown.push_back("<i style='color:#7f8c8d;'>[Lordship & Placement merged into Raja Yoga]</i>");

                    if (in_dusthana) {
                        if (has_strong_dignity) add_int(1.5, "Raja Yoga in Dusthana (Own/Exalt Mitigated)", "దుస్థాన రాజయోగం (స్వ/ఉచ్చ బలం)");
                        else                    add_int(0.5, "Raja Yoga Bhanga (Placed in Dusthana)", "దుస్థాన రాజయోగ భంగం");
                    } else if (!has_clean_raja && !has_clean_lagna_raja) {
                        // Preserve Trikona placement floor (e.g. 9L+6L Guru placed in 5H Trikona)
                        double pts = (place_intent_added > 0.0) ? (1.5 + place_intent_added) : 1.5;
                        add_int(pts, "Raja Yoga (Dusthana Co-Lord Blemish)", "దుస్థాన ఆధిపత్య రాజయోగ భంగం");
                    } else if (low_vim && true_papakartari) {
                        add_int(1.0, "Raja Yoga Bhanga (Weak)", "రాజయోగ భంగం (బలహీన)");
                    } else {
                        string r_name_en = (has_clean_raja && has_clean_lagna_raja) ? "Lagna & Kendra-Trikona Raja Yoga" : (has_clean_lagna_raja ? "Lagna Raja Yoga" : "Kendra-Trikona Raja Yoga");
                        string r_name_te = (has_clean_raja && has_clean_lagna_raja) ? "లగ్న మరియు కేంద్ర-త్రికోణ రాజయోగం" : (has_clean_lagna_raja ? "లగ్న రాజయోగం" : "కేంద్ర-త్రికోణ రాజయోగం");
                        add_int(2.5, r_name_en, r_name_te);
                    }
                }
            } else {
                if (forms_raja || forms_lagna_raja) {
                    add_int(0.0, "Raja Yoga Cancelled (Dusthana/Affliction Bhanga)", "రాజయోగ భంగం (దుస్థాన/దోషం)");
                }
                if (lord_intent_added != 0.0) {
                    add_int(lord_intent_added, lord_label_en, lord_label_te);
                }
                if (place_intent_added != 0.0) {
                    if (place_intent_added > 0.0) add_int(place_intent_added, "Placed in Kendra/Trikona", "కేంద్ర/త్రికోణ స్థితి");
                    else                          add_int(place_intent_added, "Placed in Dusthana", "దుస్థాన స్థితి");
                }
            }

            // A. Pancha Mahapurusha (BPHS Ch. 75 — Monotonic Scoring + Combust/War Guard)
            if (p >= 3 && p <= 7 && is_kendra_from(r, lagna_rasi)) {
                if (r == ex_signs[p] || r == own_1[p] || r == own_2[p]) {
                    const char* mp_en = (p == 3) ? "Ruchaka" : (p == 4) ? "Bhadra" : (p == 5) ? "Hamsa" : (p == 6) ? "Malavya" : "Sasa";
                    const char* mp_te = (p == 3) ? "రుచక"   : (p == 4) ? "భద్ర"   : (p == 5) ? "హంస"   : (p == 6) ? "మాళవ్య"  : "శశ";

                    bool mp_war_loss = (yuddha_status[p] < 0);
                    bool mp_sun_node = (p_rasi[p] == p_rasi[1] || p_rasi[p] == p_rasi[8] || p_rasi[p] == p_rasi[9]);
                    bool active_raja = (forms_raja || forms_lagna_raja) && !severe_raja_bhanga;

                    if (is_combust || mp_war_loss) {
                        add_int(0.0, string(mp_en) + " Mahapurusha Bhanga (Combust/War)",
                                     string(mp_te) + " మహాపురుష భంగం (అస్తంగతం/యుద్ధం)");
                    } else if (vimsopaka_raw_scores[p] < 10.0) {
                        add_pow(0.5, string(mp_en) + " Mahapurusha (Weak Vargas)", string(mp_te) + " మహాపురుష (బలహీన వర్గ)");
                        add_int(0.5, string(mp_en) + " Mahapurusha (Weak Vargas)", string(mp_te) + " మహాపురుష యోగం (బలహీన)");
                    } else if (mp_sun_node) {
                        add_pow(1.0, string(mp_en) + " Mahapurusha (Diluted - Sun/Node)", string(mp_te) + " మహాపురుష (సూర్య/రాహుకేతు యుతి)");
                        add_int(0.5, string(mp_en) + " Mahapurusha (Diluted)", string(mp_te) + " మహాపురుష యోగం (పాక్షికం)");
                    } else {
                        add_pow(1.5, string(mp_en) + " Mahapurusha Yoga", string(mp_te) + " మహాపురుష యోగం");
                        add_int(active_raja ? 1.0 : 1.5, string(mp_en) + " Mahapurusha Yoga", string(mp_te) + " మహాపురుష యోగం");
                    }
                }
            }

            // C. Dhana Yogas (2L, 5L, 11L — Maraka/Badhaka do NOT cancel Dhana Yoga)
            bool is_2 = false, is_5 = false, is_11 = false;
            for (int hs = 1; hs <= 12; hs++) {
                if (get_rashi_lord((lagna_rasi + hs - 1) % 12) == p) {
                    if (hs == 2)  is_2  = true;
                    if (hs == 5)  is_5  = true;
                    if (hs == 11) is_11 = true;
                }
            }
            bool forms_dhana = false;
            if (is_2 || is_5 || is_11) {
                for (int q = 1; q <= 7; q++) {
                    if (p == q) continue;
                    bool q_is_2 = false, q_is_5 = false, q_is_11 = false;
                    for (int hs = 1; hs <= 12; hs++) {
                        if (get_rashi_lord((lagna_rasi + hs - 1) % 12) == q) {
                            if (hs == 2)  q_is_2  = true;
                            if (hs == 5)  q_is_5  = true;
                            if (hs == 11) q_is_11 = true;
                        }
                    }
                    if ((is_2 && q_is_11) || (is_11 && q_is_2) || (is_2 && q_is_5) || (is_5 && q_is_2) || (is_5 && q_is_11) || (is_11 && q_is_5)) {
                        if (p_rasi[p] == p_rasi[q] || has_drishti(p, p_rasi[q]) || has_drishti(q, p_rasi[p])) {
                            forms_dhana = true;
                            break;
                        }
                    }
                }
            }
            if (forms_dhana) {
                bool dhana_weak = in_dusthana || is_mks || is_neecha || (vimsopaka_raw_scores[p] < 10.0 && true_papakartari);
                double extra = (is_trine || is_kendra || is_yogakaraka) ? 0.5 : 2.0;
                if (dhana_weak) add_int(0.5,   "Dhana Yoga Bhanga (Weak/Dusthana)", "ధన యోగ భంగం (బలహీన)");
                else            add_int(extra, "Dhana Yoga (Wealth)", "ధన యోగం");
            }

            // D. Chandra Yogas (BPHS Ch. 37: Benefic vs. Mixed vs. Malefic Sunapha/Anapha/Durudhara)
            if (p == 2) {
                int ch_2 = (r + 1) % 12, ch_12 = (r + 11) % 12;
                int b2 = 0, m2 = 0, b12 = 0, m12 = 0;
                bool flank_ben_afflicted = false;

                for (int q = 3; q <= 7; q++) {
                    bool q_is_mal = (q == 3 || q == 7 || (q == 4 && global_merc_is_mal));
                    bool q_affl   = is_combust_all[q] || (p_rasi[q] == deb_signs[q]);
                    if (p_rasi[q] == ch_2) {
                        if (q_is_mal) m2++;
                        else { b2++; if (q_affl) flank_ben_afflicted = true; }
                    } else if (p_rasi[q] == ch_12) {
                        if (q_is_mal) m12++;
                        else { b12++; if (q_affl) flank_ben_afflicted = true; }
                    }
                }

                bool has_2 = (b2 + m2 > 0), has_12 = (b12 + m12 > 0);
                int total_b = b2 + b12, total_m = m2 + m12;

                if (has_2 || has_12) {
                    const char* y_en = (has_2 && has_12) ? "Durudhara" : (has_2 ? "Sunapha" : "Anapha");
                    const char* y_te = (has_2 && has_12) ? "దురుధర"    : (has_2 ? "సునఫ"    : "అనఫ");

                    if (total_b > 0 && total_m == 0 && !flank_ben_afflicted) {
                        add_int((has_2 && has_12) ? 2.0 : 1.5, string("Shubha ") + y_en + " Yoga (Lunar Assets)", string("శుభ ") + y_te + " యోగం");
                        add_pow((has_2 && has_12) ? 1.5 : 1.0, string("Shubha ") + y_en + " Yoga (Lunar Assets)", string("శుభ ") + y_te + " యోగం");
                    } else if (total_b > 0) {
                        add_int((has_2 && has_12) ? 1.0 : 0.5, string("Mixed ") + y_en + " Yoga (Partial Lunar Support)", string("మిశ్రమ ") + y_te + " యోగం");
                        add_pow((has_2 && has_12) ? 1.0 : 0.5, string("Mixed ") + y_en + " Yoga (Partial Lunar Support)", string("మిశ్రమ ") + y_te + " యోగం");
                    } else {
                        add_pow((has_2 && has_12) ? 1.0 : 0.5, string("Papa ") + y_en + " Yoga (Malefic Drive)", string("పాప ") + y_te + " యోగం (శ్రమ బలం)");
                    }
                }
            }

            // Gaja Kesari Yoga (Phaladeepika Ch. 6.36 — Symmetric for BOTH Moon & Jupiter)
            if (p == 5 || p == 2) {
                if (is_kendra_from(p_rasi[5], p_rasi[2])) {
                    bool jup_fail  = is_combust_all[5] || (p_rasi[5] == deb_signs[5]) || (vimsopaka_raw_scores[5] < 10.0);
                    bool moon_fail = is_combust_all[2] || (p_rasi[2] == deb_signs[2]) || (vimsopaka_raw_scores[2] < 10.0);

                    int jup_r = p_rasi[5];
                    bool jup_own_or_ex = (jup_r == ex_signs[5] || jup_r == own_1[5] || jup_r == own_2[5]);
                    bool jup_enemy     = !jup_own_or_ex && (get_panchadha_score(5, get_rashi_lord(jup_r), p_rasi) <= -1);
                    bool any_dust      = is_dusthana_from(p_rasi[5], lagna_rasi) || is_dusthana_from(p_rasi[2], lagna_rasi);
                    bool node_taint    = (p_rasi[5] == p_rasi[8] || p_rasi[5] == p_rasi[9] ||
                                          p_rasi[2] == p_rasi[8] || p_rasi[2] == p_rasi[9]);

                    if (jup_fail || moon_fail) {
                        add_int(0.0, "Gaja Kesari Bhanga (Combust/Neecha/Weak)", "గజకేసరి భంగం (అస్తంగతం/నీచ/బలహీనం)");
                    } else if (any_dust || jup_enemy || node_taint) {
                        add_pow(0.5, "Gaja Kesari Yoga (Partial - Blemished)", "పాక్షిక గజకేసరి యోగం");
                        add_int(1.0, "Gaja Kesari Yoga (Partial - Blemished)", "పాక్షిక గజకేసరి యోగం");
                    } else {
                        add_pow(1.0, "Gaja Kesari Yoga (Pure)", "పూర్ణ గజకేసరి యోగం");
                        add_int(2.0, "Gaja Kesari Yoga (Pure)", "పూర్ణ గజకేసరి యోగం");
                    }
                }
            }

            // Amala Yoga (Gated against Debilitation, Combustion & Co-Present Malefics)
            if ((p == 4 || p == 5 || p == 6) && !is_neecha && !is_combust) {
                int h_from_lagna = (r - lagna_rasi + 12) % 12 + 1;
                int h_from_moon  = (r - p_rasi[2] + 12) % 12 + 1;
                if (h_from_lagna == 10 || h_from_moon == 10) {
                    bool has_malefic_co = false;
                    for (int q = 1; q <= 9; q++) {
                        if (q == p || p_rasi[q] != r) continue;
                        if (q == 1 || q == 3 || q == 7 || q == 8 || q == 9) {
                            has_malefic_co = true;
                            break;
                        }
                    }
                    if (!has_malefic_co) {
                        add_int(2.0, "Amala Yoga (Spotless Reputation)", "అమల యోగం");
                    }
                }
            }

            // E. Surya Yogas — Budhaditya Yoga (Symmetric for BOTH Sun & Mercury)
            if (p == 1 || p == 4) {
                if (p_rasi[1] == p_rasi[4]) {
                    double sep      = sun_sep_all[4];
                    bool deep_comb  = (sep <= 4.0);
                    bool mild_comb  = (sep > 4.0 && sep <= max_orb_all[4]);
                    bool any_neecha = (p_rasi[1] == deb_signs[1] || p_rasi[4] == deb_signs[4]);
                    bool in_dust    = is_dusthana_from(p_rasi[1], lagna_rasi);
                    bool weak_merc  = (vimsopaka_raw_scores[4] < 10.0);
                    bool heavy_mal  = (p_rasi[1] == p_rasi[7] || p_rasi[1] == p_rasi[8] || p_rasi[1] == p_rasi[9]);

                    if (deep_comb || any_neecha || weak_merc) {
                        add_int(0.0, "Budhaditya Bhanga (Deep Combust/Neecha/Weak)", "బుధాదిత్య భంగం (తీవ్ర అస్తంగతం/నీచ)");
                    } else if (mild_comb || in_dust || heavy_mal) {
                        add_int(0.5, "Budhaditya Yoga (Partial - Combust/Dusthana/Afflicted)", "పాక్షిక బుధాదిత్య యోగం");
                    } else {
                        add_int(1.5, "Budhaditya Yoga (Pure)", "పూర్ణ బుధాదిత్య యోగం");
                    }
                }
            }

            // Vesi / Vosi / Ubhayachari Yoga (BPHS Ch. 38: All 5 Non-Luminaries 3..7)
            if (p == 1) {
                int su_2 = (r + 1) % 12, su_12 = (r + 11) % 12;
                int b2 = 0, m2 = 0, b12 = 0, m12 = 0;
                bool flank_ben_afflicted = false;

                for (int q = 3; q <= 7; q++) {
                    bool q_is_mal = (q == 3 || q == 7 || (q == 4 && global_merc_is_mal));
                    bool q_affl   = is_combust_all[q] || (p_rasi[q] == deb_signs[q]);
                    if (p_rasi[q] == su_2) {
                        if (q_is_mal) m2++;
                        else { b2++; if (q_affl) flank_ben_afflicted = true; }
                    } else if (p_rasi[q] == su_12) {
                        if (q_is_mal) m12++;
                        else { b12++; if (q_affl) flank_ben_afflicted = true; }
                    }
                }

                bool has_2 = (b2 + m2 > 0), has_12 = (b12 + m12 > 0);
                int total_b = b2 + b12, total_m = m2 + m12;

                if (has_2 || has_12) {
                    const char* s_en = (has_2 && has_12) ? "Ubhayachari" : (has_2 ? "Vesi" : "Vosi");
                    const char* s_te = (has_2 && has_12) ? "ఉభయచారి"    : (has_2 ? "వేశి"  : "వాసి");

                    if (total_b > 0 && total_m == 0) {
                        if (flank_ben_afflicted) {
                            add_int((has_2 && has_12) ? 1.0 : 0.5, string("Shubha ") + s_en + " Yoga (Mild Flank Blemish)", string("శుభ ") + s_te + " యోగం (పాక్షికం)");
                        } else {
                            add_int((has_2 && has_12) ? 1.5 : 1.0, string("Shubha ") + s_en + " Yoga", string("శుభ ") + s_te + " యోగం");
                        }
                    } else if (total_b > 0) {
                        add_int(0.5, string("Mixed ") + s_en + " Yoga", string("మిశ్రమ ") + s_te + " యోగం");
                    } else {
                        add_int((has_2 && has_12) ? -1.0 : -0.5, string("Papa ") + s_en + " Yoga (Malefic Flank)", string("పాప ") + s_te + " యోగం");
                        add_pow(0.5, string("Papa ") + s_en + " Yoga (Grit/Drive)", string("పాప ") + s_te + " యోగం (ధైర్య బలం)");
                    }
                }
            }

            // F. Parivartana Yoga (Phaladeepika Ch. 6: Classified by the Exact Two Exchanging Houses)
            int p_disp = get_rashi_lord(r);
            if (p_disp != p && p_disp <= 7 && get_rashi_lord(p_rasi[p_disp]) == p) {
                int h_p    = h;
                int h_disp = (p_rasi[p_disp] - lagna_rasi + 12) % 12 + 1;

                auto is_dust_h  = [](int hs) { return hs == 6 || hs == 8 || hs == 12; };
                auto is_dhana_h = [](int hs) { return hs == 2 || hs == 5 || hs == 9 || hs == 11; };
                auto is_k_h     = [](int hs) { return hs == 1 || hs == 4 || hs == 7 || hs == 10; };
                auto is_t_h     = [](int hs) { return hs == 1 || hs == 5 || hs == 9; };

                bool hp_dust  = is_dust_h(h_p);
                bool hdp_dust = is_dust_h(h_disp);
                bool any_3rd  = (h_p == 3 || h_disp == 3);

                char pair_lbl[32];
                snprintf(pair_lbl, sizeof(pair_lbl), "%dH-%dH", std::min(h_p, h_disp), std::max(h_p, h_disp));

                if (hp_dust && hdp_dust) {
                    add_pow(0.5, string("Vipareeta Parivartana [") + pair_lbl + "]", string("విపరీత పరివర్తన యోగం [") + pair_lbl + "]");
                    add_int(0.5, string("Vipareeta Parivartana (Crisis-to-Rise) [") + pair_lbl + "]", string("విపరీత పరివర్తన (సంక్షోభం నుండి వృద్ధి) [") + pair_lbl + "]");
                } else if (hp_dust || hdp_dust) {
                    double d_int = hp_dust ? -1.0 : -1.5;
                    if (is_lagnesh && d_int < -1.0) d_int = -1.0;
                    add_pow(0.5,   string("Dainya Parivartana (Active Bond) [") + pair_lbl + "]", string("దైన్య పరివర్తన (క్రియాశీల బంధం) [") + pair_lbl + "]");
                    add_int(d_int, string("Dainya Parivartana (Dusthana Taint) [") + pair_lbl + "]", string("దైన్య పరివర్తన యోగం [") + pair_lbl + "]");
                } else if (any_3rd) {
                    add_pow(1.0, string("Kahala Parivartana [") + pair_lbl + "]", string("కహళ పరివర్తన యోగం [") + pair_lbl + "]");
                    add_int(0.5, string("Kahala Parivartana (Effort-Driven) [") + pair_lbl + "]", string("కహళ పరివర్తన (ప్రయత్న ఫలితం) [") + pair_lbl + "]");
                } else {
                    bool raja_exch  = (is_k_h(h_p) && is_t_h(h_disp)) || (is_t_h(h_p) && is_k_h(h_disp));
                    bool dhana_exch = is_dhana_h(h_p) && is_dhana_h(h_disp);

                    add_pow(1.5, string("Maha Parivartana (Own-Sign Strength) [") + pair_lbl + "]", string("మహా పరివర్తన (స్వక్షేత్ర బలం) [") + pair_lbl + "]");
                    if (raja_exch)       add_int(2.5, string("Maha Raja Parivartana [") + pair_lbl + "]",  string("మహా రాజ పరివర్తన యోగం [") + pair_lbl + "]");
                    else if (dhana_exch) add_int(2.5, string("Maha Dhana Parivartana [") + pair_lbl + "]", string("మహా ధన పరివర్తన యోగం [") + pair_lbl + "]");
                    else                 add_int(2.0, string("Maha Parivartana Yoga [") + pair_lbl + "]",  string("మహా పరివర్తన యోగం [") + pair_lbl + "]");
                }
            }

            // G. Inauspicious Yogas
            // G1. Sakata Yoga (Phaladeepika Ch. 6: Moon in 6/8/12 FROM Jupiter)
            if (p == 2 || p == 5) {
                int moon_from_jup = (p_rasi[2] - p_rasi[5] + 12) % 12 + 1;
                bool sakata_6_8 = (moon_from_jup == 6 || moon_from_jup == 8);
                bool sakata_12  = (moon_from_jup == 12);

                if (sakata_6_8 || sakata_12) {
                    bool moon_kendra_lagna = is_kendra_from(p_rasi[2], lagna_rasi);
                    bool jup_kendra_lagna  = is_kendra_from(p_rasi[5], lagna_rasi);
                    bool both_dignified    = (p_rasi[2] == ex_signs[2] || p_rasi[2] == own_1[2]) &&
                                             (p_rasi[5] == ex_signs[5] || p_rasi[5] == own_1[5] || p_rasi[5] == own_2[5]);

                    if (moon_kendra_lagna) {
                        add_int(0.0, "Sakata Yoga Cancelled (Moon in Lagna Kendra)", "శకట యోగం రద్దు (కేంద్ర చంద్రుడు)");
                    } else if (jup_kendra_lagna || both_dignified) {
                        add_int((p == 2) ? -1.0 : -0.5, "Sakata Yoga (Mitigated by Strong/Kendra Guru)", "పాక్షిక శకట యోగం (గురు ఉపశమనం)");
                    } else if (sakata_12) {
                        add_int((p == 2) ? -1.5 : -0.5, "Sakata Yoga (Moon 12th from Guru - Mild)", "శకట యోగం (గురువు నుండి 12వ స్థానం)");
                    } else {
                        add_int((p == 2) ? -2.5 : -1.0, "Sakata Yoga (6/8 Fluctuations)", "శకట యోగం (6/8 అస్థిరత)");
                    }
                }
            }

            // G2. Daridra Yoga (BPHS Ch. 42.2: 11L in 6/8/12 without dignity or clean benefic support)
            if (is_11 && in_dusthana) {
                bool strong_ben_support = false, weak_ben_support = false;
                for (int q : {2, 4, 5, 6}) {
                    if (q == p) continue;
                    if (q == 2 && global_moon_is_mal) continue;
                    if (q == 4 && global_merc_is_mal) continue;

                    if (p_rasi[q] == r || has_drishti(q, r)) {
                        bool q_affl = (p_rasi[q] == deb_signs[q]) || is_combust_all[q];
                        if (q_affl) weak_ben_support = true;
                        else        strong_ben_support = true;
                    }
                }

                if (has_strong_dignity) {
                    add_int(0.0, "Daridra Yoga Cancelled (Own/Exalt 11L)", "దరిద్ర యోగం రద్దు (స్వ/ఉచ్చ లాభాధిపతి)");
                } else if (strong_ben_support) {
                    add_int(0.0, "Daridra Yoga Cancelled (Benefic Yuti/Drishti)", "దరిద్ర యోగం రద్దు (శుభ యుతి/దృష్టి)");
                } else if (weak_ben_support) {
                    add_int(-0.5, "Daridra Yoga (Partially Mitigated)", "పాక్షిక దరిద్ర యోగం");
                } else {
                    add_int((is_combust || is_neecha) ? -2.0 : -1.5, "Daridra Yoga (11L in Dusthana)", "దరిద్ర యోగం (దుస్థానంలో లాభాధిపతి)");
                }
            }

            // G3. Kala Sarpa / Kala Amrita (Applied on Lagnesh)
            if (is_lagnesh) {
                if (has_kala_sarpa) {
                    if (ks_mitigated) add_int(-1.0, "Kala Sarpa Yoga (Mitigated by Strong Benefic)", "కాల సర్ప యోగం (శుభ గ్రహ ఉపశమనం)");
                    else              add_int(-2.5, "Kala Sarpa Dosha (All Planets Ketu->Rahu)", "కాల సర్ప దోషం");
                } else if (has_kala_amrita) {
                    if (ks_mitigated) add_int(-0.5, "Kala Amrita Yoga (Mitigated)", "కాల అమృత యోగం (ఉపశమనం)");
                    else              add_int(-1.0, "Kala Amrita Yoga (All Planets Rahu->Ketu)", "కాల అమృత యోగం");
                }
            }

            // Optional D60 Deity Tie-Breaker (uncomment to activate +/-0.5 D60 karmic score):
            // D60DeityResult d60_res = get_d60_deity(planet_lons[p]);
            // char d60_en[96], d60_te[96];
            // snprintf(d60_en, sizeof(d60_en), "D60 %s Amsha [%s #%d]", d60_res.is_benefic ? "Shubha" : "Krura", d60_res.name_en, d60_res.amsha_num);
            // snprintf(d60_te, sizeof(d60_te), "D60 %s షష్ట్యంశ [%s #%d]", d60_res.is_benefic ? "శుభ" : "క్రూర", d60_res.name_te, d60_res.amsha_num);
            // add_int(d60_res.is_benefic ? 0.5 : -0.5, d60_en, d60_te);
        }

        // ==========================================
        // RAHU / KETU SPECIFIC RULES (8..9)
        // ==========================================
        for (int p = 8; p <= 9; p++) {
            double &pow  = p_details[p].power;
            double &intt = p_details[p].intent;

            auto add_pow = [&](double pts, string en_txt, string te_txt) {
                pow += pts;
                char buf[256];
                snprintf(buf, sizeof(buf), "%s (%s%.1f)", telugu_mode ? te_txt.c_str() : en_txt.c_str(), pts >= 0 ? "+" : "", pts);
                p_details[p].breakdown.push_back(string(buf) + " [Power]");
            };
            auto add_int = [&](double pts, string en_txt, string te_txt) {
                intt += pts;
                char buf[256];
                snprintf(buf, sizeof(buf), "%s (%s%.1f)", telugu_mode ? te_txt.c_str() : en_txt.c_str(), pts >= 0 ? "+" : "", pts);
                p_details[p].breakdown.push_back(string(buf) + " [Intent]");
            };

            int    r        = p_rasi[p];
            int    h        = (r - lagna_rasi + 12) % 12 + 1;
            int    disp     = get_rashi_lord(r);
            double node_deg = fmod(norm_lon_360(planet_lons[p]), 30.0);

            // Dispositor Vimsopaka Inheritance (Synced with 7.0/20 Shatru floor -> 3.5 half-scale)
            double vim_add = 0.0;
            if (vimsopaka_raw_scores[disp] > 0.0) {
                double node_vim = vimsopaka_raw_scores[disp] * 0.5;
                if (node_vim >= 9.0)      vim_add = 2.5;
                else if (node_vim >= 7.5) vim_add = 1.5;
                else if (node_vim >= 5.0) vim_add = 0.0;
                else if (node_vim >= 3.5) vim_add = -1.5;
                else                      vim_add = -2.5;
            }
            add_pow(vim_add, "Dispositor Vimsopaka Inheritance", "రాశ్యాధిపతి వింశోపక బలం");
            add_pow(-1.0,    "Shadow Node Base Penalty", "ఛాయా గ్రహ దోషం");

            if (p_details[disp].intent < 0.0) add_int(-2.0, "Bad Dispositor Intent", "దుష్ట రాశ్యాధిపతి ఉద్దేశ్యం");
            else                              add_int(1.0,  "Good Dispositor Intent", "శుభ రాశ్యాధిపతి ఉద్దేశ్యం");

            if (h == 3 || h == 6 || h == 10 || h == 11) add_int(2.0,  "Node in Upachaya", "ఉపచయంలో ఛాయా గ్రహం");
            if (h == 8 || h == 12)                      add_int(-3.0, "Node in Dusthana", "దుస్థానంలో ఛాయా గ్రహం");

            // Centralized Pushkara Bhaga / Pushkara Navamsha & Mrityu Bhaga checks
            if (is_pushkara_bhaga(r, node_deg)) {
                add_pow(2.0, "Pushkara Bhaga", "పుష్కర భాగ");
            } else if (is_pushkara_navamsha(r, node_deg)) {
                add_pow(1.0, "Pushkara Navamsha", "పుష్కర నవాంశ");
            }
            if (is_mrityu_bhaga(p, r, node_deg)) {
                add_pow(-2.0, "Mrityu Bhaga (Fatal Deg)", "మృత్యు భాగ");
            }

            int nak_idx  = static_cast<int>(norm_lon_360(planet_lons[p]) / (40.0 / 3.0)) % 27;
            int tara_idx = (nak_idx - natal_mo_nak + 27) % 9;
            if (tara_idx == 2)      add_int(-2.0, "Vipat Tara (Danger)", "విపత్ తార");
            else if (tara_idx == 4) add_int(-1.5, "Pratyak Tara (Obstacles)", "ప్రత్యక్ తార");
            else if (tara_idx == 6) add_int(-2.5, "Vadha Tara (Destruction)", "వధ తార");
            else if (tara_idx == 1) add_int(2.0,  "Sampat Tara (Wealth)", "సంపత్ తార");

            // Optional D60 Deity Tie-Breaker for Nodes:
            // D60DeityResult d60_res = get_d60_deity(planet_lons[p]);
            // char d60_en[96], d60_te[96];
            // snprintf(d60_en, sizeof(d60_en), "D60 %s Amsha [%s #%d]", d60_res.is_benefic ? "Shubha" : "Krura", d60_res.name_en, d60_res.amsha_num);
            // snprintf(d60_te, sizeof(d60_te), "D60 %s షష్ట్యంశ [%s #%d]", d60_res.is_benefic ? "శుభ" : "క్రూర", d60_res.name_te, d60_res.amsha_num);
            // add_int(d60_res.is_benefic ? 0.5 : -0.5, d60_en, d60_te);
        }

        // ==========================================
        // GRAHANA DOSHA (TRUE ECLIPSES & NODAL AFFLICTION)
        // ==========================================
        double sm_elong = std::abs(norm_lon_360(planet_lons[2]) - sun_lon_norm);
        if (sm_elong > 180.0) sm_elong = 360.0 - sm_elong; // 0° = Amavasya, 180° = Purnima

        for (int p = 1; p <= 2; p++) {
            double dist_r = std::abs(norm_lon_360(planet_lons[p]) - norm_lon_360(planet_lons[8]));
            if (dist_r > 180.0) dist_r = 360.0 - dist_r;
            double dist_k = std::abs(norm_lon_360(planet_lons[p]) - norm_lon_360(planet_lons[9]));
            if (dist_k > 180.0) dist_k = 360.0 - dist_k;

            bool   closer_rahu = (dist_r <= dist_k);
            double node_orb    = closer_rahu ? dist_r : dist_k;
            int    node_idx    = closer_rahu ? 8 : 9;
            bool   same_rashi  = (p_rasi[p] == p_rasi[node_idx]);

            bool is_true_eclipse = (p == 1 && sm_elong <= 15.0 && node_orb <= 15.0) ||
                                   (p == 2 && std::abs(180.0 - sm_elong) <= 15.0 && node_orb <= 12.5);
            bool guru_mitigates  = (p_rasi[5] == p_rasi[p] || has_drishti(5, p_rasi[p]));

            double g_pow = 0.0, g_int = 0.0;
            const char *tier_en = "", *tier_te = "";

            if (is_true_eclipse) {
                g_pow = guru_mitigates ? -1.5 : -3.0;
                g_int = guru_mitigates ? -1.0 : -1.5;
                tier_en = (p == 1) ? "Solar Eclipse Birth" : "Lunar Eclipse Birth";
                tier_te = (p == 1) ? "సూర్య గ్రహణ దోషం" : "చంద్ర గ్రహణ దోషం";
            } else if (node_orb <= 6.0) {
                g_pow = guru_mitigates ? -1.0 : -2.0;
                g_int = guru_mitigates ? -0.5 : -1.0;
                tier_en = "Tight Grahana Yoga";
                tier_te = "తీవ్ర గ్రహణ యోగం";
            } else if (node_orb <= 12.0 && same_rashi) {
                g_pow = guru_mitigates ? -0.5 : -1.0;
                g_int = guru_mitigates ?  0.0 : -0.5;
                tier_en = "Grahana Yoga";
                tier_te = "గ్రహణ యోగం";
            }

            if (g_pow < 0.0) {
                p_details[p].power  += g_pow;
                p_details[p].intent += g_int;

                string n_name = telugu_mode ? get_planet_name(node_idx) : string(p_names_full[node_idx]);
                char g_buf[256];
                if (telugu_mode) {
                    snprintf(g_buf, sizeof(g_buf), "<b>%s [%s, %.1f°%s] (P:%.1f, I:%.1f)</b> <b style='color:#e74c3c;'>[OVERRIDE]</b>",
                             tier_te, n_name.c_str(), node_orb, guru_mitigates ? ", గురు ఉపశమనం" : "", g_pow, g_int);
                } else {
                    snprintf(g_buf, sizeof(g_buf), "<b>%s [%s, %.1f°%s] (P:%.1f, I:%.1f)</b> <b style='color:#e74c3c;'>[OVERRIDE]</b>",
                             tier_en, n_name.c_str(), node_orb, guru_mitigates ? ", Guru mitigated" : "", g_pow, g_int);
                }
                p_details[p].breakdown.push_back(string(g_buf));
            }
        }

        // ==========================================
        // STEP 9: JAIMINI, YOGI/SAHAYOGI/AVAYOGI & 3x3 DECISION MATRIX
        // ==========================================
        for (int p = 1; p <= 9; p++) {
            double &pow  = p_details[p].power;
            double &intt = p_details[p].intent;

            if (p == atmakaraka) {
                p_details[p].breakdown.push_back("<b>Atmakaraka (Soul Planet) [3x Impact applied to final events]</b>");
            } else if (p == amatyakaraka) {
                p_details[p].breakdown.push_back("<b>Amatyakaraka (Career Planet) [2x Impact applied to final events]</b>");
            }

            bool p_is_lagnesh = (p <= 7 && p == get_rashi_lord(lagna_rasi));
            bool p_is_trine = false, p_is_kendra = false, p_is_badh = false;
            if (p <= 7) {
                for (int hs = 1; hs <= 12; hs++) {
                    if (get_rashi_lord((lagna_rasi + hs - 1) % 12) == p) {
                        if (hs == 1 || hs == 5 || hs == 9) p_is_trine = true;
                        if (hs == 1 || hs == 4 || hs == 7 || hs == 10) p_is_kendra = true;
                        if ((lagna_rasi % 3 == 0 && hs == 11) ||
                            (lagna_rasi % 3 == 1 && hs == 9)  ||
                            (lagna_rasi % 3 == 2 && hs == 7)) p_is_badh = true;
                    }
                }
            }
            bool p_is_yk = (p_is_trine && p_is_kendra && !p_is_lagnesh);

            if (p == yogi_planet) {
                double y_pts = (p == sahayogi_planet) ? 3.0 : 2.5;
                intt += y_pts;
                char ybuf[160];
                if (p == sahayogi_planet) {
                    snprintf(ybuf, sizeof(ybuf), "%s (+%.1f) [Intent]",
                             telugu_mode ? "యోగి & సహయోగి గ్రహం" : "Yogi & Sahayogi Planet", y_pts);
                } else {
                    snprintf(ybuf, sizeof(ybuf), "%s (+%.1f) [Intent]",
                             telugu_mode ? "యోగి గ్రహం" : "Yogi Planet", y_pts);
                }
                p_details[p].breakdown.push_back(string(ybuf));
            } else if (p == sahayogi_planet && p != avayogi_planet) {
                intt += 1.0;
                p_details[p].breakdown.push_back(telugu_mode ? "సహయోగి (డూప్లికేట్ యోగి) (+1.0) [Intent]"
                                                             : "Sahayogi / Duplicate Yogi (+1.0) [Intent]");
            }

            if (p == avayogi_planet) {
                double av_pen = (p_is_lagnesh || p_is_yk) ? -1.5 : -2.5;
                intt += av_pen;
                char avbuf[160];
                if (p_is_lagnesh || p_is_yk) {
                    snprintf(avbuf, sizeof(avbuf), "%s (%.1f) [Intent]",
                             telugu_mode ? "అవయోగి ఘర్షణ (లగ్నాధిపతి/యోగకారక ఉపశమనం)"
                                         : "Avayogi Friction (Mitigated by Lagnesh/Yogakaraka)", av_pen);
                } else {
                    snprintf(avbuf, sizeof(avbuf), "%s (%.1f) [Intent]",
                             telugu_mode ? "అవయోగి గ్రహం" : "Avayogi Planet", av_pen);
                }
                p_details[p].breakdown.push_back(string(avbuf));
            }

            // --- 3x3 POWER / INTENT DECISION MATRIX ---
            string status = "", color = "", remedy = "";

            int p_level = (pow >= 2.0) ? 2 : (pow >= 0.0) ? 1 : 0;
            int i_level = (intt >= 2.0) ? 2 : (intt > -0.99) ? 1 : 0;

            string p_str_en = (p_level == 2) ? "Strong" : (p_level == 1) ? "Medium" : "Weak";
            string i_str_en = (i_level == 2) ? "Good"   : (i_level == 1) ? "Mixed"  : "Bad";
            string combo_en = "(" + p_str_en + " + " + i_str_en + " Intent)";

            string p_str_te = (p_level == 2) ? "బలమైన" : (p_level == 1) ? "మధ్యస్థ" : "బలహీన";
            string i_str_te = (i_level == 2) ? "శుభ"   : (i_level == 1) ? "మిశ్రమ"  : "చెడు";
            string combo_te = "(" + p_str_te + " + " + i_str_te + " ఉద్దేశ్యం)";

            if (i_level == 2) {
                if (p_level == 2) {
                    status = telugu_mode ? ("అత్యుత్తమ " + combo_te) : ("GREAT RESULTS " + combo_en);
                    color  = "#2ecc71";
                    remedy = telugu_mode ? "పరిహారం అవసరం లేదు" : "No Remedy Needed";
                } else if (p_level == 1) {
                    status = telugu_mode ? ("సాధారణ శుభం " + combo_te) : ("AVERAGE GOOD " + combo_en);
                    color  = "#27ae60";
                    remedy = telugu_mode ? "రత్నధారణ ద్వారా బలాన్ని పెంచాలి" : "Strengthening (Gemstone/Metal)";
                } else {
                    status = telugu_mode ? ("బలహీన శుభం " + combo_te) : ("WEAK BENEFIC " + combo_en);
                    color  = "#3498db";
                    remedy = telugu_mode ? "కచ్చితంగా రత్నధారణ అవసరం" : "Gemstone Required";
                }
            } else if (i_level == 0) {
                if (p_level == 2) {
                    status = telugu_mode ? ("ప్రమాదకరం " + combo_te) : ("DANGEROUS " + combo_en);
                    color  = "#c0392b";
                    remedy = telugu_mode ? "జపాలు/దానాలు మాత్రమే (రత్నధారణ చేయకూడదు)" : "Mantra/Daanam ONLY (NEVER Gemstone)";
                } else if (p_level == 1) {
                    status = telugu_mode ? ("సాధారణ ప్రతికూలం " + combo_te) : ("AVERAGE BAD " + combo_en);
                    color  = "#e67e22";
                    remedy = telugu_mode ? "జపాలు/దానాలు అవసరం" : "Mantra/Daanam";
                } else {
                    status = telugu_mode ? ("బలహీన ప్రతికూలం " + combo_te) : ("LOW & BAD " + combo_en);
                    color  = "#e74c3c";
                    remedy = telugu_mode ? "ముందు జపాలు, తర్వాత స్వల్ప రత్నధారణ" : "Mantra/Daanam first, then mild strengthening";
                }
            } else {
                status = telugu_mode ? ("సాధారణం " + combo_te) : ("AVERAGE " + combo_en);
                color  = "#f1c40f";
                remedy = telugu_mode ? "సాధారణ గ్రహ జపాలు" : "Standard Planetary Mantras";
            }

            // Special Remedy Overrides (Separated by Cause + Protecting Lagnesh/Yogakaraka & Guarding Badhakesh)
            bool p_in_dusthana = (p <= 7) && is_dusthana_from(p_rasi[p], lagna_rasi);
            if (p == avayogi_planet && !p_is_lagnesh && !p_is_yk) {
                remedy = telugu_mode ? "అవయోగి దోషం - కేవలం మంత్ర/దాన సాధన మాత్రమే (రత్నధారణ వద్దు)"
                                     : "Mantra/Daanam ONLY (Avayogi Planet - Avoid Gemstone)";
            } else if (p == atmakaraka && intt <= -1.0) {
                remedy = telugu_mode ? "పీడిత ఆత్మకారకుడు - కేవలం ఆధ్యాత్మిక మంత్ర సాధన మాత్రమే"
                                     : "Mantra/Sadhana ONLY (Afflicted Atmakaraka)";
            } else if ((p_is_yk || p_is_lagnesh) && !p_in_dusthana && (intt < 0.0 || p == avayogi_planet)) {
                remedy = telugu_mode ? "40 రోజుల శాంతి తర్వాత స్వల్ప రత్నధారణ (లగ్నాధిపతి/యోగకారక)"
                                     : "Shanti first for 40 days, then mild strengthening (Lagnesh/Yogakaraka)";
            } else if (p_is_badh && !p_is_lagnesh && !p_is_yk && i_level == 2 && p_level < 2) {
                remedy = telugu_mode ? "బాధకాధిపతి - రత్నధారణ కంటే మంత్ర/దాన సాధన శ్రేయస్కరం"
                                     : "Mantra/Charity Preferred (Badhaka Lord - Avoid Gemstone)";
            } else if ((p == 8 || p == 9) && i_level == 2) {
                remedy = telugu_mode ? "ఛాయా గ్రహం - మంత్ర/సాధన ప్రధానం (రత్నం పరీక్ష తర్వాతే)"
                                     : "Mantra/Sadhana First (Shadow Node - Trial Gemstone Only)";
            }

            p_details[p].status_text = status;
            p_details[p].remedy_text = remedy;
            natal_scores[p] = static_cast<int>(round(intt));

            if (!json_mode) {
                if (html_mode) {
                    char score_buf[64];
                    snprintf(score_buf, sizeof(score_buf), "P: %.1f | I: %.1f", pow, intt);
                    printf("<tr><td>%s</td><td><b style='color:#fff;'>%s</b></td><td><b style='color:%s;'>%s</b></td><td>%s</td></tr>",
                           telugu_mode ? get_planet_name(p).c_str() : p_names_full[p],
                           score_buf, color.c_str(), status.c_str(), remedy.c_str());
                } else {
                    char score_buf[64];
                    snprintf(score_buf, sizeof(score_buf), "P:%.1f I:%.1f", pow, intt);
                    if (telugu_mode) printf("%-10s | %-13s | %-35s | %-45s\n", get_planet_name(p).c_str(), score_buf, status.c_str(), remedy.c_str());
                    else             printf("%-8s | %-13s | %-35s | %-45s\n", p_names_full[p], score_buf, status.c_str(), remedy.c_str());
                }
            }
        }

        // --- PRINT DETAILED BREAKDOWN ---
        if (!json_mode) {
            if (html_mode) {
                printf("</table>");
                printf("<p style='color: #888; font-size: 14px; margin-top: 10px;'>%s</p>",
                       telugu_mode ? "<b>P: బలం (Power)</b> | <b>I: ఉద్దేశ్యం (Intent)</b><br>* గమనిక: 'ప్రమాదకరం' అని ఉన్న గ్రహాలకు ఎప్పటికీ రత్నధారణ చేయకూడదు. దానాలు, జపాలు మాత్రమే చేయాలి."
                                   : "<b>P: Power (Ability to manifest)</b> | <b>I: Intent (Karmic Agenda)</b><br>* NOTE: NEVER wear a gemstone for a planet marked 'DANGEROUS'. Use Mantras/Daanams to pacify it.");

                printf("<h3 style='color: var(--accent); margin-top: 35px; margin-bottom: 10px;'>%s</h3>",
                       telugu_mode ? "వివరణాత్మక గ్రహ విశ్లేషణ" : "Detailed Planetary Breakdown");
                printf("<div style='display: grid; gap: 15px; grid-template-columns: repeat(auto-fit, minmax(280px, 1fr));'>");
                for (int p = 1; p <= 9; p++) {
                    string b_color = (p_details[p].power >= 2.0 && p_details[p].intent >= 2.0) ? "#2ecc71"
                                   : ((p_details[p].power >= 2.0 && p_details[p].intent < 0.0) ? "#e74c3c" : "#34495e");
                    printf("<div style='background: #1e1e24; padding: 15px; border-radius: 6px; border-left: 4px solid %s;'>", b_color.c_str());
                    printf("<h4 style='margin: 0 0 10px 0; color: #fff;'>%s <span style='color:#f1c40f;'>[P: %.1f | I: %.1f]</span></h4>",
                           telugu_mode ? get_planet_name(p).c_str() : p_names_full[p], p_details[p].power, p_details[p].intent);
                    printf("<ul style='margin: 0; padding-left: 20px; color: #ccc; font-size: 14px; line-height: 1.6;'>");
                    for (const string& item : p_details[p].breakdown) {
                        printf("<li>%s</li>", item.c_str());
                    }
                    printf("</ul></div>");
                }
                printf("</div>\n");
            } else {
                printf("----------------------------------------------------------------------------------------------------------------------\n");
                if (telugu_mode) {
                    printf(" * P = బలం (శక్తి), I = ఉద్దేశ్యం (కర్మ లక్ష్యం)\n");
                    printf(" * గమనిక: 'ప్రమాదకరం' అని ఉన్న గ్రహాలకు రత్నధారణ చేయకూడదు. దానాలు, జపాలు మాత్రమే చేయాలి.\n");
                    printf("\n[వివరణాత్మక గ్రహ విశ్లేషణ (DETAILED PLANETARY BREAKDOWN)]\n");
                } else {
                    printf(" * P = Power (Ability to manifest), I = Intent (Karmic Agenda)\n");
                    printf(" * NOTE: NEVER wear a gemstone for a planet marked 'DANGEROUS'. Use Mantras/Daanams to pacify it.\n");
                    printf("\n[DETAILED PLANETARY BREAKDOWN]\n");
                }
                printf("----------------------------------------------------------------------------------------------------------------------\n");

                static const char* strip_tags[] = {
                    "<b>", "</b>", "</i>",
                    "<b style='color:#e74c3c;'>",
                    "<b style='color:#f39c12;'>",
                    "<b style='color:#95a5a6;'>",
                    "<b style='color:#2ecc71;'>",
                    "<i style='color:#7f8c8d;'>"
                };

                for (int p = 1; p <= 9; p++) {
                    printf(" => %s [Power: %.1f | Intent: %.1f]\n",
                           telugu_mode ? get_planet_name(p).c_str() : p_names_full[p],
                           p_details[p].power, p_details[p].intent);
                    for (const string& item : p_details[p].breakdown) {
                        string clean = item;
                        for (const char* tag : strip_tags) {
                            size_t len = strlen(tag);
                            size_t pos;
                            while ((pos = clean.find(tag)) != string::npos) clean.replace(pos, len, "");
                        }
                        printf("    * %s\n", clean.c_str());
                    }
                    printf("\n");
                }
                printf("----------------------------------------------------------------------------------------------------------------------\n");
            }
        }

        // CLI verification hooks
        if (vimsopaka_debug) {
            print_vimsopaka_shodashavarga_debug(p_rasi);
        }
        if (d60_deity_mode) {
            print_d60_deity_table();
        }
    }

void search_exact_degree(string planet_name, string sign_name, int deg, int min, int sec, int search_year, int search_month, int search_day = 0) {
        string p_lower = planet_name;
        transform(p_lower.begin(), p_lower.end(), p_lower.begin(), ::tolower);
        
        vector<int> p_indices;
        if (p_lower == "all") {
            for (int i = 1; i <= 9; i++) p_indices.push_back(i); // Loop all standard physical planets + nodes
        } else {
            int p_idx = get_planet_idx(planet_name);
            if (p_idx == -1) { printf("Error: Planet/Point '%s' not recognized.\n", planet_name.c_str()); return; }
            p_indices.push_back(p_idx);
        }

        int s_idx = get_rashi_idx(sign_name);
        if (s_idx == -1) { printf("Error: Sign '%s' not recognized.\n", sign_name.c_str()); return; }

        double target_lon = (s_idx * 30.0) + deg + (min / 60.0) + (sec / 3600.0);

        double start_jd, end_jd;
        string scope_str = "";
        
        if (search_year > 0 && search_month > 0 && search_day > 0) {
            start_jd = swe_julday(search_year, search_month, search_day, 0.0 - location.tz_offset, SE_GREG_CAL);
            end_jd = start_jd + 1.0;
            char buf[64]; snprintf(buf, sizeof(buf), "Exact Day: %02d/%02d/%04d", search_day, search_month, search_year);
            scope_str = string(buf);
        } else if (search_year > 0 && search_month > 0) {
            start_jd = swe_julday(search_year, search_month, 1, 0.0 - location.tz_offset, SE_GREG_CAL);
            int next_m = search_month == 12 ? 1 : search_month + 1;
            int next_y = search_month == 12 ? search_year + 1 : search_year;
            end_jd = swe_julday(next_y, next_m, 1, 0.0 - location.tz_offset, SE_GREG_CAL);
            scope_str = "Month: " + to_string(search_month) + "/" + to_string(search_year);
        } else if (search_year > 0) {
            start_jd = swe_julday(search_year, 1, 1, 0.0 - location.tz_offset, SE_GREG_CAL);
            end_jd = swe_julday(search_year + 1, 1, 1, 0.0 - location.tz_offset, SE_GREG_CAL);
            scope_str = "Year: " + to_string(search_year);
        } else {
            if (p_indices[0] == 0 || p_indices[0] == 2 || p_indices[0] == 10) {
                int y, m, d; double jut;
                swe_revjul(tjd_ut + (location.tz_offset / 24.0), SE_GREG_CAL, &y, &m, &d, &jut);
                start_jd = swe_julday(y, m, d, 0.0 - location.tz_offset, SE_GREG_CAL); 
                end_jd = start_jd + 1.0; 
                char buf[64]; snprintf(buf, sizeof(buf), "Base Day: %02d/%02d/%04d", d, m, y);
                scope_str = string(buf);
            } else {
                start_jd = tjd_ut; 
                end_jd = start_jd + (120.0 * TRUE_SIDEREAL_YEAR);
                scope_str = "LIFESPAN (120 Years)";
            }
        }

        string print_name = (p_lower == "all") ? "ALL PLANETS" : ((p_indices[0] == 0) ? (telugu_mode ? "లగ్నం" : "Lagna") : (p_indices[0] == 10) ? "Vertex" : string(p_names_full[p_indices[0]]));

        printf("\n=== EXACT DEGREE SEARCH ===\n");
        printf("Target: %s arriving at %02d° %s %02d'%02d\"\n", print_name.c_str(), deg, rashi_names[s_idx], min, sec);
        printf("Scope: %s\n", scope_str.c_str());
        printf("---------------------------------------------------------------------------------------------------\n");
        printf("%-10s | %-20s | %-35s | %-20s\n", "Graha", "Exact Date & Time", "Planet Status", "Movement");
        printf("---------------------------------------------------------------------------------------------------\n");

        struct ExactHit { double jd; int p_idx; string dir; string impact; };
        vector<ExactHit> hits_list;

        for (int p_idx : p_indices) {
            double step = 1.0; 
            if (p_idx == 0 || p_idx == 10) step = 1.0 / 1440.0; // Fast movers: step by 1 min to prevent missing crossing
            else if (p_idx == 2) step = 0.25;      // Moon moves medium
            
            for (double jd = start_jd; jd < end_jd; jd += step) {
                double lon1 = get_planet_lon_on_jd(p_idx, jd);
                double lon2 = get_planet_lon_on_jd(p_idx, jd + step);
                
                double d1 = fmod(lon1 - target_lon + 360.0, 360.0); if (d1 > 180.0) d1 -= 360.0;
                double d2 = fmod(lon2 - target_lon + 360.0, 360.0); if (d2 > 180.0) d2 -= 360.0;
                
                if (d1 * d2 <= 0.0 && std::abs(d1) < 15.0) { 
                    
                    double t_low = jd, t_high = jd + step;
                    for (int iter = 0; iter < 40; iter++) { 
                        double t_mid = (t_low + t_high) / 2.0;
                        double lon_mid = get_planet_lon_on_jd(p_idx, t_mid);
                        
                        double d_mid = fmod(lon_mid - target_lon + 360.0, 360.0); if (d_mid > 180.0) d_mid -= 360.0;
                        
                        if (d1 * d_mid <= 0.0) {
                            t_high = t_mid; 
                        } else {
                            t_low = t_mid; 
                            d1 = d_mid;
                        }
                    }
                    
                    double exact_jd = (t_low + t_high) / 2.0;
                    
                    double d_move = fmod(lon2 - lon1 + 360.0, 360.0);
                    if (d_move > 180.0) d_move -= 360.0;
                    string dir = (d_move < 0) ? "Retrograde (Vakra)" : "Direct (Margi)";
                    
                    string impact = "Neutral";
                    for(int n=1; n<=9; n++) {
                        if (std::abs(fmod(planet_lons[n], 360.0) - target_lon) < 2.0) {
                            impact = (natal_scores[n] < 0) ? "URGENT HIT (" + string(p_names_full[n]) + ")" : "OPPORTUNITY (" + string(p_names_full[n]) + ")";
                        }
                    }
                    // Include Vertex in natal aspect check
                    if (std::abs(fmod(planet_lons[10], 360.0) - target_lon) < 2.0) {
                         impact = "FATED VERTEX HIT";
                    }

                    hits_list.push_back({exact_jd, p_idx, dir, impact});
                }
            }
        }
        
        sort(hits_list.begin(), hits_list.end(), [](const ExactHit& a, const ExactHit& b){ return a.jd < b.jd; });

        for (const auto& h : hits_list) {
            string p_print_name = (h.p_idx == 0) ? (telugu_mode ? "లగ్నం" : "Lagna") : (h.p_idx == 10) ? (telugu_mode ? "వర్టెక్స్" : "Vertex") : string(p_names_full[h.p_idx]);
            printf("%-10s | %-20s | %-35s | %-20s\n", p_print_name.c_str(), jd_to_string(h.jd).c_str(), h.impact.c_str(), h.dir.c_str());
        }

        if (hits_list.empty()) printf("No events found in the specified timeframe.\n");
        printf("---------------------------------------------------------------------------------------------------\n");
    }
	
void search_dual_exact_degree(string p1_name, string s1_name, int d1, int min1, int sec1, 
                                  string p2_name, string s2_name, int d2, int min2, int sec2, 
                                  int search_year, int search_month = 0) {
        if (json_mode) return;

        int p1_idx = get_planet_idx(p1_name);
        int s1_idx = get_rashi_idx(s1_name);
        int p2_idx = get_planet_idx(p2_name);
        int s2_idx = get_rashi_idx(s2_name);

        if (p1_idx == -1 || s1_idx == -1 || p2_idx == -1 || s2_idx == -1) {
            printf("Error: Invalid planet or sign name provided for dual search.\n");
            return;
        }

        double target_lon1 = (s1_idx * 30.0) + d1 + (min1 / 60.0) + (sec1 / 3600.0);
        double target_lon2 = (s2_idx * 30.0) + d2 + (min2 / 60.0) + (sec2 / 3600.0);

        double start_jd, end_jd;
        string scope_str = "";
        
        if (search_month > 0) {
            start_jd = swe_julday(search_year, search_month, 1, 0.0 - location.tz_offset, SE_GREG_CAL);
            int next_m = search_month == 12 ? 1 : search_month + 1;
            int next_y = search_month == 12 ? search_year + 1 : search_year;
            end_jd = swe_julday(next_y, next_m, 1, 0.0 - location.tz_offset, SE_GREG_CAL);
            scope_str = "Month: " + to_string(search_month) + "/" + to_string(search_year);
        } else {
            start_jd = swe_julday(search_year, 1, 1, 0.0 - location.tz_offset, SE_GREG_CAL);
            end_jd = swe_julday(search_year + 1, 1, 1, 0.0 - location.tz_offset, SE_GREG_CAL);
            scope_str = "Year: " + to_string(search_year);
        }

        string print_p1 = (p1_idx == 0) ? (telugu_mode ? "లగ్నం" : "Lagna") : string(p_names_full[p1_idx]);
        string print_p2 = (p2_idx == 0) ? (telugu_mode ? "లగ్నం" : "Lagna") : string(p_names_full[p2_idx]);

        double start_lon1 = get_planet_lon_on_jd(p1_idx, start_jd);
        double start_lon2 = get_planet_lon_on_jd(p2_idx, start_jd);
        int start_r1 = (int)(start_lon1 / 30.0);
        int start_r2 = (int)(start_lon2 / 30.0);

        printf("\n=== DUAL EXACT DEGREE ALIGNMENT SEARCH ===\n");
        printf("Target 1 : %s arriving at %02d° %s %02d'%02d\"\n", print_p1.c_str(), d1, rashi_names[s1_idx], min1, sec1);
        printf("Target 2 : %s arriving at %02d° %s %02d'%02d\"\n", print_p2.c_str(), d2, rashi_names[s2_idx], min2, sec2);
        printf("Scope    : %s\n", scope_str.c_str());
        if (telugu_mode) {
            printf("ప్రారంభ స్థితి: %s %s రాశిలో, %s %s రాశిలో ఉన్నారు\n", print_p1.c_str(), te_rashi_names[start_r1], print_p2.c_str(), te_rashi_names[start_r2]);
        } else {
            printf("Initial  : %s in %s, %s in %s\n", print_p1.c_str(), rashi_names[start_r1], print_p2.c_str(), rashi_names[start_r2]);
        }
        printf("------------------------------------------------------------------------------------------------------------------------------------------\n");
        printf("%-20s | %-20s | %-20s | %-18s | %-20s\n", "Date & Time", "P1 Separation", "P2 Separation", "Combined Orb", "Status");
        printf("------------------------------------------------------------------------------------------------------------------------------------------\n");

        struct DualHit { double jd; double orb1; double orb2; double total_orb; };
        vector<DualHit> hits;
        
        bool in_zone = false;
        DualHit best_in_zone;
        
        // Sweep the entire timeframe minute-by-minute
        double step = 1.0 / 1440.0; 
        
        for (double jd = start_jd; jd < end_jd; jd += step) {
            double lon1 = get_planet_lon_on_jd(p1_idx, jd);
            double lon2 = get_planet_lon_on_jd(p2_idx, jd);
            
            double orb1 = get_dist(lon1, target_lon1);
            double orb2 = get_dist(lon2, target_lon2);
            double total_orb = orb1 + orb2;
            
            // Hit Zone: Both planets must be within 5 degrees of their target simultaneously
            if (orb1 <= 5.0 && orb2 <= 5.0) {
                if (!in_zone) {
                    in_zone = true;
                    best_in_zone = {jd, orb1, orb2, total_orb};
                } else {
                    if (total_orb < best_in_zone.total_orb) { // Track the absolute closest moment
                        best_in_zone = {jd, orb1, orb2, total_orb};
                    }
                }
            } else {
                if (in_zone) {
                    hits.push_back(best_in_zone);
                    in_zone = false;
                }
            }
        }
        if (in_zone) hits.push_back(best_in_zone);

        // Sort the hits to show the tightest alignments first
        sort(hits.begin(), hits.end(), [](const DualHit& a, const DualHit& b) {
            return a.total_orb < b.total_orb;
        });

        auto format_orb = [](double orb) {
            int d = (int)orb;
            int m = (int)((orb - d) * 60.0);
            int s = (int)round((((orb - d) * 60.0) - m) * 60.0);
            if (s >= 60) { s -= 60; m += 1; }
            if (m >= 60) { m -= 60; d += 1; }
            char buf[32]; snprintf(buf, sizeof(buf), "%02d° %02d'%02d\"", d, m, s);
            return string(buf);
        };

        int count = 0;
        for (const auto& h : hits) {
            if (count++ >= 15) break; // Print the top 15 closest alignments
            
            string status = "";
            string color = "\033[0m";
            if (h.total_orb <= 0.1) { status = "⭐ EXACT MATCH (Perfect)"; color = "\033[1;32m"; }
            else if (h.total_orb <= 1.0) { status = "✅ VERY TIGHT (< 1° Combined)"; color = "\033[1;32m"; }
            else if (h.total_orb <= 3.0) { status = "⚠️ CLOSE (< 3° Combined)"; color = "\033[1;33m"; }
            else { status = "Moderate Alignment"; color = "\033[1;36m"; }

            if (html_mode) {
                string html_col = (h.total_orb <= 1.0) ? "#2ecc71" : ((h.total_orb <= 3.0) ? "#f1c40f" : "#3498db");
                printf("<tr><td><b>%s</b></td><td>%s</td><td>%s</td><td><b style='color:%s;'>%s</b></td><td>%s</td></tr>\n", 
                       jd_to_string(h.jd).c_str(), format_orb(h.orb1).c_str(), format_orb(h.orb2).c_str(), 
                       html_col.c_str(), format_orb(h.total_orb).c_str(), status.c_str());
            } else {
                printf("%-20s | %-20s | %-20s | %s%-18s\033[0m | %-20s\n", 
                       jd_to_string(h.jd).c_str(), format_orb(h.orb1).c_str(), format_orb(h.orb2).c_str(), 
                       color.c_str(), format_orb(h.total_orb).c_str(), status.c_str());
            }
        }

        if (hits.empty()) {
            if (html_mode) printf("<tr><td colspan='5' style='text-align:center; color:#e74c3c;'>No simultaneous alignments found within a 5° tolerance.</td></tr>\n");
            else printf("No simultaneous alignments found within a 5° tolerance in this timeframe.\n");
        }
        
        if (html_mode) printf("</table>\n");
        else printf("------------------------------------------------------------------------------------------------------------------------------------------\n");
    }

// Helper used by main() to test whether a CLI token is a valid Rashi or Natal Planet/Lagna
    bool is_valid_rashi_or_natal(const string& token) {
        if (get_rashi_idx(token) != -1) return true;
        if (get_planet_idx(token) != -1) return true;
        return false;
    }

    // =========================================================================
    // MULTI-TARGET RASHI & NATAL PLANET OVERLAP SEARCH (N TARGETS + ASPECTS + MUTUAL + ORB)
    // =========================================================================
    void search_multi_rashi_overlap(const vector<pair<string, string>>& target_pairs,
                                    int search_year, int search_month = 0,
                                    bool include_aspects = false,
                                    bool include_mutual = false,
                                    double orb_limit = -1.0,
                                    int end_year = 0) {
        if (json_mode) return;

        if (target_pairs.size() < 2) {
            printf("Error: Multi-target overlap search requires at least 2 (planet, sign/natal_planet) pairs.\n");
            return;
        }

        if (include_mutual) include_aspects = true;

        struct OverlapTarget {
            int transit_p;      // 0..9 (Lagna..Ketu)
            int target_rashi;   // 0..11
            int natal_p;        // -1 if explicit Rashi target, else 0..9
            double target_deg;  // Exact degree-in-sign [0, 30) when natal_p != -1
            string transit_lbl;
            string target_lbl;
        };

        vector<OverlapTarget> targets;
        targets.reserve(target_pairs.size());
        bool has_natal_target = false;

        for (const auto& pr : target_pairs) {
            int tp = get_planet_idx(pr.first);
            if (tp == -1) {
                printf("Error: Invalid transit planet name '%s'.\n", pr.first.c_str());
                return;
            }

            int r_idx  = get_rashi_idx(pr.second);
            int np_idx = -1;
            double t_deg = 0.0;

            if (r_idx == -1) {
                np_idx = get_planet_idx(pr.second);
                if (np_idx == -1) {
                    printf("Error: Invalid target sign or natal planet '%s'.\n", pr.second.c_str());
                    return;
                }
                double natal_exact_lon = (np_idx == 0) ? norm_lon_360(lagna_lon) : norm_lon_360(planet_lons[np_idx]);
                r_idx = static_cast<int>(natal_exact_lon / 30.0) % 12;
                t_deg = fmod(natal_exact_lon, 30.0);
                has_natal_target = true;
            }

            string tp_lbl = (tp == 0) ? (telugu_mode ? "లగ్నం" : "Lagna") : get_planet_name(tp);
            string tg_lbl;
            if (np_idx != -1) {
                string np_lbl = (np_idx == 0) ? (telugu_mode ? "లగ్నం" : "Lagna") : get_planet_name(np_idx);
                int td = static_cast<int>(t_deg);
                int tm = static_cast<int>((t_deg - td) * 60.0);
                char deg_b[32];
                snprintf(deg_b, sizeof(deg_b), "%02d°%02d'", td, tm);
                tg_lbl = (telugu_mode ? "జన్మ " : "Natal ") + np_lbl + " (" + string(deg_b) + " " + get_rashi_name(r_idx) + ")";
            } else {
                tg_lbl = get_rashi_name(r_idx);
            }

            targets.push_back({tp, r_idx, np_idx, t_deg, tp_lbl, tg_lbl});
        }

        bool strict_orb_mode = (orb_limit > 0.0 && has_natal_target);
        if (orb_limit > 0.0 && !has_natal_target && !html_mode) {
            printf("Note: Orb filter applies to Natal Planet/Lagna targets; Rashi-only queries use full sign boundaries.\n");
        }
        double sub_orb_deg = 2.0; // Automatic ±2° sub-window display in default Rashi/Aspect mode

		double start_jd, end_jd;
        string scope_str;
        if (end_year > 0 && end_year >= search_year && search_month == 0) {
            start_jd  = swe_julday(search_year, 1, 1, 0.0 - location.tz_offset, SE_GREG_CAL);
            end_jd    = swe_julday(end_year + 1, 1, 1, 0.0 - location.tz_offset, SE_GREG_CAL);
            scope_str = "Years: " + to_string(search_year) + " - " + to_string(end_year);
        } else if (search_month > 0) {
            start_jd = swe_julday(search_year, search_month, 1, 0.0 - location.tz_offset, SE_GREG_CAL);
            int next_m = (search_month == 12) ? 1 : (search_month + 1);
            int next_y = (search_month == 12) ? (search_year + 1) : search_year;
            end_jd = swe_julday(next_y, next_m, 1, 0.0 - location.tz_offset, SE_GREG_CAL);
            scope_str = "Month: " + to_string(search_month) + "/" + to_string(search_year);
        } else {
            start_jd = swe_julday(search_year, 1, 1, 0.0 - location.tz_offset, SE_GREG_CAL);
            end_jd   = swe_julday(search_year + 1, 1, 1, 0.0 - location.tz_offset, SE_GREG_CAL);
            scope_str = "Year: " + to_string(search_year);
        }
		
        auto check_vedic_aspect = [](int caster_p, int caster_r, int receiver_r) -> int {
            int dist = (receiver_r - caster_r + 12) % 12 + 1;
            if (dist == 1) return 1;
            if (dist == 7) return 7;
            if (caster_p == 3 && (dist == 4 || dist == 8)) return dist;
            if ((caster_p == 5 || caster_p == 8 || caster_p == 9) && (dist == 5 || dist == 9)) return dist;
            if (caster_p == 7 && (dist == 3 || dist == 10)) return dist;
            return 0;
        };

        // Encodes aspect pair as (fwd * 16 + rev), where fwd = Transit->Natal, rev = Natal->Transit (when mutual)
        auto get_hit_code = [&](const OverlapTarget& tg, int r_cur) -> int {
            if (r_cur == tg.target_rashi) return 16; // fwd=1, rev=0 (In Sign / Conjunction)
            if (!include_aspects) return 0;

            int fwd = check_vedic_aspect(tg.transit_p, r_cur, tg.target_rashi);
            int rev = 0;
            if (include_mutual && tg.natal_p != -1) {
                rev = check_vedic_aspect(tg.natal_p, tg.target_rashi, r_cur);
                if (fwd == 7 && rev == 7) rev = 0; // 7th is already symmetric; keep label clean
            }
            if (fwd == 0 && rev == 0) return 0;
            return (fwd * 16) + rev;
        };

        // Evaluates sign/aspect match + computes max degree-in-sign separation across all Natal targets
        auto eval_state = [&](double jd, vector<int>& out_sig, vector<int>& out_rashis,
                              double& out_max_sep, double req_orb) -> bool {
            out_sig.resize(targets.size());
            out_rashis.resize(targets.size());
            out_max_sep = 0.0;

            for (size_t k = 0; k < targets.size(); k++) {
                double lon = norm_lon_360(get_planet_lon_on_jd(targets[k].transit_p, jd));
                int r_cur  = static_cast<int>(lon / 30.0) % 12;
                int code   = get_hit_code(targets[k], r_cur);
                if (code == 0) return false;

                if (targets[k].natal_p != -1) {
                    double cur_deg = fmod(lon, 30.0);
                    double sep     = std::abs(cur_deg - targets[k].target_deg);
                    if (req_orb > 0.0 && sep > req_orb) return false;
                    if (sep > out_max_sep) out_max_sep = sep;
                }

                out_sig[k]    = code;
                out_rashis[k] = r_cur;
            }
            return true;
        };

        // Initial state summary at start_jd
        string init_str = "";
        for (size_t k = 0; k < targets.size(); k++) {
            double lon0 = norm_lon_360(get_planet_lon_on_jd(targets[k].transit_p, start_jd));
            int r0 = static_cast<int>(lon0 / 30.0) % 12;
            if (k > 0) init_str += ", ";
            init_str += targets[k].transit_lbl + (telugu_mode ? " " : " in ") + get_rashi_name(r0);
        }

        string mode_en = include_mutual  ? "PLACEMENT + MUTUAL ASPECTS" :
                         include_aspects ? "PLACEMENT + VEDIC ASPECTS"  : "SIMULTANEOUS PLACEMENT";
        if (strict_orb_mode) {
            char ob[32]; snprintf(ob, sizeof(ob), " [STRICT ±%.1f° ORB]", orb_limit);
            mode_en += ob;
        } else if (has_natal_target) {
            mode_en += " + ±2° ORB PEAKS";
        }
        string count_en = (targets.size() == 2) ? "DUAL" : ((targets.size() == 3) ? "TRIPLE" : (to_string(targets.size()) + "-WAY"));

        if (html_mode) {
            printf("<h3 style='color: var(--accent); margin-top: 25px;'>%s TRANSIT OVERLAP SEARCH (%s)</h3>",
                   count_en.c_str(), mode_en.c_str());
            printf("<p style='color:#ccc;'>");
            for (size_t k = 0; k < targets.size(); k++) {
                printf("<b>Target %zu:</b> %s %s %s<br>", k + 1,
                       targets[k].transit_lbl.c_str(),
                       include_mutual ? "mutually with" : (include_aspects ? "on/aspecting" : "in"),
                       targets[k].target_lbl.c_str());
            }
            printf("<b>Scope:</b> %s</p>", scope_str.c_str());
            printf("<p style='color:#888;'><b>%s:</b> %s</p>",
                   telugu_mode ? "ప్రారంభ స్థితి" : "Initial State", init_str.c_str());
            printf("<table class='data-table'><tr><th>%s</th><th>%s</th><th>%s</th><th>%s</th></tr>\n",
                   telugu_mode ? "ప్రవేశ సమయం (ENTER)" : "Window Start (ENTER)",
                   telugu_mode ? "నిష్క్రమణ (EXIT)" : "Window End (EXIT)",
                   telugu_mode ? "వ్యవధి" : "Duration",
                   telugu_mode ? "సరిపోలిన వివరాలు" : "Match Details");
        } else {
            printf("\n=== %s TRANSIT OVERLAP SEARCH (%s) ===\n", count_en.c_str(), mode_en.c_str());
            for (size_t k = 0; k < targets.size(); k++) {
                printf("Target %zu : %s %s %s\n", k + 1,
                       targets[k].transit_lbl.c_str(),
                       include_mutual ? "mutually with" : (include_aspects ? "on/aspecting" : "in"),
                       targets[k].target_lbl.c_str());
            }
            printf("Scope    : %s\n", scope_str.c_str());
            printf("Initial  : %s\n", init_str.c_str());
            printf("------------------------------------------------------------------------------------------------------------------------------------------\n");
            printf(" %-20s | %-20s | %-15s | %s\n", "Window Start (ENTER)", "Window End (EXIT)", "Duration", "Match Details");
            printf("------------------------------------------------------------------------------------------------------------------------------------------\n");
        }

        auto fmt_sep = [](double sep) -> string {
            int sd = static_cast<int>(sep);
            int sm = static_cast<int>(round((sep - sd) * 60.0));
            if (sm >= 60) { sd++; sm -= 60; }
            char b[32]; snprintf(b, sizeof(b), "%d°%02d'", sd, sm);
            return string(b);
        };

        auto fmt_dur_compact = [](double days, bool ongoing) -> string {
            int total_m = static_cast<int>(days * 1440.0);
            int d = total_m / 1440;
            int h = (total_m % 1440) / 60;
            int m = total_m % 60;
            char b[48];
            if (d >= 2) snprintf(b, sizeof(b), "%dd %dh%s", d, h, ongoing ? "+" : "");
            else        snprintf(b, sizeof(b), "%dh %dm%s", d * 24 + h, m, ongoing ? "+" : "");
            return string(b);
        };

        auto asp_ord = [](int h) -> string {
            return to_string(h) + ((h == 3) ? "rd" : "th");
        };

        auto format_details = [&](const vector<int>& sig, const vector<int>& rashis) -> string {
            string res = "";
            for (size_t k = 0; k < targets.size(); k++) {
                if (k > 0) res += " | ";
                int fwd = sig[k] / 16;
                int rev = sig[k] % 16;
                string h_str;
                if (fwd == 1) {
                    h_str = "In " + get_short_rashi(rashis[k]);
                } else if (fwd > 0 && rev > 0) {
                    h_str = "Mut(" + asp_ord(fwd) + "/N-" + asp_ord(rev) + " " + get_short_rashi(rashis[k]) + ")";
                } else if (fwd > 0) {
                    h_str = asp_ord(fwd) + " Asp(" + get_short_rashi(rashis[k]) + ")";
                } else {
                    h_str = "N-" + asp_ord(rev) + "->T(" + get_short_rashi(rashis[k]) + ")";
                }
                res += targets[k].transit_lbl + ": " + h_str;
            }
            return res;
        };

        // Determine fastest transit body for adaptive stepping
        bool has_lagna = false, has_moon = false;
        for (const auto& t : targets) {
            if (t.transit_p == 0) has_lagna = true;
            if (t.transit_p == 2) has_moon  = true;
        }

        // Scans inside an already-matched sign/aspect window for exact ±sub_orb_deg sub-windows
        auto scan_and_emit_orb_subwindows = [&](double w_start, double w_end) {
            if (!has_natal_target) return;

            double sub_step = has_lagna ? (1.0 / 1440.0) : (has_moon ? (10.0 / 1440.0) : (2.0 / 24.0));
            if (w_end - w_start < sub_step * 4.0) sub_step = std::max(1.0 / 1440.0, (w_end - w_start) / 20.0);

            struct OrbHit {
                double s_jd, e_jd, peak_jd, min_sep;
                bool ongoing_end;
            };
            vector<OrbHit> orb_hits;

            vector<int> s1, r1, sm, rm;
            double sep_val = 999.0, mid_sep = 999.0;
            double global_best_sep = 999.0, global_best_jd = w_start;

            bool in_orb = false;
            double o_start = w_start, o_best_sep = 999.0, o_best_jd = w_start;

            if (eval_state(w_start, s1, r1, sep_val, -1.0)) {
                global_best_sep = sep_val; global_best_jd = w_start;
                if (sep_val <= sub_orb_deg) {
                    in_orb = true; o_start = w_start; o_best_sep = sep_val; o_best_jd = w_start;
                }
            }

            double p_jd = w_start;
            while (p_jd < w_end - 1e-9) {
                double c_jd = std::min(p_jd + sub_step, w_end);
                bool valid_sign = eval_state(c_jd, s1, r1, sep_val, -1.0);
                if (valid_sign && sep_val < global_best_sep) {
                    global_best_sep = sep_val; global_best_jd = c_jd;
                }
                bool ok_orb = valid_sign && (sep_val <= sub_orb_deg);

                if (!in_orb && ok_orb) {
                    double lo = p_jd, hi = c_jd;
                    for (int bi = 0; bi < 14; bi++) {
                        double mid = (lo + hi) * 0.5;
                        if (eval_state(mid, sm, rm, mid_sep, sub_orb_deg)) hi = mid;
                        else lo = mid;
                    }
                    o_start = (lo + hi) * 0.5;
                    in_orb = true; o_best_sep = sep_val; o_best_jd = c_jd;
                } else if (in_orb && ok_orb) {
                    if (sep_val < o_best_sep) { o_best_sep = sep_val; o_best_jd = c_jd; }
                } else if (in_orb && !ok_orb) {
                    double lo = p_jd, hi = c_jd;
                    for (int bi = 0; bi < 14; bi++) {
                        double mid = (lo + hi) * 0.5;
                        if (eval_state(mid, sm, rm, mid_sep, sub_orb_deg)) lo = mid;
                        else hi = mid;
                    }
                    orb_hits.push_back({o_start, (lo + hi) * 0.5, o_best_jd, o_best_sep, false});
                    in_orb = false;
                }
                p_jd = c_jd;
            }
            if (in_orb) {
                orb_hits.push_back({o_start, w_end, o_best_jd, o_best_sep, true});
            }

            if (!orb_hits.empty()) {
                for (const auto& oh : orb_hits) {
                    string odur = fmt_dur_compact(oh.e_jd - oh.s_jd, oh.ongoing_end);
                    string psep = fmt_sep(oh.min_sep);
                    if (html_mode) {
                        printf("<tr style='background:rgba(241,196,15,0.08); font-size:13px;'>"
                               "<td style='padding-left:20px; color:#f1c40f;'>&#8627; %s</td>"
                               "<td style='color:#f1c40f;'>%s</td>"
                               "<td style='color:#f1c40f;'>%s</td>"
                               "<td style='color:#f1c40f;'><b>[±%.0f° Exact Orb]</b> Peak: %s (MaxSep: %s)</td></tr>\n",
                               jd_to_string(oh.s_jd).c_str(), jd_to_string(oh.e_jd).c_str(),
                               odur.c_str(), sub_orb_deg, jd_to_string(oh.peak_jd).c_str(), psep.c_str());
                    } else {
                        printf("   \033[1;33m-> %-17s | %-19s | %-15s | [±%.0f° Orb] Peak: %s (MaxSep %s)\033[0m\n",
                               jd_to_string(oh.s_jd).c_str(), jd_to_string(oh.e_jd).c_str(),
                               odur.c_str(), sub_orb_deg, jd_to_string(oh.peak_jd).c_str(), psep.c_str());
                    }
                }
            } else if (global_best_sep < 900.0) {
                string csep = fmt_sep(global_best_sep);
                if (html_mode) {
                    printf("<tr style='font-size:12px; color:#888;'><td colspan='4' style='padding-left:20px;'>"
                           "&#8627; No simultaneous ±%.0f° orb overlap inside this window (Closest approach: %s, MaxSep %s)</td></tr>\n",
                           sub_orb_deg, jd_to_string(global_best_jd).c_str(), csep.c_str());
                } else {
                    printf("   \033[0;90m-> [±%.0f° Orb] No simultaneous ≤%.0f° hit in window (Closest: %s, MaxSep %s)\033[0m\n",
                           sub_orb_deg, sub_orb_deg, jd_to_string(global_best_jd).c_str(), csep.c_str());
                }
            }
        };

        auto emit_window = [&](double w_start, double w_end, const vector<int>& sig, const vector<int>& rashis,
                               bool ongoing_end, double peak_jd, double min_sep) {
            double duration_days = w_end - w_start;
            int dur_h = static_cast<int>(duration_days * 24.0);
            int dur_m = static_cast<int>((duration_days * 24.0 - dur_h) * 60.0);
            char dur_buf[64];
            snprintf(dur_buf, sizeof(dur_buf), "%dh %dm%s", dur_h, dur_m, ongoing_end ? "+" : "");
            string det = format_details(sig, rashis);

            if (strict_orb_mode) {
                det += " | Peak: " + jd_to_string(peak_jd).substr(0, 16) + " (Sep " + fmt_sep(min_sep) + ")";
            }

            if (html_mode) {
                const char* c_in = strict_orb_mode ? "#f1c40f" : "#3498db";
                printf("<tr><td><b style='color:%s;'>%s</b></td><td><b style='color:#e74c3c;'>%s</b></td><td>%s</td><td>%s</td></tr>\n",
                       c_in, jd_to_string(w_start).c_str(), jd_to_string(w_end).c_str(), dur_buf, det.c_str());
            } else {
                const char* c_in = strict_orb_mode ? "\033[1;33m" : "\033[1;34m";
                printf(" %s%-19s\033[0m | \033[1;31m%-19s\033[0m | %-15s | %s\n",
                       c_in, jd_to_string(w_start).c_str(), jd_to_string(w_end).c_str(), dur_buf, det.c_str());
            }

            // In default (non-strict-orb) mode, automatically show compact ±2° exact orb sub-windows
            if (!strict_orb_mode && has_natal_target) {
                scan_and_emit_orb_subwindows(w_start, w_end);
            }
        };

		// Adaptive macro-step
        bool has_inner_or_mars = false;
        for (const auto& t : targets) {
            if (t.transit_p == 1 || t.transit_p == 3 || t.transit_p == 4 || t.transit_p == 6) {
                has_inner_or_mars = true;
            }
        }
        double step;
        if (has_lagna) {
            step = strict_orb_mode ? (2.0 / 1440.0) : (5.0 / 1440.0);
        } else if (has_moon) {
            step = strict_orb_mode ? (10.0 / 1440.0) : (20.0 / 1440.0);
        } else if (has_inner_or_mars) {
            step = 1.0 / 24.0; // 1 hour
        } else {
            // Only slow planets (Guru, Shani, Rahu, Ketu): < 0.25°/day
            step = (strict_orb_mode && orb_limit < 0.5) ? (1.0 / 24.0) : (4.0 / 24.0);
        }
        double req_orb = strict_orb_mode ? orb_limit : -1.0;

        bool in_window = false;
        double window_start = start_jd;
        double best_peak_jd = start_jd, best_min_sep = 999.0;
        vector<int> active_sig, active_rashis, cur_sig, cur_rashis, mid_sig, mid_rashis;
        double cur_sep = 0.0, mid_sep = 0.0;
        int hits = 0;

        if (eval_state(start_jd, cur_sig, cur_rashis, cur_sep, req_orb)) {
            in_window     = true;
            window_start  = start_jd;
            active_sig    = cur_sig;
            active_rashis = cur_rashis;
            best_peak_jd  = start_jd;
            best_min_sep  = cur_sep;
        }

        double prev_jd = start_jd;
        while (prev_jd < end_jd - 1e-9) {
            double jd = std::min(prev_jd + step, end_jd);
            bool ok   = eval_state(jd, cur_sig, cur_rashis, cur_sep, req_orb);

            if (!in_window && ok) {
                double t_low = prev_jd, t_high = jd;
                for (int bi = 0; bi < 18; bi++) {
                    double t_mid = (t_low + t_high) * 0.5;
                    if (eval_state(t_mid, mid_sig, mid_rashis, mid_sep, req_orb)) t_high = t_mid;
                    else t_low = t_mid;
                }
                window_start  = (t_low + t_high) * 0.5;
                in_window     = true;
                active_sig    = cur_sig;
                active_rashis = cur_rashis;
                best_peak_jd  = jd;
                best_min_sep  = cur_sep;
            } else if (in_window && !ok) {
                double t_low = prev_jd, t_high = jd;
                for (int bi = 0; bi < 18; bi++) {
                    double t_mid = (t_low + t_high) * 0.5;
                    bool m_ok = eval_state(t_mid, mid_sig, mid_rashis, mid_sep, req_orb);
                    if (m_ok && mid_sig == active_sig) t_low = t_mid;
                    else t_high = t_mid;
                }
                double window_end = (t_low + t_high) * 0.5;
                emit_window(window_start, window_end, active_sig, active_rashis, false, best_peak_jd, best_min_sep);
                hits++;
                in_window = false;
            } else if (in_window && ok) {
                if (cur_sig != active_sig) {
                    double t_low = prev_jd, t_high = jd;
                    for (int bi = 0; bi < 18; bi++) {
                        double t_mid = (t_low + t_high) * 0.5;
                        bool m_ok = eval_state(t_mid, mid_sig, mid_rashis, mid_sep, req_orb);
                        if (m_ok && mid_sig == active_sig) t_low = t_mid;
                        else t_high = t_mid;
                    }
                    double t_edge = (t_low + t_high) * 0.5;
                    emit_window(window_start, t_edge, active_sig, active_rashis, false, best_peak_jd, best_min_sep);
                    hits++;
                    window_start  = t_edge;
                    active_sig    = cur_sig;
                    active_rashis = cur_rashis;
                    best_peak_jd  = jd;
                    best_min_sep  = cur_sep;
                } else if (cur_sep < best_min_sep) {
                    best_min_sep = cur_sep;
                    best_peak_jd = jd;
                }
            }

            prev_jd = jd;
        }

        if (in_window) {
            emit_window(window_start, end_jd, active_sig, active_rashis, true, best_peak_jd, best_min_sep);
            hits++;
        }

        if (hits == 0) {
            if (html_mode) printf("<tr><td colspan='4' style='text-align:center; color:#888;'>No simultaneous overlap found in this timeframe.</td></tr>\n");
            else           printf(" No simultaneous overlap found in this timeframe.\n");
        }

        if (html_mode) printf("</table>\n");
        else           printf("------------------------------------------------------------------------------------------------------------------------------------------\n");
    }

// =========================================================================
    // MULTI-PLANET SAME-RASHI / SAME-DEGREE RETURN & RESONANCE SCANNER
    // =========================================================================
    void search_planetary_returns(int start_year, int end_year, int search_month = 0,
                                  double orb_deg = 2.0, int min_matches = 2,
                                  int exclude_mask = 0, bool sort_by_time = false) {
        if (json_mode) return;

        if (end_year <= 0) end_year = start_year;
        if (end_year < start_year) std::swap(start_year, end_year);
        if (orb_deg <= 0.0 || orb_deg > 30.0) orb_deg = 2.0;
        if (min_matches < 1) min_matches = 2;

        double start_jd, end_jd;
        string scope_str;
        if (search_month >= 1 && search_month <= 12) {
            start_jd = swe_julday(start_year, search_month, 1, 0.0 - location.tz_offset, SE_GREG_CAL);
            int next_m = (search_month == 12) ? 1 : (search_month + 1);
            int next_y = (search_month == 12) ? (start_year + 1) : start_year;
            end_jd = swe_julday(next_y, next_m, 1, 0.0 - location.tz_offset, SE_GREG_CAL);
            scope_str = "Month: " + to_string(search_month) + "/" + to_string(start_year);
        } else {
            start_jd = swe_julday(start_year, 1, 1, 0.0 - location.tz_offset, SE_GREG_CAL);
            end_jd   = swe_julday(end_year + 1, 1, 1, 0.0 - location.tz_offset, SE_GREG_CAL);
            scope_str = (start_year == end_year)
                      ? ("Year: " + to_string(start_year))
                      : ("Years: " + to_string(start_year) + " - " + to_string(end_year));
        }

        // Reference positions (Lagna excluded: planets 1..9 only)
        double ref_lon[10] = {0.0}, ref_deg[10] = {0.0};
        int ref_rashi[10] = {0};
        vector<int> active_planets;
        string excl_list = "", active_list = "";

        for (int p = 1; p <= 9; p++) {
            ref_lon[p]   = norm_lon_360(planet_lons[p]);
            ref_rashi[p] = static_cast<int>(ref_lon[p] / 30.0) % 12;
            ref_deg[p]   = fmod(ref_lon[p], 30.0);

            if (exclude_mask & (1 << p)) {
                if (!excl_list.empty()) excl_list += ", ";
                excl_list += get_planet_name(p);
            } else {
                active_planets.push_back(p);
                int rd = static_cast<int>(ref_deg[p]);
                int rm = static_cast<int>((ref_deg[p] - rd) * 60.0);
                char tb[48];
                snprintf(tb, sizeof(tb), "%s(%02d°%02d' %s)",
                         get_planet_name(p).c_str(), rd, rm, get_short_rashi(ref_rashi[p]).c_str());
                if (!active_list.empty()) active_list += " | ";
                active_list += tb;
            }
        }
        if (excl_list.empty()) excl_list = "None (Lagna excluded by default)";
        else                   excl_list = "Lagna, " + excl_list;

        if (active_planets.empty()) {
            printf("Error: All planets were excluded. Nothing left to scan.\n");
            return;
        }

        // Conservative upper-bound geocentric daily motion (deg/day) for mathematically safe jumps
        static const double max_spd[10] = {0.0, 1.15, 16.50, 1.00, 2.50, 0.35, 1.50, 0.25, 0.50, 0.50};

        auto is_p_in_zone = [&](int p, double jd) -> bool {
            double lon = norm_lon_360(get_planet_lon_on_jd(p, jd));
            int r = static_cast<int>(lon / 30.0) % 12;
            if (r != ref_rashi[p]) return false;
            return std::abs(fmod(lon, 30.0) - ref_deg[p]) <= orb_deg;
        };

        auto ang_dist = [&](int p, double jd) -> double {
            double lon = norm_lon_360(get_planet_lon_on_jd(p, jd));
            double d = std::abs(lon - ref_lon[p]);
            return (d > 180.0) ? (360.0 - d) : d;
        };

        // --- PHASE 1: INDEPENDENT PER-PLANET RETURN WINDOWS ---
        vector<pair<double, double>> p_windows[10];
        bool both_nodes_active = (!(exclude_mask & (1 << 8)) && !(exclude_mask & (1 << 9)));

        for (int p : active_planets) {
            if (p == 9 && both_nodes_active) {
                // Ketu is strictly opposite Rahu: mirror exact intervals to prevent microsecond jitter
                p_windows[9] = p_windows[8];
                continue;
            }

            double base_fine = (p == 2) ? (10.0 / 1440.0)
                             : ((p == 1 || p == 3 || p == 4 || p == 6) ? (1.0 / 24.0) : (4.0 / 24.0));
            double fine_step = std::min(base_fine, std::max(1.0 / 1440.0, (orb_deg * 0.4) / max_spd[p]));

            bool inside = is_p_in_zone(p, start_jd);
            double w_start = start_jd;
            double prev_jd = start_jd;

            while (prev_jd < end_jd - 1e-9) {
                double step = fine_step;
                if (!inside) {
                    double dist = ang_dist(p, prev_jd);
                    if (dist > orb_deg + (2.0 * max_spd[p] * fine_step)) {
                        double safe_jump = 0.75 * (dist - orb_deg) / max_spd[p];
                        step = std::min(15.0, std::max(fine_step, safe_jump));
                    }
                }

                double cur_jd = std::min(prev_jd + step, end_jd);
                bool cur_in = is_p_in_zone(p, cur_jd);

                if (!inside && cur_in) {
                    double lo = prev_jd, hi = cur_jd;
                    for (int bi = 0; bi < 18; bi++) {
                        double mid = (lo + hi) * 0.5;
                        if (is_p_in_zone(p, mid)) hi = mid;
                        else lo = mid;
                    }
                    w_start = (lo + hi) * 0.5;
                    inside = true;
                } else if (inside && !cur_in) {
                    double lo = prev_jd, hi = cur_jd;
                    for (int bi = 0; bi < 18; bi++) {
                        double mid = (lo + hi) * 0.5;
                        if (is_p_in_zone(p, mid)) lo = mid;
                        else hi = mid;
                    }
                    p_windows[p].push_back({w_start, (lo + hi) * 0.5});
                    inside = false;
                }
                prev_jd = cur_jd;
            }

            if (inside) {
                p_windows[p].push_back({w_start, end_jd});
            }
        }

        // --- PHASE 2: SWEEP-LINE INTERSECTION ACROSS ALL ACTIVE PLANETS ---
        struct SweepEv {
            double jd;
            int delta; // +1 enter, -1 exit
            int p;
        };
        vector<SweepEv> events;
        for (int p : active_planets) {
            for (const auto& w : p_windows[p]) {
                events.push_back({w.first, +1, p});
                events.push_back({w.second, -1, p});
            }
        }

        sort(events.begin(), events.end(), [](const SweepEv& a, const SweepEv& b) {
            if (std::abs(a.jd - b.jd) > 1e-8) return a.jd < b.jd;
            return a.delta < b.delta;
        });

        struct ReturnHit {
            double start_jd;
            double end_jd;
            int mask;
            int indep_count;
            double peak_jd;
            double min_max_sep;
            double p_sep[10];
            bool is_ref_epoch;
        };

        auto eval_mask_max_sep = [&](int mask, double jd, double out_seps[10]) -> double {
            double mx = 0.0;
            for (int p = 1; p <= 9; p++) {
                if (mask & (1 << p)) {
                    double lon = norm_lon_360(get_planet_lon_on_jd(p, jd));
                    double sep = std::abs(fmod(lon, 30.0) - ref_deg[p]);
                    out_seps[p] = sep;
                    if (sep > mx) mx = sep;
                } else {
                    out_seps[p] = 0.0;
                }
            }
            return mx;
        };

        vector<ReturnHit> hits;
        int cur_mask = 0;
        double prev_ev_jd = start_jd;

        size_t ei = 0;
        while (ei < events.size()) {
            double cur_ev_jd = events[ei].jd;

            if (cur_mask != 0 && (cur_ev_jd - prev_ev_jd) >= (1.0 / 1440.0)) {
                int raw_cnt = 0;
                for (int p = 1; p <= 9; p++) if (cur_mask & (1 << p)) raw_cnt++;
                bool both_nodes = ((cur_mask & (1 << 8)) && (cur_mask & (1 << 9)));
                int indep_cnt = raw_cnt - (both_nodes ? 1 : 0);

                if (indep_cnt >= min_matches) {
                    ReturnHit h{};
                    h.start_jd     = prev_ev_jd;
                    h.end_jd       = cur_ev_jd;
                    h.mask         = cur_mask;
                    h.indep_count  = indep_cnt;
                    h.is_ref_epoch = (prev_ev_jd <= tjd_ut && tjd_ut <= cur_ev_jd);

                    // Locate tightest simultaneous peak inside [prev_ev_jd, cur_ev_jd]
                    const int SAMPLES = 32;
                    double best_jd = (prev_ev_jd + cur_ev_jd) * 0.5;
                    double best_sep = 999.0;
                    double tmp_seps[10];

                    for (int s = 0; s <= SAMPLES; s++) {
                        double t = prev_ev_jd + ((cur_ev_jd - prev_ev_jd) * s) / SAMPLES;
                        double mx = eval_mask_max_sep(cur_mask, t, tmp_seps);
                        if (mx < best_sep) { best_sep = mx; best_jd = t; }
                    }
                    // Local golden-section refinement around best sample
                    double span = (cur_ev_jd - prev_ev_jd) / SAMPLES;
                    double lo = std::max(prev_ev_jd, best_jd - span);
                    double hi = std::min(cur_ev_jd,  best_jd + span);
                    for (int ri = 0; ri < 14; ri++) {
                        double m1 = lo + (hi - lo) * 0.381966;
                        double m2 = hi - (hi - lo) * 0.381966;
                        double s1 = eval_mask_max_sep(cur_mask, m1, tmp_seps);
                        double s2 = eval_mask_max_sep(cur_mask, m2, tmp_seps);
                        if (s1 < s2) hi = m2;
                        else         lo = m1;
                    }
                    h.peak_jd     = (lo + hi) * 0.5;
                    h.min_max_sep = eval_mask_max_sep(cur_mask, h.peak_jd, h.p_sep);
                    hits.push_back(h);
                }
            }

            // Apply all events occurring at this timestamp simultaneously
            while (ei < events.size() && std::abs(events[ei].jd - cur_ev_jd) <= 1e-8) {
                if (events[ei].delta > 0) cur_mask |=  (1 << events[ei].p);
                else                      cur_mask &= ~(1 << events[ei].p);
                ei++;
            }
            prev_ev_jd = cur_ev_jd;
        }

        // --- HEADER ---
        if (html_mode) {
            printf("<h2 style='color: var(--accent); margin-top: 25px;'>%s</h2>\n",
                   telugu_mode ? "బహుళ గ్రహ సమాన డిగ్రీ పునరావృత శోధన"
                               : "MULTI-PLANET EXACT RETURN / RESONANCE SCANNER");
            printf("<p style='color:#ccc;'><b>Scope:</b> %s &nbsp;|&nbsp; <b>Orb:</b> &plusmn;%.2f&deg; (Same Rashi) &nbsp;|&nbsp; <b>Min Matches:</b> %d+<br>"
                   "<b>Excluded:</b> %s<br><span style='font-size:12px; color:#888;'><b>Targets:</b> %s</span></p>\n",
                   scope_str.c_str(), orb_deg, min_matches, excl_list.c_str(), active_list.c_str());
        } else {
            printf("\n====================================================================================================================================================\n");
            printf("=== MULTI-PLANET EXACT RETURN / RESONANCE SCANNER (SAME RASHI + EXACT DEGREE) ===\n");
            printf("Scope       : %s | Orb: ±%.2f° (Left & Right) | Min Matches: %d+ | Order: %s\n",
                   scope_str.c_str(), orb_deg, min_matches, sort_by_time ? "Chronological" : "Grouped by Match Count (2, 3, 4...)");
            printf("Excluded    : %s\n", excl_list.c_str());
            printf("Axis Rule   : Rahu/Ketu are locked 180° apart and count as 1 independent axis (Ra/Ke) when both are active.\n");
            printf("Ref Targets : %s\n", active_list.c_str());
            printf("====================================================================================================================================================\n");
        }

        if (hits.empty()) {
            if (html_mode) printf("<p style='color:#e74c3c;'>No %d+ simultaneous planetary return matches found within ±%.2f° in this range.</p>\n", min_matches, orb_deg);
            else           printf(" No %d+ simultaneous planetary return matches found within ±%.2f° in this range.\n====================================================================================================================================================\n", min_matches, orb_deg);
            return;
        }

        auto fmt_sep = [](double sep) -> string {
            int sd = static_cast<int>(sep);
            int sm = static_cast<int>(round((sep - sd) * 60.0));
            if (sm >= 60) { sd++; sm -= 60; }
            char b[32]; snprintf(b, sizeof(b), "%d°%02d'", sd, sm);
            return string(b);
        };

        auto fmt_dur = [](double days) -> string {
            int total_m = static_cast<int>(round(days * 1440.0));
            int d = total_m / 1440;
            int h = (total_m % 1440) / 60;
            int m = total_m % 60;
            char b[48];
            if (d >= 2) snprintf(b, sizeof(b), "%dd %dh", d, h);
            else        snprintf(b, sizeof(b), "%dh %dm", d * 24 + h, m);
            return string(b);
        };

        auto format_matched_list = [&](const ReturnHit& h) -> string {
            string res = "";
            bool both_n = ((h.mask & (1 << 8)) && (h.mask & (1 << 9)));
            for (int p = 1; p <= 9; p++) {
                if (!(h.mask & (1 << p))) continue;
                if (p == 9 && both_n) continue;
                if (!res.empty()) res += " + ";
                string pname = (p == 8 && both_n) ? (telugu_mode ? "రాహు/కేతు" : "Ra/Ke") : get_planet_name(p);
                res += pname + "(" + fmt_sep(h.p_sep[p]) + ")";
            }
            if (h.is_ref_epoch) res += " [REF EPOCH]";
            return res;
        };

        auto print_table_header = [&](const string& section_title) {
            if (html_mode) {
                if (!section_title.empty()) printf("<h3 style='color:#f1c40f; margin-top:18px;'>%s</h3>\n", section_title.c_str());
                printf("<table class='data-table'><tr><th>Hits</th><th>Window Start (ENTER)</th><th>Window End (EXIT)</th><th>Duration</th><th>Peak Time (MaxSep)</th><th>Matched Planets (Sep at Peak)</th></tr>\n");
            } else {
                if (!section_title.empty()) printf("\n--- %s ---\n", section_title.c_str());
                printf("----------------------------------------------------------------------------------------------------------------------------------------------------\n");
                printf(" %-6s | %-19s | %-19s | %-10s | %-26s | %s\n",
                       "Hits", "Window Start", "Window End", "Duration", "Peak Time (MaxSep)", "Matched Planets (Sep at Peak)");
                printf("----------------------------------------------------------------------------------------------------------------------------------------------------\n");
            }
        };

        auto emit_row = [&](const ReturnHit& h) {
            string dur_s  = fmt_dur(h.end_jd - h.start_jd);
            string peak_s = jd_to_string(h.peak_jd).substr(0, 16) + " (" + fmt_sep(h.min_max_sep) + ")";
            string m_list = format_matched_list(h);

            if (html_mode) {
                const char* col = (h.indep_count >= 4) ? "#e056fd" : ((h.indep_count == 3) ? "#f1c40f" : "#3498db");
                printf("<tr><td style='color:%s; font-weight:bold;'>%d</td><td>%s</td><td>%s</td><td>%s</td><td>%s</td><td>%s</td></tr>\n",
                       col, h.indep_count, jd_to_string(h.start_jd).c_str(), jd_to_string(h.end_jd).c_str(),
                       dur_s.c_str(), peak_s.c_str(), m_list.c_str());
            } else {
                const char* ansi = (h.indep_count >= 4) ? "\033[1;95m" : ((h.indep_count == 3) ? "\033[1;33m" : "\033[1;36m");
                printf(" %s[%d Hit]\033[0m | %-19s | %-19s | %-10s | %-26s | %s\n",
                       ansi, h.indep_count,
                       jd_to_string(h.start_jd).c_str(), jd_to_string(h.end_jd).c_str(),
                       dur_s.c_str(), peak_s.c_str(), m_list.c_str());
            }
        };

        int max_k = 0;
        int tier_counts[10] = {0};
        for (const auto& h : hits) {
            if (h.indep_count > max_k) max_k = h.indep_count;
            if (h.indep_count < 10) tier_counts[h.indep_count]++;
        }

        if (sort_by_time) {
            print_table_header("");
            for (const auto& h : hits) emit_row(h);
            if (html_mode) printf("</table>\n");
        } else {
            // Grouped ascending: 2-Planet Matches, followed by 3-Planet, 4-Planet, ...
            for (int k = min_matches; k <= max_k; k++) {
                if (tier_counts[k] == 0) continue;
                char hdr[96];
                snprintf(hdr, sizeof(hdr), "%d-PLANET SIMULTANEOUS RETURN MATCHES (%d window%s)",
                         k, tier_counts[k], (tier_counts[k] == 1 ? "" : "s"));
                print_table_header(hdr);
                for (const auto& h : hits) {
                    if (h.indep_count == k) emit_row(h);
                }
                if (html_mode) printf("</table>\n");
            }
        }

        // Summary Footer
        string sum_str = "";
        for (int k = min_matches; k <= max_k; k++) {
            if (tier_counts[k] > 0) {
                if (!sum_str.empty()) sum_str += " | ";
                sum_str += to_string(k) + "-Planet: " + to_string(tier_counts[k]);
            }
        }

        if (html_mode) {
            printf("<p style='color:#888; font-size:13px; margin-top:10px;'><b>Summary:</b> %s (Total: %zu)</p>\n", sum_str.c_str(), hits.size());
        } else {
            printf("----------------------------------------------------------------------------------------------------------------------------------------------------\n");
            printf("Summary : %s (Total: %zu windows)\n", sum_str.c_str(), hits.size());
            printf("====================================================================================================================================================\n");
        }
    }
	
void search_planet_all_transits(string p_name, int search_year, bool show_padas = false) {
        int p_idx = get_planet_idx(p_name);
        if (p_idx == -1) { printf("Error: Planet '%s' not recognized.\n", p_name.c_str()); return; }

        double start_jd = swe_julday(search_year, 1, 1, 0.0 - location.tz_offset, SE_GREG_CAL);
        double end_jd = swe_julday(search_year + 1, 1, 1, 0.0 - location.tz_offset, SE_GREG_CAL);

        string print_src = (p_idx == 0) ? (telugu_mode ? "లగ్నం" : "Lagna") : (telugu_mode ? get_planet_name(p_idx) : string(p_names_full[p_idx]));

        double start_lon = get_planet_lon_on_jd(p_idx, start_jd);
        int start_rashi = (int)(start_lon / 30.0);
        int start_nak = (int)(start_lon / (360.0 / 27.0));
        int start_pada = (int)(start_lon / (360.0 / 108.0)) % 4 + 1;

        printf("\n=== RASHI & NAKSHATRA TRANSIT SEARCH ===\n");
        printf("Transit Source : %s\n", print_src.c_str());
        printf("Scope          : Year %d\n", search_year);
        
        if (telugu_mode) {
            printf("ప్రారంభ స్థితి   : %s రాశి, %s నక్షత్రం (%dవ పాదం)\n", te_rashi_names[start_rashi], te_nak_names[start_nak], start_pada);
        } else {
            printf("Initial State  : %s Rashi, %s Nakshatra (Pada %d)\n", rashi_names[start_rashi], nak_names[start_nak], start_pada);
        }
        
        printf("------------------------------------------------------------------------------------------------------\n");
        printf(" %-19s | %-16s | %-45s\n", "Date & Time", "Movement", "Event Profile");
        printf("------------------------------------------------------------------------------------------------------\n");

        double step = (p_idx == 2) ? 0.05 : 0.25; 
        if (p_idx == 0) step = 1.0 / 1440.0;
        
        int planets_se[] = {SE_SUN, SE_MOON, SE_MARS, SE_MERCURY, SE_JUPITER, SE_VENUS, SE_SATURN, node_calc_type, node_calc_type};
        int se_p = (p_idx > 0 && p_idx <= 9) ? planets_se[p_idx - 1] : 0;
        
        double prev_xx[6]; char serr[256];
        if (p_idx > 0) swe_calc_ut(start_jd - step, se_p, iflag, prev_xx, serr);
        
        double prev_lon = get_planet_lon_on_jd(p_idx, start_jd - step);
        double prev_speed = (p_idx > 0 && p_idx < 8) ? prev_xx[3] : 1.0; 

        int prev_rashi = (int)(prev_lon / 30.0);
        int prev_nak = (int)(prev_lon / (360.0 / 27.0));
        
        double pada_size = 360.0 / 108.0;
        int prev_pada = (int)(prev_lon / pada_size);
        
        int hits = 0;
        struct Event { double jd; string dir; string desc; };
        vector<Event> events;

        for (double jd = start_jd; jd < end_jd; jd += step) {
            double lon = get_planet_lon_on_jd(p_idx, jd);
            int curr_rashi = (int)(lon / 30.0);
            int curr_nak = (int)(lon / (360.0 / 27.0));
            int curr_pada = (int)(lon / pada_size);
            
            double d_move = fmod(lon - prev_lon + 360.0, 360.0);
            if (d_move > 180.0) d_move -= 360.0;
            bool is_retro = (d_move < 0);
            string dir = is_retro ? "Retrograde" : "Direct";

            double curr_xx[6];
            if (p_idx > 0) swe_calc_ut(jd, se_p, iflag, curr_xx, serr);
            double curr_speed = (p_idx > 0 && p_idx < 8) ? curr_xx[3] : 1.0;
            
            // 1. Rashi Change
            if (curr_rashi != prev_rashi) {
                double t_low = jd - step, t_high = jd;
                for (int i=0; i<40; i++) {
                    double t_mid = (t_low + t_high)/2.0;
                    int mid_rashi = (int)(get_planet_lon_on_jd(p_idx, t_mid) / 30.0);
                    if (mid_rashi == prev_rashi) t_low = t_mid; else t_high = t_mid;
                }
                double exact_jd = (t_low + t_high)/2.0;
                if (exact_jd >= start_jd && exact_jd <= end_jd) {
                    double check_jd = exact_jd + 0.005; // Anchor safely
                    double stable_lon = get_planet_lon_on_jd(p_idx, check_jd);
                    int stable_rashi = (int)(stable_lon / 30.0);
                    int stable_nak = (int)(stable_lon / (360.0 / 27.0));
                    
                    // Exit Event
                    char exit_buf[128];
                    if (telugu_mode) snprintf(exit_buf, sizeof(exit_buf), "%s రాశి నుండి నిష్క్రమణ", te_rashi_names[prev_rashi]);
                    else snprintf(exit_buf, sizeof(exit_buf), "Exits Rashi: %s", rashi_names[prev_rashi]);
                    events.push_back({exact_jd - 0.001, dir, string(exit_buf)});
                    
                    // Entry Event
                    char enter_buf[128]; 
                    if (telugu_mode) snprintf(enter_buf, sizeof(enter_buf), "%s రాశిలో ప్రవేశం (%s నక్షత్రం)", te_rashi_names[stable_rashi], te_nak_names[stable_nak]);
                    else snprintf(enter_buf, sizeof(enter_buf), "Enters Rashi: %s (%s)", rashi_names[stable_rashi], nak_names[stable_nak]);
                    events.push_back({exact_jd, dir, string(enter_buf)});
                }
            }
            
            // 2. Nakshatra Change
            if (curr_nak != prev_nak) {
                double t_low = jd - step, t_high = jd;
                for (int i=0; i<40; i++) {
                    double t_mid = (t_low + t_high)/2.0;
                    int mid_nak = (int)(get_planet_lon_on_jd(p_idx, t_mid) / (360.0 / 27.0));
                    if (mid_nak == prev_nak) t_low = t_mid; else t_high = t_mid;
                }
                double exact_jd = (t_low + t_high)/2.0;
                if (exact_jd >= start_jd && exact_jd <= end_jd) {
                    double check_jd = exact_jd + 0.005; 
                    double stable_lon = get_planet_lon_on_jd(p_idx, check_jd);
                    int stable_rashi = (int)(stable_lon / 30.0);
                    int stable_nak = (int)(stable_lon / (360.0 / 27.0));
                    int stable_pada_num = (int)(stable_lon / pada_size) % 4 + 1;
                    
                    char buf[128]; 
                    if (telugu_mode) snprintf(buf, sizeof(buf), "%s నక్షత్రంలో ప్రవేశం (%s - పాదం %d)", te_nak_names[stable_nak], te_rashi_names[stable_rashi], stable_pada_num);
                    else snprintf(buf, sizeof(buf), "Enters Nak: %s (%s - Pada %d)", nak_names[stable_nak], rashi_names[stable_rashi], stable_pada_num);
                    events.push_back({exact_jd, dir, string(buf)});
                }
            } 
            // 3. Pada Change (Only triggered if user passed the 'pada' flag)
            else if (show_padas && curr_pada != prev_pada) {
                double t_low = jd - step, t_high = jd;
                for (int i=0; i<40; i++) {
                    double t_mid = (t_low + t_high)/2.0;
                    int mid_pada = (int)(get_planet_lon_on_jd(p_idx, t_mid) / pada_size);
                    if (mid_pada == prev_pada) t_low = t_mid; else t_high = t_mid;
                }
                double exact_jd = (t_low + t_high)/2.0;
                if (exact_jd >= start_jd && exact_jd <= end_jd) {
                    double check_jd = exact_jd + 0.005; 
                    double stable_lon = get_planet_lon_on_jd(p_idx, check_jd);
                    int stable_nak = (int)(stable_lon / (360.0 / 27.0));
                    int stable_pada_num = (int)(stable_lon / pada_size) % 4 + 1;
                    
                    char buf[128]; 
                    if (telugu_mode) snprintf(buf, sizeof(buf), "%s పాదం %d లో ప్రవేశం", te_nak_names[stable_nak], stable_pada_num);
                    else snprintf(buf, sizeof(buf), "Enters Pada: %s %d", nak_names[stable_nak], stable_pada_num);
                    events.push_back({exact_jd, dir, string(buf)});
                }
            }

            // 4. Station Points (Turning Retrograde or Direct)
            if (p_idx > 2 && p_idx < 8) { 
                if (curr_speed * prev_speed < 0) {
                    double t_low = jd - step, t_high = jd;
                    for (int i=0; i<40; i++) {
                        double t_mid = (t_low+t_high)/2.0;
                        double mid_xx[6]; swe_calc_ut(t_mid, se_p, iflag, mid_xx, serr);
                        if (mid_xx[3] * curr_speed > 0) t_high = t_mid; else t_low = t_mid;
                    }
                    double exact_jd = (t_low + t_high)/2.0;
                    if (exact_jd >= start_jd && exact_jd <= end_jd) {
                        double stat_xx[6]; swe_calc_ut(exact_jd, se_p, iflag, stat_xx, serr);
                        double deg_in_sign = fmod(stat_xx[0], 30.0);
                        int rashi = (int)(stat_xx[0] / 30.0);
                        int nak = (int)(stat_xx[0] / (360.0 / 27.0));
                        int d = (int)deg_in_sign; int m = (int)((deg_in_sign - d)*60); int s = (int)round((deg_in_sign - d - m/60.0)*3600);
                        if(s>=60){s-=60;m++;} if(m>=60){m-=60;d++;}
                        
                        string stat_str = (curr_speed < 0) ? "STATIONS -> Retro" : "STATIONS -> Direct";
                        char buf[128]; 
                        if (telugu_mode) {
                            stat_str = (curr_speed < 0) ? "వక్ర గమనం ప్రారంభం" : "రుజు గమనం (డైరెక్ట్)";
                            snprintf(buf, sizeof(buf), "%s | %02d°%02d'%02d\" %s (%s)", stat_str.c_str(), d, m, s, te_rashi_names[rashi], te_nak_names[nak]);
                        } else {
                            snprintf(buf, sizeof(buf), "%s | %02d°%02d'%02d\" %s (%s)", stat_str.c_str(), d, m, s, rashi_names[rashi], nak_names[nak]);
                        }
                        events.push_back({exact_jd, "Stationary", string(buf)});
                    }
                }
            }
            
            prev_lon = lon;
            prev_rashi = curr_rashi;
            prev_nak = curr_nak;
            prev_pada = curr_pada;
            prev_speed = curr_speed;
        }

        sort(events.begin(), events.end(), [](const Event& a, const Event& b){ return a.jd < b.jd; });

        for (const auto& ev : events) {
            string desc_str = ev.desc;
            
            // DYNAMIC COLOR INJECTION
            if (desc_str.find("Enters") != string::npos || desc_str.find("ప్రవేశం") != string::npos) {
                if (html_mode) desc_str = "<b style='color:#3498db;'>" + desc_str + "</b>";
                else desc_str = "\033[1;34m" + desc_str + "\033[0m"; // Blue
            }
            else if (desc_str.find("Exits") != string::npos || desc_str.find("నిష్క్రమణ") != string::npos) {
                if (html_mode) desc_str = "<b style='color:#e74c3c;'>" + desc_str + "</b>";
                else desc_str = "\033[1;31m" + desc_str + "\033[0m"; // Red
            }
            else if (desc_str.find("STATIONS") != string::npos || desc_str.find("గమనం") != string::npos) {
                if (html_mode) desc_str = "<b style='color:#f39c12;'>" + desc_str + "</b>";
                else desc_str = "\033[1;33m" + desc_str + "\033[0m"; // Yellow
            }

            if (html_mode) {
                printf("<tr><td>%s</td><td>%s</td><td>%s</td></tr>\n", jd_to_string(ev.jd).c_str(), ev.dir.c_str(), desc_str.c_str());
            } else {
                printf(" %-19s | %-16s | %s\n", jd_to_string(ev.jd).c_str(), ev.dir.c_str(), desc_str.c_str());
            }
            hits++;
        }
        
        if (hits == 0) printf(" No transit events found in the specified timeframe.\n");
        printf("------------------------------------------------------------------------------------------------------\n");
    }

void search_planet_conjunct_planet(string src_name, string tgt_name, int search_year, int search_month, int search_day, bool include_aspects = false, string sort_by = "time") {
        string p_lower = src_name; transform(p_lower.begin(), p_lower.end(), p_lower.begin(), ::tolower);
        vector<int> src_indices;
        if (p_lower == "all") {
            for (int i=1; i<=9; i++) src_indices.push_back(i);
        } else {
            int src_idx = get_planet_idx(src_name);
            if (src_idx == -1) { printf("Error: Source planet '%s' not recognized.\n", src_name.c_str()); return; }
            src_indices.push_back(src_idx);
        }

        int tgt_idx = get_planet_idx(tgt_name);
        if (tgt_idx == -1) { printf("Error: Target planet '%s' not recognized.\n", tgt_name.c_str()); return; }

        double base_target_lon = planet_lons[tgt_idx];

        double start_jd, end_jd;
        string scope_str = "";
        
        if (search_year > 0 && search_month > 0 && search_day > 0) {
            start_jd = swe_julday(search_year, search_month, search_day, 0.0 - location.tz_offset, SE_GREG_CAL);
            end_jd = start_jd + 1.0;
            char buf[64]; snprintf(buf, sizeof(buf), "Exact Day: %02d/%02d/%04d", search_day, search_month, search_year);
            scope_str = string(buf);
        } else if (search_year > 0 && search_month > 0) {
            start_jd = swe_julday(search_year, search_month, 1, 0.0 - location.tz_offset, SE_GREG_CAL);
            int next_m = search_month == 12 ? 1 : search_month + 1;
            int next_y = search_month == 12 ? search_year + 1 : search_year;
            end_jd = swe_julday(next_y, next_m, 1, 0.0 - location.tz_offset, SE_GREG_CAL);
            scope_str = "Month: " + to_string(search_month) + "/" + to_string(search_year);
        } else if (search_year > 0) {
            start_jd = swe_julday(search_year, 1, 1, 0.0 - location.tz_offset, SE_GREG_CAL);
            end_jd = swe_julday(search_year + 1, 1, 1, 0.0 - location.tz_offset, SE_GREG_CAL);
            scope_str = "Year: " + to_string(search_year);
        } else {
            if (src_indices[0] == 0 || src_indices[0] == 2 || src_indices[0] == 10) {
                int y, m, d; double jut;
                swe_revjul(tjd_ut + (location.tz_offset / 24.0), SE_GREG_CAL, &y, &m, &d, &jut);
                start_jd = swe_julday(y, m, d, 0.0 - location.tz_offset, SE_GREG_CAL);
                end_jd = start_jd + 1.0;
                char buf[64]; snprintf(buf, sizeof(buf), "Base Day: %02d/%02d/%04d", d, m, y);
                scope_str = string(buf);
            } else {
                start_jd = tjd_ut; 
                end_jd = start_jd + (120.0 * TRUE_SIDEREAL_YEAR);
                scope_str = "LIFESPAN (120 Years)";
            }
        }

        auto get_p_name = [&](int idx) {
            if (idx == 0) return telugu_mode ? string("లగ్నం") : string("Lagna");
            if (idx == 10) return telugu_mode ? string("వర్టెక్స్") : string("Vertex");
            return telugu_mode ? get_planet_name(idx) : string(p_names_full[idx]);
        };

        auto get_dist = [](double l1, double l2) {
            double d = std::abs(l1 - l2);
            if (d > 180.0) d = 360.0 - d;
            return d;
        };

        auto get_contiguous_bounds = [&](int p_idx, double tgt_lon, double hit_jd, double orb, double &e_in, double &e_peak, double &e_out) {
            double step_hr = 1.0 / 24.0;
            double step_min = 1.0 / 1440.0;
            
            double cur = hit_jd;
            while (get_dist(get_planet_lon_on_jd(p_idx, cur), tgt_lon) <= orb && (hit_jd - cur) < 150.0) cur -= step_hr;
            while (get_dist(get_planet_lon_on_jd(p_idx, cur), tgt_lon) > orb && cur < hit_jd) cur += step_min;
            e_in = cur;
            
            cur = hit_jd;
            while (get_dist(get_planet_lon_on_jd(p_idx, cur), tgt_lon) <= orb && (cur - hit_jd) < 150.0) cur += step_hr;
            while (get_dist(get_planet_lon_on_jd(p_idx, cur), tgt_lon) > orb && cur > hit_jd) cur -= step_min;
            e_out = cur;
            
            double rough_peak = e_in;
            double min_d = 999.0;
            for (double d = e_in; d <= e_out; d += step_hr) {
                double d_curr = get_dist(get_planet_lon_on_jd(p_idx, d), tgt_lon);
                if (d_curr < min_d) { min_d = d_curr; rough_peak = d; }
            }
            
            e_peak = rough_peak;
            min_d = 999.0;
            for (double d = rough_peak - step_hr; d <= rough_peak + step_hr; d += step_min) {
                if (d < e_in || d > e_out) continue;
                double d_curr = get_dist(get_planet_lon_on_jd(p_idx, d), tgt_lon);
                if (d_curr < min_d) { min_d = d_curr; e_peak = d; }
            }
        };

        string print_src = (p_lower == "all") ? (telugu_mode ? "అన్ని గ్రహాలు (All)" : "ALL PLANETS") : get_p_name(src_indices[0]);
        string print_tgt = get_p_name(tgt_idx);

        printf("\n=== UNIFIED PLANETARY %s SEARCH (2° ORB) ===\n", include_aspects ? "ASPECT & CONJUNCTION" : "CONJUNCTION");
        printf("Transit Source : %s\n", print_src.c_str());
        printf("Natal Target   : %s (%.2f°)\n", print_tgt.c_str(), base_target_lon);
        printf("Scope          : %s\n", scope_str.c_str());
        printf("Sort Mode      : %s\n", (sort_by == "planet" ? "By Transit Planet" : "Chronological (Peak Time)"));
        printf("---------------------------------------------------------------------------------------------------------------------------------------------\n");
        printf(" %-20s | %-19s | %-20s | %-10s | %-15s | %-20s\n", "Enter (2° Orb)", "Exact Peak (0°)", "Exit (2° Orb)", "Transit", "Movement", "Aspect Type");
        printf("---------------------------------------------------------------------------------------------------------------------------------------------\n");

        struct UnifiedHit { double e_in, e_peak, e_out; string p_src, dir, aspect_type; int p_idx; };
        vector<UnifiedHit> all_hits;

        for (int src_idx : src_indices) {
            struct AspectTarget { double lon; string name; };
            vector<AspectTarget> targets;
            targets.push_back({base_target_lon, "1st (Conjunction)"});
            
            if (include_aspects) {
                targets.push_back({fmod(base_target_lon + 180.0, 360.0), (tgt_idx == 10) ? "7th (Anti-Vertex)" : "7th Aspect"});
                if (src_idx == 3) { 
                    targets.push_back({fmod(base_target_lon + 270.0, 360.0), "4th Aspect"}); 
                    targets.push_back({fmod(base_target_lon + 150.0, 360.0), "8th Aspect"}); 
                }
                else if (src_idx == 5 || src_idx == 8 || src_idx == 9) { 
                    targets.push_back({fmod(base_target_lon + 240.0, 360.0), "5th Aspect"}); 
                    targets.push_back({fmod(base_target_lon + 120.0, 360.0), "9th Aspect"}); 
                }
                else if (src_idx == 7) { 
                    targets.push_back({fmod(base_target_lon + 300.0, 360.0), "3rd Aspect"}); 
                    targets.push_back({fmod(base_target_lon + 90.0, 360.0),  "10th Aspect"}); 
                }
            }

            double step = (src_idx == 2) ? (1.0 / 24.0) : (4.0 / 24.0);
            if (src_idx == 0 || src_idx == 10) step = 1.0 / 1440.0;
            
            const double orb = 2.0;
            map<string, double> last_trigger;

            double cooldown = 15.0;
            if (src_idx == 0 || src_idx == 10) cooldown = 0.5;
            else if (src_idx == 2) cooldown = 2.0;

            for (double jd = start_jd; jd < end_jd; jd += step) {
                double trans_lon = get_planet_lon_on_jd(src_idx, jd);
                
                for (const auto& tgt : targets) {
                    double dist = get_dist(trans_lon, tgt.lon);
                    if (dist <= orb) {
                        string key = tgt.name;
                        
                        if (last_trigger.find(key) == last_trigger.end() || (jd - last_trigger[key]) > cooldown) {
                            double e_in, e_peak, e_out;
                            get_contiguous_bounds(src_idx, tgt.lon, jd, orb, e_in, e_peak, e_out);
                            
                            if (e_out >= start_jd && e_in <= end_jd) {
                                double lon1 = get_planet_lon_on_jd(src_idx, e_in);
                                double lon2 = get_planet_lon_on_jd(src_idx, e_out);
                                double d_move = fmod(lon2 - lon1 + 360.0, 360.0);
                                if (d_move > 180.0) d_move -= 360.0;
                                string dir = (d_move < 0) ? "Retrograde" : "Direct";

                                string p_src_str = get_p_name(src_idx);
                                all_hits.push_back({e_in, e_peak, e_out, p_src_str, dir, tgt.name, src_idx});
                            }
                            last_trigger[key] = e_out;
                        }
                    }
                }
            }
        }

        sort(all_hits.begin(), all_hits.end(), [&](const UnifiedHit& a, const UnifiedHit& b) { 
            if (sort_by == "planet") {
                if (a.p_idx != b.p_idx) return a.p_idx < b.p_idx;
                return a.e_peak < b.e_peak;
            }
            return a.e_peak < b.e_peak; 
        });

        for (const auto& h : all_hits) {
            if (html_mode) {
                printf("<tr><td><b style='color:#3498db;'>%s</b></td><td>%s</td><td><b style='color:#e74c3c;'>%s</b></td><td><b style='color:var(--accent);'>%s</b></td><td>%s</td><td>%s</td></tr>\n", 
                       jd_to_string(h.e_in).c_str(), jd_to_string(h.e_peak).c_str(), jd_to_string(h.e_out).c_str(), 
                       h.p_src.c_str(), h.dir.c_str(), h.aspect_type.c_str());
            } else {
                printf(" \033[1;34m%-19s\033[0m | %-19s | \033[1;31m%-19s\033[0m | \033[1;33m%-10s\033[0m | %-15s | %-20s\n", 
                       jd_to_string(h.e_in).c_str(), jd_to_string(h.e_peak).c_str(), jd_to_string(h.e_out).c_str(), 
                       h.p_src.c_str(), h.dir.c_str(), h.aspect_type.c_str());
            }
        }
        if (all_hits.empty()) printf(" No events found within the 2° orb in this timeframe.\n");
        printf("---------------------------------------------------------------------------------------------------------------------------------------------\n");
    }
	
void search_planet_all_natal_hits(string src_name, int search_year, int search_month, int search_day, bool include_aspects, string sort_by = "time") {
        string p_lower = src_name; transform(p_lower.begin(), p_lower.end(), p_lower.begin(), ::tolower);
        vector<int> src_indices;
        if (p_lower == "all") {
            for (int i=1; i<=9; i++) src_indices.push_back(i); 
        } else {
            int src_idx = get_planet_idx(src_name);
            if (src_idx == -1) { printf("Error: Source planet '%s' not recognized.\n", src_name.c_str()); return; }
            src_indices.push_back(src_idx);
        }

        double start_jd, end_jd;
        string scope_str = "";
        
        if (search_year > 0 && search_month > 0 && search_day > 0) {
            start_jd = swe_julday(search_year, search_month, search_day, 0.0 - location.tz_offset, SE_GREG_CAL);
            end_jd = start_jd + 1.0;
            char buf[64]; snprintf(buf, sizeof(buf), "Exact Day: %02d/%02d/%04d", search_day, search_month, search_year);
            scope_str = string(buf);
        } else if (search_year > 0 && search_month > 0) {
            start_jd = swe_julday(search_year, search_month, 1, 0.0 - location.tz_offset, SE_GREG_CAL);
            int next_m = search_month == 12 ? 1 : search_month + 1;
            int next_y = search_month == 12 ? search_year + 1 : search_year;
            end_jd = swe_julday(next_y, next_m, 1, 0.0 - location.tz_offset, SE_GREG_CAL);
            scope_str = "Month: " + to_string(search_month) + "/" + to_string(search_year);
        } else if (search_year > 0) {
            start_jd = swe_julday(search_year, 1, 1, 0.0 - location.tz_offset, SE_GREG_CAL);
            end_jd = swe_julday(search_year + 1, 1, 1, 0.0 - location.tz_offset, SE_GREG_CAL);
            scope_str = "Year: " + to_string(search_year);
        } else {
            if (src_indices[0] == 0 || src_indices[0] == 2 || src_indices[0] == 10) {
                int y, m, d; double jut;
                swe_revjul(tjd_ut + (location.tz_offset / 24.0), SE_GREG_CAL, &y, &m, &d, &jut);
                start_jd = swe_julday(y, m, d, 0.0 - location.tz_offset, SE_GREG_CAL);
                end_jd = start_jd + 1.0;
                char buf[64]; snprintf(buf, sizeof(buf), "Base Day: %02d/%02d/%04d", d, m, y);
                scope_str = string(buf);
            } else {
                start_jd = tjd_ut; 
                end_jd = start_jd + (120.0 * TRUE_SIDEREAL_YEAR);
                scope_str = "LIFESPAN (120 Years)";
            }
        }

        auto get_p_name = [&](int idx) {
            if (idx == 0) return telugu_mode ? string("లగ్నం") : string("Lagna");
            if (idx == 10) return telugu_mode ? string("వర్టెక్స్") : string("Vertex");
            return telugu_mode ? get_planet_name(idx) : string(p_names_full[idx]);
        };

        auto get_dist = [](double l1, double l2) {
            double d = std::abs(l1 - l2);
            if (d > 180.0) d = 360.0 - d;
            return d;
        };

        // --- UPGRADED: Two-Stage Minute-Precision Sweeper ---
        auto get_contiguous_bounds = [&](int p_idx, double tgt_lon, double hit_jd, double orb, double &e_in, double &e_peak, double &e_out) {
            double step_hr = 1.0 / 24.0;
            double step_min = 1.0 / 1440.0;
            
            // 1. Find exact entry (rough hour sweep -> fine minute sweep)
            double cur = hit_jd;
            while (get_dist(get_planet_lon_on_jd(p_idx, cur), tgt_lon) <= orb && (hit_jd - cur) < 150.0) cur -= step_hr;
            while (get_dist(get_planet_lon_on_jd(p_idx, cur), tgt_lon) > orb && cur < hit_jd) cur += step_min;
            e_in = cur;
            
            // 2. Find exact exit (rough hour sweep -> fine minute sweep)
            cur = hit_jd;
            while (get_dist(get_planet_lon_on_jd(p_idx, cur), tgt_lon) <= orb && (cur - hit_jd) < 150.0) cur += step_hr;
            while (get_dist(get_planet_lon_on_jd(p_idx, cur), tgt_lon) > orb && cur > hit_jd) cur -= step_min;
            e_out = cur;
            
            // 3. Find exact peak (rough hour scan -> fine minute scan around peak)
            double rough_peak = e_in;
            double min_d = 999.0;
            for (double d = e_in; d <= e_out; d += step_hr) {
                double d_curr = get_dist(get_planet_lon_on_jd(p_idx, d), tgt_lon);
                if (d_curr < min_d) { min_d = d_curr; rough_peak = d; }
            }
            
            e_peak = rough_peak;
            min_d = 999.0;
            for (double d = rough_peak - step_hr; d <= rough_peak + step_hr; d += step_min) {
                if (d < e_in || d > e_out) continue;
                double d_curr = get_dist(get_planet_lon_on_jd(p_idx, d), tgt_lon);
                if (d_curr < min_d) { min_d = d_curr; e_peak = d; }
            }
        };

        string print_src = (p_lower == "all") ? (telugu_mode ? "అన్ని గ్రహాలు (All)" : "ALL PLANETS") : get_p_name(src_indices[0]);

        printf("\n=== UNIFIED PLANETARY %s SEARCH -> ALL NATAL HITS (2° ORB) ===\n", include_aspects ? "ASPECTS & CONJUNCTIONS" : "CONJUNCTIONS ONLY");
        printf("Transit Source : %s\n", print_src.c_str());
        printf("Scope          : %s\n", scope_str.c_str());
        printf("Sort Mode      : %s\n", (sort_by == "planet" ? "By Transit & Target Planet" : "Chronological (Peak Time)"));
        printf("------------------------------------------------------------------------------------------------------------------------------------------------------\n");
        printf(" %-20s | %-19s | %-20s | %-10s | %-12s | %-15s | %-20s\n", "Enter (2° Orb)", "Exact Peak (0°)", "Exit (2° Orb)", "Transit", "Movement", "Target Natal", "Aspect Type");
        printf("------------------------------------------------------------------------------------------------------------------------------------------------------\n");

        struct EventHit { double e_in, e_peak, e_out; string p_src, dir; string target_name; string asp_name; int src_idx, np_idx; };
        vector<EventHit> all_hits;

        for (int src_idx : src_indices) {
            struct AspectTarget { double lon; string asp_name; int np_idx; };
            vector<AspectTarget> targets;

            for (int np = 0; np <= 10; np++) {
                double base_target_lon = planet_lons[np];
                targets.push_back({base_target_lon, "1st (Conjunction)", np});
                
                if (include_aspects) {
                    targets.push_back({fmod(base_target_lon + 180.0, 360.0), (np == 10) ? "7th (Anti-Vertex)" : "7th Aspect", np});
                    if (np == 10) continue; 
                    
                    if (src_idx == 3) {
                        targets.push_back({fmod(base_target_lon + 270.0, 360.0), "4th Aspect", np});
                        targets.push_back({fmod(base_target_lon + 150.0, 360.0), "8th Aspect", np});
                    } else if (src_idx == 5 || src_idx == 8 || src_idx == 9) {
                        targets.push_back({fmod(base_target_lon + 240.0, 360.0), "5th Aspect", np});
                        targets.push_back({fmod(base_target_lon + 120.0, 360.0), "9th Aspect", np});
                    } else if (src_idx == 7) {
                        targets.push_back({fmod(base_target_lon + 300.0, 360.0), "3rd Aspect", np});
                        targets.push_back({fmod(base_target_lon + 90.0, 360.0), "10th Aspect", np});
                    }
                }
            }

            double step = (src_idx == 2) ? (1.0 / 24.0) : (4.0 / 24.0);
            if (src_idx == 0 || src_idx == 10) step = 1.0 / 1440.0;
            
            const double orb = 2.0;
            map<string, double> last_trigger;

            double cooldown = 15.0;
            if (src_idx == 0 || src_idx == 10) cooldown = 0.5;
            else if (src_idx == 2) cooldown = 2.0;

            for (double jd = start_jd; jd < end_jd; jd += step) {
                double trans_lon = get_planet_lon_on_jd(src_idx, jd);
                
                for (const auto& tgt : targets) {
                    double dist = get_dist(trans_lon, tgt.lon);
                    if (dist <= orb) {
                        string key = to_string(tgt.np_idx) + "_" + tgt.asp_name;
                        
                        if (last_trigger.find(key) == last_trigger.end() || (jd - last_trigger[key]) > cooldown) {
                            double e_in, e_peak, e_out;
                            get_contiguous_bounds(src_idx, tgt.lon, jd, orb, e_in, e_peak, e_out);
                            
                            if (e_out >= start_jd && e_in <= end_jd) {
                                double lon1 = get_planet_lon_on_jd(src_idx, e_in);
                                double lon2 = get_planet_lon_on_jd(src_idx, e_out);
                                double d_move = fmod(lon2 - lon1 + 360.0, 360.0);
                                if (d_move > 180.0) d_move -= 360.0;
                                string dir = (d_move < 0) ? "Retrograde" : "Direct";
                                
                                string p_src_str = get_p_name(src_idx);
                                string t_name = get_p_name(tgt.np_idx);
                                all_hits.push_back({e_in, e_peak, e_out, p_src_str, dir, t_name, tgt.asp_name, src_idx, tgt.np_idx});
                            }
                            last_trigger[key] = e_out;
                        }
                    }
                }
            }
        }

        sort(all_hits.begin(), all_hits.end(), [&](const EventHit& a, const EventHit& b) {
            if (sort_by == "planet") {
                if (a.src_idx != b.src_idx) return a.src_idx < b.src_idx;
                if (a.np_idx != b.np_idx) return a.np_idx < b.np_idx;
                return a.e_peak < b.e_peak;
            }
            return a.e_peak < b.e_peak;
        });

        int hits = 0;
        for (const auto& h : all_hits) {
            if (html_mode) {
                printf("<tr><td><b style='color:#3498db;'>%s</b></td><td>%s</td><td><b style='color:#e74c3c;'>%s</b></td><td><b style='color:var(--accent);'>%s</b></td><td>%s</td><td><b style='color:var(--accent);'>%s</b></td><td>%s</td></tr>\n", 
                       jd_to_string(h.e_in).c_str(), jd_to_string(h.e_peak).c_str(), jd_to_string(h.e_out).c_str(), 
                       h.p_src.c_str(), h.dir.c_str(), h.target_name.c_str(), h.asp_name.c_str());
            } else {
                printf(" \033[1;34m%-19s\033[0m | %-19s | \033[1;31m%-19s\033[0m | \033[1;33m%-10s\033[0m | %-12s | \033[1;36m%-15s\033[0m | %-20s\n", 
                       jd_to_string(h.e_in).c_str(), jd_to_string(h.e_peak).c_str(), jd_to_string(h.e_out).c_str(), 
                       h.p_src.c_str(), h.dir.c_str(), h.target_name.c_str(), h.asp_name.c_str());
            }
            hits++;
        }

        if (hits == 0) printf(" No events found within the 2° orb in this timeframe.\n");
        printf("------------------------------------------------------------------------------------------------------------------------------------------------------\n");
    }
	
void search_planet_transit_rashi(string src_name, string rashi_name, int search_year, int search_month, int search_day, bool include_aspects = false, string sort_by = "time") {
        string p_lower = src_name; transform(p_lower.begin(), p_lower.end(), p_lower.begin(), ::tolower);
        vector<int> src_indices;
        if (p_lower == "all") {
            for (int i=1; i<=9; i++) src_indices.push_back(i);
        } else {
            int src_idx = get_planet_idx(src_name);
            if (src_idx == -1) { printf("Error: Source planet '%s' not recognized.\n", src_name.c_str()); return; }
            src_indices.push_back(src_idx);
        }

        int target_rashi_idx = get_rashi_idx(rashi_name);
        if (target_rashi_idx == -1) { printf("Error: Sign '%s' not recognized.\n", rashi_name.c_str()); return; }

        double start_jd, end_jd;
        string scope_str = "";
        
        if (search_year > 0 && search_month > 0 && search_day > 0) {
            start_jd = swe_julday(search_year, search_month, search_day, 0.0 - location.tz_offset, SE_GREG_CAL);
            end_jd = start_jd + 1.0;
            char buf[64]; snprintf(buf, sizeof(buf), "Exact Day: %02d/%02d/%04d", search_day, search_month, search_year);
            scope_str = string(buf);
        } else if (search_year > 0 && search_month > 0) {
            start_jd = swe_julday(search_year, search_month, 1, 0.0 - location.tz_offset, SE_GREG_CAL);
            int next_m = search_month == 12 ? 1 : search_month + 1;
            int next_y = search_month == 12 ? search_year + 1 : search_year;
            end_jd = swe_julday(next_y, next_m, 1, 0.0 - location.tz_offset, SE_GREG_CAL);
            scope_str = "Month: " + to_string(search_month) + "/" + to_string(search_year);
        } else if (search_year > 0) {
            start_jd = swe_julday(search_year, 1, 1, 0.0 - location.tz_offset, SE_GREG_CAL);
            end_jd = swe_julday(search_year + 1, 1, 1, 0.0 - location.tz_offset, SE_GREG_CAL);
            scope_str = "Year: " + to_string(search_year);
        } else {
            if (src_indices[0] == 0 || src_indices[0] == 2 || src_indices[0] == 10) {
                int y, m, d; double jut;
                swe_revjul(tjd_ut + (location.tz_offset / 24.0), SE_GREG_CAL, &y, &m, &d, &jut);
                start_jd = swe_julday(y, m, d, 0.0 - location.tz_offset, SE_GREG_CAL);
                end_jd = start_jd + 1.0;
                char buf[64]; snprintf(buf, sizeof(buf), "Base Day: %02d/%02d/%04d", d, m, y);
                scope_str = string(buf);
            } else {
                start_jd = tjd_ut; 
                end_jd = start_jd + (120.0 * TRUE_SIDEREAL_YEAR);
                scope_str = "LIFESPAN (120 Years)";
            }
        }

        auto get_p_name = [&](int idx) {
            if (idx == 0) return telugu_mode ? string("లగ్నం") : string("Lagna");
            if (idx == 10) return telugu_mode ? string("వర్టెక్స్") : string("Vertex");
            return telugu_mode ? get_planet_name(idx) : string(p_names_full[idx]);
        };

        string print_src = (p_lower == "all") ? (telugu_mode ? "అన్ని గ్రహాలు (All)" : "ALL PLANETS") : get_p_name(src_indices[0]);

        printf("\n=== UNIFIED RASHI %s SEARCH (0° to 30°) ===\n", include_aspects ? "ASPECT & TRANSIT" : "TRANSIT");
        printf("Transit Source : %s\n", print_src.c_str());
        printf("Target Sign    : %s\n", rashi_names[target_rashi_idx]);
        printf("Scope          : %s\n", scope_str.c_str());
        printf("Sort Mode      : %s\n", (sort_by == "planet" ? "By Transit Planet" : "Chronological (Peak Time)"));
        printf("-----------------------------------------------------------------------------------------------------------------------------\n");
        printf(" %-19s | %-16s | %-10s | %-20s | %-20s\n", "Date & Time", "Event", "Transit", "Position", "Aspect Type");
        printf("-----------------------------------------------------------------------------------------------------------------------------\n");

        struct RashiHit { double exact_jd; string ev_type, p_src, position, aspect_type; int p_idx; };
        vector<RashiHit> all_hits;

        for (int src_idx : src_indices) {
            map<int, string> aspect_map;
            aspect_map[target_rashi_idx] = "1st (Conjunction)";
            if (include_aspects) {
                aspect_map[(target_rashi_idx + 6) % 12] = (src_idx == 10) ? "7th (Anti-Vertex)" : "7th Aspect";
                if (src_idx == 10) continue; // Vertex casts no vedic aspects
                
                if (src_idx == 3) {
                    aspect_map[(target_rashi_idx + 9) % 12] = "4th Aspect";
                    aspect_map[(target_rashi_idx + 5) % 12] = "8th Aspect";
                } else if (src_idx == 5 || src_idx == 8 || src_idx == 9) {
                    aspect_map[(target_rashi_idx + 8) % 12] = "5th Aspect";
                    aspect_map[(target_rashi_idx + 4) % 12] = "9th Aspect";
                } else if (src_idx == 7) {
                    aspect_map[(target_rashi_idx + 10) % 12] = "3rd Aspect";
                    aspect_map[(target_rashi_idx + 3) % 12] = "10th Aspect";
                }
            }

            double step = (src_idx == 2) ? 0.05 : 0.25; 
            if (src_idx == 0 || src_idx == 10) step = 1.0 / 1440.0;
            
            double prev_lon = get_planet_lon_on_jd(src_idx, start_jd - step);
            int prev_rashi = (int)(prev_lon / 30.0);
            
            for (double jd = start_jd; jd < end_jd; jd += step) {
                double lon = get_planet_lon_on_jd(src_idx, jd);
                int curr_rashi = (int)(lon / 30.0);
                
                double d_move = fmod(lon - prev_lon + 360.0, 360.0);
                if (d_move > 180.0) d_move -= 360.0;
                bool is_retro = (d_move < 0);
                
                if (curr_rashi != prev_rashi) {
                    double t_low = jd - step, t_high = jd;
                    for (int i=0; i<40; i++) {
                        double t_mid = (t_low + t_high)/2.0;
                        double mid_lon = get_planet_lon_on_jd(src_idx, t_mid);
                        int mid_rashi = (int)(mid_lon / 30.0);
                        if (mid_rashi == prev_rashi) t_low = t_mid; else t_high = t_mid;
                    }
                    double exact_jd = (t_low + t_high)/2.0;
                    
                    bool prev_in = aspect_map.count(prev_rashi) > 0;
                    bool curr_in = aspect_map.count(curr_rashi) > 0;
                    string p_src_str = get_p_name(src_idx);

                    if (prev_in && exact_jd >= start_jd && exact_jd <= end_jd) {
                        char buf[32]; snprintf(buf, sizeof(buf), "%s %02d° 00' 00\"", rashi_names[prev_rashi], is_retro ? 0 : 30);
                        string ev_type = is_retro ? "EXIT (Retro)" : "EXIT (Direct)";
                        all_hits.push_back({exact_jd, ev_type, p_src_str, string(buf), aspect_map[prev_rashi], src_idx});
                    }

                    if (curr_in && exact_jd >= start_jd && exact_jd <= end_jd) {
                        char buf[32]; snprintf(buf, sizeof(buf), "%s %02d° 00' 00\"", rashi_names[curr_rashi], is_retro ? 30 : 0);
                        string ev_type = is_retro ? "ENTER (Retro)" : "ENTER (Direct)";
                        all_hits.push_back({exact_jd, ev_type, p_src_str, string(buf), aspect_map[curr_rashi], src_idx});
                    }
                }
                prev_lon = lon;
                prev_rashi = curr_rashi;
            }
        }

        sort(all_hits.begin(), all_hits.end(), [&](const RashiHit& a, const RashiHit& b) { 
            if (sort_by == "planet") {
                if (a.p_idx != b.p_idx) return a.p_idx < b.p_idx;
                return a.exact_jd < b.exact_jd;
            }
            return a.exact_jd < b.exact_jd; 
        });

        for (const auto& h : all_hits) {
            string color_ev = (h.ev_type.find("ENTER") != string::npos) ? "\033[1;34m" : "\033[1;31m";
            string color_ev_html = (h.ev_type.find("ENTER") != string::npos) ? "#3498db" : "#e74c3c";
            
            if (html_mode) {
                printf("<tr><td>%s</td><td><b style='color:%s;'>%s</b></td><td><b style='color:var(--accent);'>%s</b></td><td>%s</td><td>%s</td></tr>\n", 
                       jd_to_string(h.exact_jd).c_str(), color_ev_html.c_str(), h.ev_type.c_str(), h.p_src.c_str(), h.position.c_str(), h.aspect_type.c_str());
            } else {
                printf(" %-19s | %s%-16s\033[0m | \033[1;33m%-10s\033[0m | %-20s | %-20s\n", 
                       jd_to_string(h.exact_jd).c_str(), color_ev.c_str(), h.ev_type.c_str(), h.p_src.c_str(), h.position.c_str(), h.aspect_type.c_str());
            }
        }

        if (all_hits.empty()) printf(" No transit events found in the specified timeframe.\n");
        printf("-----------------------------------------------------------------------------------------------------------------------------\n");
    }

	void analyze_varga_synthesis(int v_num, int d1_lagna, int v_lagna, int* d1_rasi, int* v_rasi) {
        printf("\n[D1 TO VARGA SUPERIMPOSITION (Cross-Reference Matrix)]\n");
        
        // 1. Vargottama Check
        bool varg_found = false;
        for (int i = 1; i <= 9; i++) {
            if (d1_rasi[i] == v_rasi[i]) {
                if (!varg_found) printf("  - DYNAMIC CRYSTALLIZATION (Vargottama Planets):\n");
                printf("    * %s\n", get_vargottama_text(p_names_full[i]).c_str());
                varg_found = true;
            }
        }
        if (!varg_found) printf("  - No Vargottama planets detected in this specific alignment.\n");

        // 2. D1 Lagna Lord Insertion
        int d1_lord_idx = -1;
        for (int p=1; p<=7; p++) {
            if (rashi_lords[d1_lagna] == string(p_names_full[p])) d1_lord_idx = p;
        }
        if (d1_lord_idx != -1) {
            int h = (v_rasi[d1_lord_idx] - v_lagna + 12) % 12 + 1;
            printf("\n  - D1 AVATAR INSERTION (Where your core physical self applies its focus here):\n");
            printf("    * %s (Your D1 Lagna Lord) is placed in House %d of this Varga.\n", p_names_full[d1_lord_idx], h);
            printf("    * Synthesis: %s\n", get_d1_lord_in_varga_text(p_names_full[d1_lord_idx], h).c_str());
        }

        // 3. The Natural Karaka (Significator) of the Varga
        int karaka_idx = get_varga_karaka(v_num);
        if (karaka_idx != -1) {
            int h = (v_rasi[karaka_idx] - v_lagna + 12) % 12 + 1;
            printf("\n  - VARGA KARAKA (The Natural Governor of this Chart):\n");
            printf("    * %s governs the D%d. It is placed in House %d of this Varga.\n", p_names_full[karaka_idx], v_num, h);
            if (h == 6 || h == 8 || h == 12) printf("    * Warning: The natural governor is placed in a Dusthana, indicating inherent structural weakness or hidden struggles regarding these specific themes.\n");
            else if (h == 1 || h == 4 || h == 5 || h == 7 || h == 9 || h == 10) printf("    * Strength: The natural governor is placed in a foundational house, ensuring the core themes of this chart are well-supported.\n");
        }
    }

void analyze_general_personality() {
        int asc_nak = (int)(planet_lons[0] / (360.0 / 27.0));
        int asc_pada = (int)((planet_lons[0] - (asc_nak * (360.0 / 27.0))) / ((360.0 / 27.0) / 4.0)) + 1;

        int mo_nak = (int)(moon_lon / (360.0 / 27.0));
        int mo_pada = (int)((moon_lon - (mo_nak * (360.0 / 27.0))) / ((360.0 / 27.0) / 4.0)) + 1;

        string akshara = nama_aksharas[mo_nak][mo_pada - 1];

        if (html_mode) {
            printf("<div style='margin-bottom: 20px; padding: 15px; background: #2a2a35; border-radius: 6px; border-left: 4px solid #3498db;'>");
            printf("<h3 style='margin-top: 0; color: #3498db;'>%s</h3>", telugu_mode ? "లగ్న & చంద్ర నక్షత్ర ఆధారిత వ్యక్తిత్వ విశ్లేషణ" : "Core Personality Matrix");
            
            printf("<p style='margin-top:10px;'><b>%s</b><br><span style='color:#ccc;'>%s</span></p>", 
                   telugu_mode ? ("✦ భౌతిక స్వభావం (లగ్న నక్షత్రం - " + string(te_nak_names[asc_nak]) + " " + to_string(asc_pada) + "వ పాదం):").c_str() 
                               : ("✦ Physical Persona (Lagna in " + string(nak_names[asc_nak]) + ", Pada " + to_string(asc_pada) + "):").c_str(),
                   telugu_mode ? te_get_nakshatra_pada_text(asc_nak, asc_pada).c_str() : get_nakshatra_pada_text(asc_nak, asc_pada).c_str());
            
            printf("<p style='margin-top:15px; margin-bottom:0;'><b>%s</b><br><span style='color:#ccc;'>%s</span></p>", 
                   telugu_mode ? ("✦ మానసిక స్వభావం (చంద్ర నక్షత్రం - " + string(te_nak_names[mo_nak]) + " " + to_string(mo_pada) + "వ పాదం) [నామ అక్షరం: <b style='color:#2ecc71;'>" + akshara + "</b>]:").c_str() 
                               : ("✦ Mental & Emotional Core (Moon in " + string(nak_names[mo_nak]) + ", Pada " + to_string(mo_pada) + ") [Nama Akshara: <b style='color:#2ecc71;'>" + akshara + "</b>]:").c_str(),
                   telugu_mode ? te_get_nakshatra_pada_text(mo_nak, mo_pada).c_str() : get_nakshatra_pada_text(mo_nak, mo_pada).c_str());
            
            printf("</div>\n");
        } else {
            if (telugu_mode) {
                printf("\n[లగ్న & చంద్ర నక్షత్ర ఆధారిత వ్యక్తిత్వ విశ్లేషణ (CORE PERSONALITY)]\n");
                printf("-------------------------------------------------------------------------------------------------\n");
                printf(" ✦ భౌతిక స్వభావం (లగ్న నక్షత్రం - %s %dవ పాదం):\n", te_nak_names[asc_nak], asc_pada);
                printf("   %s\n\n", te_get_nakshatra_pada_text(asc_nak, asc_pada).c_str());
                printf(" ✦ మానసిక స్వభావం (చంద్ర నక్షత్రం - %s %dవ పాదం) [నామ అక్షరం: %s]:\n", te_nak_names[mo_nak], mo_pada, akshara.c_str());
                printf("   %s\n", te_get_nakshatra_pada_text(mo_nak, mo_pada).c_str());
                printf("-------------------------------------------------------------------------------------------------\n");
            } else {
                printf("\n[CORE PERSONALITY MATRIX (Based on Ascendant & Moon Padas)]\n");
                printf("-------------------------------------------------------------------------------------------------\n");
                printf(" ✦ Physical Persona (Lagna in %s, Pada %d):\n", nak_names[asc_nak], asc_pada);
                printf("   %s\n\n", get_nakshatra_pada_text(asc_nak, asc_pada).c_str());
                printf(" ✦ Mental & Emotional Core (Moon in %s, Pada %d) [Nama Akshara: %s]:\n", nak_names[mo_nak], mo_pada, akshara.c_str());
                printf("   %s\n", get_nakshatra_pada_text(mo_nak, mo_pada).c_str());
                printf("-------------------------------------------------------------------------------------------------\n");
            }
        }
    }

void print_specific_nama() {
        if (json_mode) return;

        double nak_size = 360.0 / 27.0;
        int mo_nak = (int)(moon_lon / nak_size);
        int mo_pada = (int)((moon_lon - (mo_nak * nak_size)) / (nak_size / 4.0)); 

        if (html_mode) {
            printf("<h3 style='color: var(--accent); margin-top: 25px; margin-bottom: 10px;'>%s</h3>", telugu_mode ? "నామ నక్షత్రం (జనన నక్షత్రం ఆధారంగా పేరు మొదటి అక్షరం)" : "NAMA NAKSHATRA (Naming Letters Based on Birth)");
            printf("<div style='background: #1e1e24; padding: 15px; border-radius: 6px; border: 1px solid var(--border); line-height: 1.6;'>");
            printf("<b>%s</b> %s<br>", telugu_mode ? "జన్మ నక్షత్రం (Janma Nakshatra):" : "Janma Nakshatra:", telugu_mode ? te_nak_names[mo_nak] : nak_names[mo_nak]);
            printf("<b>%s</b> %d<br>", telugu_mode ? "పాదం (Pada):" : "Pada:", mo_pada + 1);
            printf("<br><span style='font-size:1.2em; color:#2ecc71;'><b>%s</b> <b style='color:#fff;'>%s</b></span><br><br>", 
                   telugu_mode ? "పేరుకు అనుకూలమైన మొదటి అక్షరం:" : "Recommended Starting Letter:", nama_aksharas[mo_nak][mo_pada]);
            printf("<span style='color:#aaa;'>%s %s: 1:%s, 2:%s, 3:%s, 4:%s</span>", 
                   telugu_mode ? te_nak_names[mo_nak] : nak_names[mo_nak],
                   telugu_mode ? "నక్షత్రంలోని 4 పాదాల అక్షరాలు" : "Syllables for all 4 Padas",
                   nama_aksharas[mo_nak][0], nama_aksharas[mo_nak][1], nama_aksharas[mo_nak][2], nama_aksharas[mo_nak][3]);
            printf("</div>\n");
        } else {
            printf("\n=== NAMA NAKSHATRA (SPECIFIC TO BIRTH TIME) ===\n");
            printf("--------------------------------------------------------------------------------\n");
            printf("%-30s : %s\n", telugu_mode ? "జన్మ నక్షత్రం (Janma Nakshatra)" : "Janma Nakshatra", telugu_mode ? te_nak_names[mo_nak] : nak_names[mo_nak]);
            printf("%-30s : %d\n", telugu_mode ? "పాదం (Pada)" : "Pada", mo_pada + 1);
            printf("--------------------------------------------------------------------------------\n");
            printf("%s: => %s <=\n", telugu_mode ? "పేరుకు అనుకూలమైన మొదటి అక్షరం" : "Recommended Starting Letter", nama_aksharas[mo_nak][mo_pada]);
            printf("--------------------------------------------------------------------------------\n");
            printf("%s %s: 1:%s | 2:%s | 3:%s | 4:%s\n", 
                    telugu_mode ? "మొత్తం 4 పాదాల అక్షరాలు" : "Syllables for all 4 Padas of", 
                    telugu_mode ? te_nak_names[mo_nak] : nak_names[mo_nak],
                    nama_aksharas[mo_nak][0], nama_aksharas[mo_nak][1], 
                    nama_aksharas[mo_nak][2], nama_aksharas[mo_nak][3]);
            printf("--------------------------------------------------------------------------------\n");
        }
    }

void analyze_final_outcomes(int lagna_rasi, int* p_rasi) {
        if (json_mode) return;

        if (html_mode) {
            printf("<h3 style='color: var(--accent); margin-top: 25px; margin-bottom: 10px;'>%s</h3>",
                   telugu_mode ? "గ్రహాల తుది ఫలితం (దశ/అంతర్దశలలో జరిగేవి — 8-Step సమన్వయం)"
                               : "Synthesized Final Outcome of Planets (D1 Fate — Synced with 8-Step Matrix)");
            printf("<table class='data-table'><tr><th>%s</th><th>%s</th><th>%s</th></tr>\n",
                   telugu_mode ? "గ్రహం" : "Graha",
                   telugu_mode ? "ఉద్దేశ్య స్కోర్" : "Intent",
                   telugu_mode ? "తుది ఫలితం" : "Synthesized Dasha / D1 Outcome");
        } else {
            if (telugu_mode) printf("\n[గ్రహాల తుది ఫలితం (దశ/అంతర్దశలలో జరిగేవి — 8-STEP సమన్వయం)]\n");
            else             printf("\n[SYNTHESIZED FINAL OUTCOME OF PLANETS (D1 FATE — SYNCED WITH 8-STEP MATRIX)]\n");
        }

        int lagnesh = get_rashi_lord(lagna_rasi);

        for (int p = 1; p <= 9; p++) {
            int h     = (p_rasi[p] - lagna_rasi + 12) % 12 + 1;
            int score = natal_scores[p]; // Synced from analyze_auspiciousness()

            bool is_dusthana       = (h == 6 || h == 8 || h == 12);
            bool is_kendra_trikona = (h == 1 || h == 4 || h == 5 || h == 7 || h == 9 || h == 10);
            bool is_upachaya       = (h == 3 || h == 6 || h == 10 || h == 11);

            string out_en, out_te;
            const char* col_hex = "#f1c40f";

            if (p <= 7) {
                bool is_lagnesh = (p == lagnesh);
                bool is_trine = false, is_kendra = false, is_dust_lord = false, is_maraka = false, is_badhaka = false;

                for (int hs = 1; hs <= 12; hs++) {
                    int hr = (lagna_rasi + hs - 1) % 12;
                    if (get_rashi_lord(hr) == p) {
                        if (hs == 1 || hs == 5 || hs == 9) is_trine = true;
                        if (hs == 1 || hs == 4 || hs == 7 || hs == 10) is_kendra = true;
                        if (hs == 6 || hs == 8 || hs == 12) is_dust_lord = true;
                        if (hs == 2 || hs == 7) is_maraka = true;
                        if ((lagna_rasi % 3 == 0 && hs == 11) ||
                            (lagna_rasi % 3 == 1 && hs == 9)  ||
                            (lagna_rasi % 3 == 2 && hs == 7)) is_badhaka = true;
                    }
                }
                bool is_yogakaraka = (is_trine && is_kendra && !is_lagnesh);

                if (score <= -4) {
                    col_hex = "#e74c3c";
                    if (is_lagnesh || is_yogakaraka) {
                        out_en = "Heavily Tested Protector (High Friction). Core mandate remains supportive, but severe affliction or Avayogi/Tara drag creates steep hurdles during its Dasha; pacification is essential before results stabilize.";
                        out_te = "తీవ్ర పరీక్షకు లోనైన శుభ గ్రహం. ప్రాథమిక ఆధిపత్యం మంచిదైనా, తీవ్రమైన దోషం/అవయోగి ప్రభావం వల్ల దశలో అడ్డంకులు ఎదురవుతాయి; శాంతి పరిహారాలు తప్పనిసరి.";
                    } else if (is_upachaya && !is_dusthana) {
                        out_en = "High-Friction Upachaya (Strained Gains, House " + to_string(h) + "). House placement fuels ambition, but heavily negative karmic/functional intent brings financial leaks, stress, or opposition; avoid impulsive risk and rely on Mantra/Daanam.";
                        out_te = "తీవ్ర ఘర్షణతో కూడిన ఉపచయ స్థితి (" + to_string(h) + "వ భావం). ఆశయాలు ఉన్నా, బలమైన ప్రతికూల ఉద్దేశ్యం వల్ల నష్టాలు, ఒత్తిడి లేదా అడ్డంకులు కలుగుతాయి; మంత్ర/దాన సాధన అవసరం.";
                    } else {
                        out_en = "High-Friction / Challenging Dasha (House " + to_string(h) + "). Significant karmic drag, delays, or losses surface in its periods; prioritize Mantra/Daanam and defensive planning rather than aggressive expansion.";
                        out_te = "తీవ్ర ప్రతికూల దశ (" + to_string(h) + "వ భావం). దీని దశ/అంతర్దశలలో జాప్యం, ఆటంకాలు లేదా ఒత్తిడి పెరుగుతాయి; మంత్ర/దాన పరిహారాలు మరియు జాగ్రత్త అవసరం.";
                    }
                } else if (score <= -2) {
                    col_hex = "#e67e22";
                    if (is_lagnesh || is_yogakaraka) {
                        out_en = "Tested Benefic (Delayed Delivery, House " + to_string(h) + "). Underlying functional promise is strong, but current afflictions slow momentum; consistent effort and gentle pacification unlock results.";
                        out_te = "పరీక్షాత్మక శుభ గ్రహం (" + to_string(h) + "వ భావం). ఆధిపత్య బలం ఉన్నా దోషాల వల్ల ఫలితాలు ఆలస్యంగా వస్తాయి; ఓర్పు మరియు శాంతితో పురోగతి లభిస్తుంది.";
                    } else if (h == 2 || h == 11) {
                        out_en = "Pressured Wealth/Gains Axis (House " + to_string(h) + "). Material progress is possible only through strict discipline, as negative functional or Tara factors create recurring financial/relational friction.";
                        out_te = "ఒత్తిడితో కూడిన ధన/లాభ స్థానం (" + to_string(h) + "వ భావం). ప్రతికూల అంశాల వల్ల ఆర్థిక లేదా కుటుంబ వ్యవహారాలలో శ్రమ మరియు క్రమశిక్షణ అవసరం.";
                    } else {
                        out_en = "Challenging / Effort-Heavy Period (House " + to_string(h) + "). Noticeable resistance, delays, or health/work strain appear during its periods; steady patience and charitable remedies cushion the impact.";
                        out_te = "శ్రమతో కూడిన ప్రతికూల కాలం (" + to_string(h) + "వ భావం). పనులలో జాప్యం మరియు ఒత్తిడి ఉంటాయి; దానాలు, జపాలతో ఉపశమనం లభిస్తుంది.";
                    }
                } else if (score >= 2) {
                    col_hex = "#2ecc71";
                    if (is_lagnesh) {
                        if (h == 2) {
                            out_en = "Supreme Protector in Dhana Bhava (House 2). Channels personal vitality directly into wealth accumulation, family stability, authoritative speech, and self-built security across its Dashas.";
                            out_te = "ధన భావంలో లగ్నాధిపతి (2వ భావం). వ్యక్తిగత బలం నేరుగా సంపద వృద్ధికి, కుటుంబ స్థిరత్వానికి, మరియు ప్రభావవంతమైన వాక్కుకు తోడ్పడుతుంది.";
                        } else if (h == 11) {
                            out_en = "Supreme Protector in Labha Bhava (House 11). Strongly favors fulfillment of ambitions, profitable networks, and sustained personal growth.";
                            out_te = "లాభ భావంలో లగ్నాధిపతి (11వ భావం). ఆశయాల నెరవేర్పుకు, లాభదాయక పరిచయాలకు మరియు నిరంతర అభివృద్ధికి అత్యంత అనుకూలం.";
                        } else if (is_kendra_trikona) {
                            out_en = "Supreme Protector in Power House (House " + to_string(h) + "). Acts as the chart's strongest shield, granting resilience, clear direction, and enduring well-being.";
                            out_te = "కేంద్ర/త్రికోణంలో లగ్నాధిపతి (" + to_string(h) + "వ భావం). జాతకానికి ప్రధాన రక్షకుడిగా ఉండి ఆరోగ్యం, స్థిరత్వం మరియు విజయాన్ని ఇస్తుంది.";
                        } else if (is_dusthana) {
                            out_en = "Resilient Protector in Testing House (House " + to_string(h) + "). Turns adversity, competition, or foreign shifts into hard-won personal strength.";
                            out_te = "దుస్థానంలో బలమైన లగ్నాధిపతి (" + to_string(h) + "వ భావం). సవాళ్లను, పోటీని అధిగమించి స్వయంకృషితో విజయాన్ని సాధిస్తుంది.";
                        } else {
                            out_en = "Self-Made Protector in Parakrama Bhava (House 3). Builds lasting success through initiative, courage, communication, and independent skill.";
                            out_te = "పరాక్రమ భావంలో లగ్నాధిపతి (3వ భావం). ధైర్యం, స్వయంకృషి మరియు నైపుణ్యంతో ఉన్నత స్థానాన్ని సాధిస్తుంది.";
                        }
                    } else if (is_yogakaraka) {
                        if (h == 2) {
                            out_en = "Yogakaraka Wealth & Status Builder (House 2). Fuses Kendra authority and Trikona grace directly into accumulated wealth, family prosperity, and lasting reputation.";
                            out_te = "ధన భావంలో యోగకారక గ్రహం (2వ భావం). కేంద్ర అధికారాన్ని, త్రికోణ అదృష్టాన్ని సంపద, కుటుంబ వృద్ధి మరియు గౌరవంగా మారుస్తుంది.";
                        } else if (h == 11) {
                            out_en = "Yogakaraka in Labha Bhava (House 11). Delivers major career rewards, high-value alliances, and compounding material gains during its periods.";
                            out_te = "లాభ భావంలో యోగకారక గ్రహం (11వ భావం). వృత్తిపరమైన విజయాలు, భారీ ఆర్థిక లాభాలు మరియు ఉన్నత పరిచయాలను అందిస్తుంది.";
                        } else if (is_kendra_trikona) {
                            out_en = "Premier Raja-Yoga Pillar (Yogakaraka, House " + to_string(h) + "). Reliable engine of career elevation, authority, and timely fortune.";
                            out_te = "ప్రధాన రాజయోగ కారకుడు (" + to_string(h) + "వ భావం). వృత్తి ఉన్నతి, అధికారం మరియు అదృష్టాన్ని నిరంతరం అందిస్తుంది.";
                        } else {
                            out_en = "Active Yogakaraka (House " + to_string(h) + "). Delivers meaningful breakthroughs through persistent effort and strategic adaptability.";
                            out_te = "క్రియాశీల యోగకారకుడు (" + to_string(h) + "వ భావం). నిరంతర ప్రయత్నంతో ముఖ్యమైన విజయాలను అందిస్తుంది.";
                        }
                    } else if (is_badhaka) {
                        if (h == 2 || h == 11) {
                            out_en = "Prosperous Yet Unpredictable (Badhaka in Wealth/Gains House " + to_string(h) + "). Yields strong material gains and social reach, though Badhaka lordship can add sudden detours; prefer Mantra/Charity over aggressive gemstone use.";
                            out_te = "లాభదాయకమైన బాధకాధిపతి (" + to_string(h) + "వ భావం). ఆర్థిక లాభాలు, పరిచయాలు బాగున్నా బాధక స్వభావం వల్ల ఆకస్మిక మలుపులు ఉండవచ్చు; రత్నం కంటే మంత్ర/దాన సాధన శ్రేయస్కరం.";
                        } else {
                            out_en = "Productive with Detours (Badhaka Lord, House " + to_string(h) + "). Generates positive outcomes through strong supporting yogas, while Badhaka undertones call for patience during sudden shifts.";
                            out_te = "అనుకూల ఫలితాలిచ్చే బాధకాధిపతి (" + to_string(h) + "వ భావం). శుభ యోగాల వల్ల లాభం ఉన్నా ఆకస్మిక మలుపులలో ఓర్పు అవసరం.";
                        }
                    } else if (h == 2) {
                        out_en = "Auspicious Dhana Bhava Placement (House 2). Supports steady savings, family harmony, and tangible asset growth during its periods.";
                        out_te = "శుభ ధన భావ స్థితి (2వ భావం). పొదుపు, కుటుంబ సౌఖ్యం మరియు ఆస్తి వృద్ధికి అనుకూలం.";
                    } else if (h == 11) {
                        out_en = "Auspicious Labha Bhava Placement (House 11). Favors consistent income growth, goal fulfillment, and supportive networks.";
                        out_te = "శుభ లాభ భావ స్థితి (11వ భావం). ఆదాయ వృద్ధికి, ఆశయాల నెరవేర్పుకు అనుకూలం.";
                    } else if (is_kendra_trikona) {
                        out_en = "Highly Auspicious Pillar (House " + to_string(h) + "). Operates with clean benefic intent in a foundational house, bringing steady fortune, clarity, and support.";
                        out_te = "అత్యంత శుభ స్థితి (" + to_string(h) + "వ భావం). కేంద్ర/త్రికోణ బలంతో అదృష్టం, స్థిరత్వం మరియు సహకారాన్ని ఇస్తుంది.";
                    } else if (is_dusthana) {
                        out_en = "Resilient Overcoming of Obstacles (House " + to_string(h) + "). Strong positive intent converts Dusthana challenges into competitive wins, debt clearance, or foreign gains.";
                        out_te = "అడ్డంకులను జయించే శుభ బలం (" + to_string(h) + "వ భావం). పోటీలో విజయం, రుణ విముక్తి లేదా విదేశీ లాభాలను ఇస్తుంది.";
                    } else {
                        out_en = "Initiative-Driven Success (House 3). Rewards courage, communication, and self-directed enterprise.";
                        out_te = "ప్రయత్నంతో కూడిన విజయం (3వ భావం). ధైర్యం, నైపుణ్యం మరియు స్వయంకృషితో మంచి ఫలితాలు వస్తాయి.";
                    }
                } else {
                    // Mixed / Conditional Intent (-1, 0, +1)
                    col_hex = "#f1c40f";
                    if (is_lagnesh || is_yogakaraka) {
                        out_en = "Balanced Protector / Yogakaraka (Mixed Intent, House " + to_string(h) + "). Core functional mandate is supportive, but local house/Tara/SAV drag requires steady effort for full delivery.";
                        out_te = "సమతుల్య శుభ గ్రహం (మిశ్రమ ఉద్దేశ్యం, " + to_string(h) + "వ భావం). ఆధిపత్యం అనుకూలమైనా స్థానిక దోషాల వల్ల నిరంతర శ్రమతో ఫలితాలు సిద్ధిస్తాయి.";
                    } else if (is_trine && is_dust_lord && is_kendra_trikona) {
                        out_en = "Mixed / Conditional Fortune (House " + to_string(h) + "). Blends Trikona wisdom and protective yogas with Dusthana co-lord or Tara friction; delivers solid gains when approached with discipline.";
                        out_te = "మిశ్రమ అదృష్ట ఫలితం (" + to_string(h) + "వ భావం). త్రికోణ శుభ ఫలితాలతో పాటు దుస్థాన ఆధిపత్యం లేదా తారా దోష ప్రభావం ఉంటుంది; క్రమశిక్షణతో మంచి ఫలితాలు వస్తాయి.";
                    } else if (is_maraka && (h == 2 || h == 11)) {
                        out_en = "Demanding Wealth & Network Axis (Mixed Intent, House " + to_string(h) + "). Supports financial and social gains through sustained effort, while Maraka/affliction undertones require careful pacing.";
                        out_te = "శ్రమతో కూడిన ధన/లాభ స్థానం (మిశ్రమ ఉద్దేశ్యం, " + to_string(h) + "వ భావం). ఆర్థిక వృద్ధి ఉన్నా మారక/దోష ప్రభావాల వల్ల జాగ్రత్త అవసరం.";
                    } else if (is_kendra_trikona) {
                        out_en = "Stabilizing Through Discipline (Mixed Intent, House " + to_string(h) + "). Foundational house placement brings gradual maturity and steadiness, though underlying Maraka/Dusthana lordship demands patience.";
                        out_te = "క్రమశిక్షణతో కూడిన స్థిరత్వం (మిశ్రమ ఉద్దేశ్యం, " + to_string(h) + "వ భావం). కేంద్ర/త్రికోణ స్థితి స్థిరత్వాన్ని ఇచ్చినా ఆధిపత్య దోషాల వల్ల ఓర్పు అవసరం.";
                    } else if (is_dusthana) {
                        out_en = "Cautious / Testing Placement (Mixed Intent, House " + to_string(h) + "). Produces mixed periods of hard work, adjustments, and gradual resilience; standard planetary mantras help keep balance.";
                        out_te = "జాగ్రత్త అవసరమైన దుస్థాన స్థితి (మిశ్రమ ఉద్దేశ్యం, " + to_string(h) + "వ భావం). శ్రమ, మార్పులు ఉంటాయి; సాధారణ గ్రహ జపాలు సమతుల్యతను ఇస్తాయి.";
                    } else {
                        out_en = "Effort-Dependent Growth (Mixed Intent, House " + to_string(h) + "). Yields proportional progress in wealth, skills, or networks depending on active transits and Dasha synergy.";
                        out_te = "ప్రయత్న ఆధారిత వృద్ధి (మిశ్రమ ఉద్దేశ్యం, " + to_string(h) + "వ భావం). గోచారం మరియు దశల అనుకూలతను బట్టి ఫలితాలు ఉంటాయి.";
                    }
                }
            } else {
                // Shadow Nodes (Rahu = 8, Ketu = 9)
                int disp_idx = get_rashi_lord(p_rasi[p]);
                string disp_en = p_names_full[disp_idx];
                string disp_te = get_planet_name(disp_idx);

                if (score >= 2) {
                    col_hex = "#2ecc71";
                    if (is_upachaya) {
                        out_en = "Highly Productive Upachaya Node (House " + to_string(h) + "). Grows steadily stronger over time, delivering decisive material or career breakthroughs by channeling dispositor " + disp_en + " (prefer Mantra/Sadhana over trial-free gems).";
                        out_te = "ఉపచయంలో అత్యంత అనుకూల ఛాయా గ్రహం (" + to_string(h) + "వ భావం). కాలక్రమేణా బలపడి, రాశ్యాధిపతి " + disp_te + " శక్తి ద్వారా గొప్ప పురోగతిని ఇస్తుంది (మంత్ర సాధన ప్రధానం).";
                    } else {
                        out_en = "Supportive Karmic Amplifier (House " + to_string(h) + "). Channels the favorable agenda of dispositor " + disp_en + " into focused, unconventional breakthroughs.";
                        out_te = "అనుకూల కర్మ ప్రేరకం (" + to_string(h) + "వ భావం). రాశ్యాధిపతి " + disp_te + " శుభ బలాన్ని వినూత్న విజయాలుగా మారుస్తుంది.";
                    }
                } else if (score <= -2) {
                    col_hex = "#e74c3c";
                    if (h == 8 || h == 12) {
                        out_en = "Volatile Dusthana Node (House " + to_string(h) + "). Can trigger abrupt shifts, hidden stress, or detachment via dispositor " + disp_en + "; prioritize grounding routines and spiritual pacification.";
                        out_te = "దుస్థానంలో తీవ్ర ఛాయా గ్రహం (" + to_string(h) + "వ భావం). రాశ్యాధిపతి " + disp_te + " ద్వారా ఆకస్మిక మార్పులు లేదా ఒత్తిడి కలగవచ్చు; ఆధ్యాత్మిక శాంతి అవసరం.";
                    } else {
                        out_en = "Restless / Afflicted Node (House " + to_string(h) + "). Amplifies illusions, abrupt pivots, or friction tied to dispositor " + disp_en + "; avoid shortcuts and use Mantra/Daanam.";
                        out_te = "అస్థిర ఛాయా గ్రహం (" + to_string(h) + "వ భావం). రాశ్యాధిపతి " + disp_te + " ద్వారా అయోమయం లేదా ఘర్షణ కలగవచ్చు; మంత్ర/దాన పరిహారాలు చేయాలి.";
                    }
                } else {
                    col_hex = "#f1c40f";
                    if (is_kendra_trikona) {
                        out_en = "Karmic Amplifier (Mixed Intent, House " + to_string(h) + "). Magnifies core life themes with unexpected turns while relying heavily on dispositor " + disp_en + " to stabilize physical outcomes.";
                        out_te = "కర్మ ప్రభావ గ్రహం (మిశ్రమ ఉద్దేశ్యం, " + to_string(h) + "వ భావం). ఆకస్మిక మార్పులతో కూడిన ఫలితాలను ఇస్తూ, స్థిరత్వం కోసం రాశ్యాధిపతి " + disp_te + " పై ఆధారపడుతుంది.";
                    } else if (h == 2 || h == 3 || h == 11) {
                        out_en = "Unconventional Growth Drive (Mixed Intent, House " + to_string(h) + "). Pushes material or skill expansion through non-traditional paths governed by dispositor " + disp_en + ".";
                        out_te = "వినూత్న వృద్ధి కారకం (మిశ్రమ ఉద్దేశ్యం, " + to_string(h) + "వ భావం). రాశ్యాధిపతి " + disp_te + " ఆధ్వర్యంలో ప్రత్యేక మార్గాల ద్వారా పురోగతిని ఇస్తుంది.";
                    } else {
                        out_en = "Karmic Testing Node (Mixed Intent, House " + to_string(h) + "). Brings intermittent friction and deep introspection governed by dispositor " + disp_en + ".";
                        out_te = "కర్మ పరీక్షా స్థితి (మిశ్రమ ఉద్దేశ్యం, " + to_string(h) + "వ భావం). రాశ్యాధిపతి " + disp_te + " ఆధ్వర్యంలో అనుభవాలను, ఆత్మపరిశీలనను ఇస్తుంది.";
                    }
                }
            }

            char score_tag[32];
            snprintf(score_tag, sizeof(score_tag), "%+d", score);

            if (html_mode) {
                printf("<tr><td><b>%s</b></td><td><b style='color:%s;'>%s</b></td><td>%s</td></tr>\n",
                       telugu_mode ? get_planet_name(p).c_str() : p_names_full[p],
                       col_hex, score_tag,
                       telugu_mode ? out_te.c_str() : out_en.c_str());
            } else {
                if (telugu_mode) {
                    printf("  - %-12s [%+3d]: %s\n", get_planet_name(p).c_str(), score, out_te.c_str());
                } else {
                    printf("  - %-8s [%+3d]: %s\n", p_names_full[p], score, out_en.c_str());
                }
            }
        }
        if (html_mode) printf("</table>\n");
    }
	
    void analyze_varga_fate(int v_num, int v_lagna, int* p_rasi) {
        printf("\n[MICRO-CHART FATE & ENGAGEMENT]\n");
        printf("  - %s\n", get_varga_theme(v_num).c_str());
        printf("  - Micro-Environment (Varga Lagna): %s\n\n", rashi_names[v_lagna]);

        for (int i=1; i<=9; i++) {
            int h = (p_rasi[i] - v_lagna + 12) % 12 + 1;
            printf("  - %s is located in House %d of this Varga.\n", p_names_full[i], h);
            printf("    * %s\n", get_varga_engagement(h).c_str());
        }
    }

void analyze_yogas(int* p_rasi, int lagna) {
        if (json_mode) return;

        if (html_mode) {
            printf("<h3 style='color: var(--accent); margin-top: 25px; margin-bottom: 10px;'>%s</h3>",
                   telugu_mode ? "ప్రధాన యోగాలు (రాజయోగాలు)" : "Major Yogas Detected");
            printf("<ul style='background: #1e1e24; padding: 20px 20px 20px 40px; margin: 0; border-radius: 6px; border: 1px solid var(--border); line-height: 1.6;'>");
        } else {
            if (telugu_mode) printf("\n[ప్రధాన యోగాలు (రాజయోగాలు)]\n");
            else printf("\n[MAJOR YOGAS DETECTED]\n");
        }

        bool yoga_found = false;
        auto in_kendra = [](int r, int l) {
            int h = (r - l + 12) % 12 + 1;
            return (h == 1 || h == 4 || h == 7 || h == 10);
        };
        auto is_own_exalt = [](int r, int ex, int own1, int own2) {
            return (r == ex || r == own1 || r == own2);
        };

        // Precompute Surya Siddhanta combustion & debilitation flags so yoga status matches 8-Step Engine
        static const int deb_r[8] = {-1, 6, 7, 3, 11, 9, 5, 0};
        static const int se_p[8]  = {-1, SE_SUN, SE_MOON, SE_MARS, SE_MERCURY, SE_JUPITER, SE_VENUS, SE_SATURN};
        bool is_comb[8] = {false};
        for (int p = 2; p <= 7; p++) {
            double xx[6]; char serr[256];
            swe_calc_ut(tjd_ut, se_p[p], iflag | SEFLG_SPEED, xx, serr);
            bool retro = (xx[3] < 0.0) && (p != 2);

            double sep = std::abs(fmod(planet_lons[p] - planet_lons[1] + 360.0, 360.0));
            if (sep > 180.0) sep = 360.0 - sep;
            double orb = (p == 2) ? 12.0 : (p == 3) ? 17.0 : (p == 4) ? (retro ? 12.0 : 14.0)
                       : (p == 5) ? 11.0 : (p == 6) ? (retro ? 8.0 : 10.0) : 15.0;
            is_comb[p] = (sep <= orb);
        }

        auto bhanga_note = [&](bool combust, bool neecha) -> pair<string, string> {
            if (!combust && !neecha) return {"", ""};
            string en = " [Note: Weakened by ";
            string te = " [గమనిక: ";
            if (combust && neecha) { en += "Combustion & Debilitation]"; te += "అస్తంగతం & నీచ స్థితి వల్ల బలహీనం]"; }
            else if (combust)      { en += "Combustion]";                te += "అస్తంగతం వల్ల బలహీనం]"; }
            else                   { en += "Debilitation]";              te += "నీచ స్థితి వల్ల బలహీనం]"; }
            return {en, te};
        };

        auto print_yoga = [&](string name_en, string name_te, string desc_en, string desc_te, bool weakened = false) {
            yoga_found = true; // FIX: Mark yoga detected so empty fallback does not trigger
            const string& name = telugu_mode ? name_te : name_en;
            const string& desc = telugu_mode ? desc_te : desc_en;
            const char* color  = weakened ? "#f39c12" : "#3498db";

            if (html_mode) {
                printf("<li style='margin-bottom:8px;'><b style='color:%s;'>%s:</b> %s</li>\n",
                       color, name.c_str(), desc.c_str());
            } else {
                printf("  - %s: %s\n", name.c_str(), desc.c_str());
            }
        };

        // 1. Pancha Mahapurusha Yogas
        if (in_kendra(p_rasi[3], lagna) && is_own_exalt(p_rasi[3], 9, 0, 7)) {
            auto n = bhanga_note(is_comb[3], false);
            print_yoga("Ruchaka Yoga", "రుచక మహాపురుష యోగం",
                       "Mars is placed in a Kendra in its own or exalted sign, granting courage, leadership, and strength in technical or land domains." + n.first,
                       "కుజుడు కేంద్రంలో స్వక్షేత్రం లేదా ఉచ్చ రాశిలో ఉండటం వల్ల ధైర్యం, నాయకత్వ లక్షణాలు, మరియు స్థిరాస్తి/సాంకేతిక రంగాలలో విజయం కలుగుతాయి." + n.second,
                       is_comb[3]);
        }
        if (in_kendra(p_rasi[4], lagna) && is_own_exalt(p_rasi[4], 5, 2, 5)) {
            auto n = bhanga_note(is_comb[4], false);
            print_yoga("Bhadra Yoga", "భద్ర మహాపురుష యోగం",
                       "Mercury is placed in a Kendra in its own or exalted sign, granting sharp intellect, eloquent communication, and commercial acumen." + n.first,
                       "బుధుడు కేంద్రంలో స్వక్షేత్రం లేదా ఉచ్చ రాశిలో ఉండటం వల్ల తీక్షణమైన బుద్ధి, వాక్చాతుర్యం, మరియు వ్యాపార నైపుణ్యం కలుగుతాయి." + n.second,
                       is_comb[4]);
        }
        if (in_kendra(p_rasi[5], lagna) && is_own_exalt(p_rasi[5], 3, 8, 11)) {
            auto n = bhanga_note(is_comb[5], false);
            print_yoga("Hamsa Yoga", "హంస మహాపురుష యోగం",
                       "Jupiter is placed in a Kendra in its own or exalted sign, conferring wisdom, ethical authority, and spiritual respect." + n.first,
                       "గురుడు కేంద్రంలో స్వక్షేత్రం లేదా ఉచ్చ రాశిలో ఉండటం వల్ల జ్ఞానం, ధార్మిక గౌరవం, మరియు ఆధ్యాత్మిక ఉన్నతి లభిస్తాయి." + n.second,
                       is_comb[5]);
        }
        if (in_kendra(p_rasi[6], lagna) && is_own_exalt(p_rasi[6], 11, 1, 6)) {
            auto n = bhanga_note(is_comb[6], false);
            print_yoga("Malavya Yoga", "మాళవ్య మహాపురుష యోగం",
                       "Venus is placed in a Kendra in its own or exalted sign, bestowing comfort, artistic refinement, and social magnetism." + n.first,
                       "శుక్రుడు కేంద్రంలో స్వక్షేత్రం లేదా ఉచ్చ రాశిలో ఉండటం వల్ల సుఖసంతోషాలు, కళా నైపుణ్యం, మరియు ఆకర్షణ శక్తి లభిస్తాయి." + n.second,
                       is_comb[6]);
        }
        if (in_kendra(p_rasi[7], lagna) && is_own_exalt(p_rasi[7], 6, 9, 10)) {
            auto n = bhanga_note(is_comb[7], false);
            print_yoga("Sasa Yoga", "శశ మహాపురుష యోగం",
                       "Saturn is placed in a Kendra in its own or exalted sign, granting endurance, discipline, and lasting administrative authority." + n.first,
                       "శని కేంద్రంలో స్వక్షేత్రం లేదా ఉచ్చ రాశిలో ఉండటం వల్ల ఓర్పు, క్రమశిక్షణ, మరియు దీర్ఘకాలిక అధికారం సిద్ధిస్తాయి." + n.second,
                       is_comb[7]);
        }

        // 2. Classic Planetary Yogas
        if (in_kendra(p_rasi[5], p_rasi[2])) {
            bool gk_comb = is_comb[5] || is_comb[2];
            bool gk_deb  = (p_rasi[5] == deb_r[5]) || (p_rasi[2] == deb_r[2]);
            auto n = bhanga_note(gk_comb, gk_deb);
            print_yoga("Gajakesari Yoga", "గజకేసరి యోగం",
                       "Jupiter forms a Kendra relationship with the Moon, imparting resilience, reputation, and sound judgment." + n.first,
                       "గురువు చంద్రుని నుండి కేంద్రంలో ఉండటం వల్ల కీర్తి, స్థైర్యం, మరియు మంచి వివేచన శక్తి కలుగుతాయి." + n.second,
                       gk_comb || gk_deb);
        }
        if (p_rasi[1] == p_rasi[4]) {
            bool ba_comb = is_comb[4];
            bool ba_deb  = (p_rasi[1] == deb_r[1]) || (p_rasi[4] == deb_r[4]);
            auto n = bhanga_note(ba_comb, ba_deb);
            print_yoga("Budhaditya Yoga", "బుధాదిత్య యోగం",
                       "Sun and Mercury are conjunct, creating an analytical, articulate, and quick-learning intellect." + n.first,
                       "సూర్య-బుధుల కలయిక వల్ల విశ్లేషణాత్మక ఆలోచన, ప్రతిభ, మరియు వేగవంతమైన గ్రహణశక్తి కలుగుతాయి." + n.second,
                       ba_comb || ba_deb);
        }
        if (p_rasi[2] == p_rasi[3]) {
            bool cm_comb = is_comb[2] || is_comb[3];
            bool cm_deb  = (p_rasi[2] == deb_r[2]) || (p_rasi[3] == deb_r[3]);
            auto n = bhanga_note(cm_comb, cm_deb);
            print_yoga("Chandra-Mangala Yoga", "చంద్ర-మంగళ యోగం",
                       "Moon and Mars are conjunct, generating high emotional drive, enterprise, and strong financial ambition." + n.first,
                       "చంద్ర-కుజుల కలయిక వల్ల తీవ్రమైన కార్యదీక్ష, ధైర్యం, మరియు ఆర్థిక వృద్ధిపై బలమైన ఆసక్తి కలుగుతాయి." + n.second,
                       cm_comb || cm_deb);
        }

        if (!yoga_found) {
            if (html_mode) {
                printf("<li style='color: #888;'>%s</li>\n",
                       telugu_mode ? "ఈ జాతక చక్రంలో ప్రధాన మహాపురుష/గ్రహ యోగాలు ఏవీ గుర్తించబడలేదు."
                                   : "No major primary Mahapurusha or classic yogas detected in this specific alignment.");
            } else {
                if (telugu_mode) printf("  - ఈ జాతక చక్రంలో ప్రధాన మహాపురుష/గ్రహ యోగాలు ఏవీ గుర్తించబడలేదు.\n");
                else printf("  - No major primary Mahapurusha or classic yogas detected in this specific alignment.\n");
            }
        }
        if (html_mode) printf("</ul>\n");
    }

void analyze_doshas(int* p_rasi, int lagna) {
        if (json_mode) return;

        if (!html_mode) {
            if (telugu_mode) printf("\n[ప్రధాన దోషాలు (గమనించాల్సినవి)]\n");
            else printf("\n[MAJOR DOSHAS DETECTED]\n");
        } else {
            printf("<h2 style='margin-top: 30px; margin-bottom: 15px; color: var(--accent); border-bottom: 1px solid var(--border); padding-bottom: 5px;'>%s</h2>", telugu_mode ? "ప్రధాన దోషాలు (గమనించాల్సినవి)" : "Major Doshas Detected");
        }
        
        bool dosha_found = false;
        int ma_h_lagna = (p_rasi[3] - lagna + 12) % 12 + 1;
        int ma_h_moon = (p_rasi[3] - p_rasi[2] + 12) % 12 + 1;
        bool lagna_kuja = (ma_h_lagna==1 || ma_h_lagna==2 || ma_h_lagna==4 || ma_h_lagna==7 || ma_h_lagna==8 || ma_h_lagna==12);
        bool moon_kuja = (ma_h_moon==1 || ma_h_moon==2 || ma_h_moon==4 || ma_h_moon==7 || ma_h_moon==8 || ma_h_moon==12);

        if (lagna_kuja || moon_kuja) {
            // --- KUJA DOSHA CANCELLATION (BHANGA) ALGORITHMS ---
            int cancel_code = 0;
            int ma_rashi = p_rasi[3];
            int ju_rashi = p_rasi[5];
            int mo_rashi = p_rasi[2];
            int ve_rashi = p_rasi[6];
            int sa_rashi = p_rasi[7];
            int ra_rashi = p_rasi[8];
            
            auto aspects = [&](int p, int target_rashi) {
                int r = p_rasi[p];
                int d = (target_rashi - r + 12) % 12 + 1;
                if (d == 7) return true;
                if (p == 3 && (d == 4 || d == 8)) return true;
                if (p == 5 && (d == 5 || d == 9)) return true;
                if (p == 7 && (d == 3 || d == 10)) return true;
                return false;
            };

            bool ju_aspects_ma = (ju_rashi == ma_rashi || aspects(5, ma_rashi));
            bool mo_aspects_ma = (mo_rashi == ma_rashi || aspects(2, ma_rashi));
            bool ve_aspects_ma = (ve_rashi == ma_rashi || aspects(6, ma_rashi));
            bool sa_aspects_ma = (sa_rashi == ma_rashi || aspects(7, ma_rashi));
            bool ra_conjunct_ma = (ra_rashi == ma_rashi);

            int d9_ma_rashi = get_varga(9, planet_lons[3]);

            // Calculate Age using system clock vs birth date (tjd_ut)
            time_t t = time(nullptr); tm* now = localtime(&t);
            int current_year = now->tm_year + 1900;
            int by, bm, bd; double bjut;
            swe_revjul(tjd_ut + (location.tz_offset/24.0), SE_GREG_CAL, &by, &bm, &bd, &bjut);
            int age = current_year - by;

            // Priority Check list (1 to 10 based on strength of cancellation)
            if (ma_rashi == 0 || ma_rashi == 7 || ma_rashi == 9) cancel_code = 1; // Own/Exalted
            else if (ju_aspects_ma) cancel_code = 2; // Jupiter blessing
            else if (mo_aspects_ma) cancel_code = 3; // Moon blessing
            else if (ve_aspects_ma || ve_rashi == (lagna + 6)%12) cancel_code = 4; // Venus blessing / in 7th
            else if (sa_aspects_ma || ra_conjunct_ma) cancel_code = 5; // Saturn/Rahu absorbs
            else if (ma_h_lagna == 2 && (ma_rashi == 2 || ma_rashi == 5)) cancel_code = 6; // 2nd house Gemini/Virgo
            else if (ma_h_lagna == 4 && (ma_rashi == 0 || ma_rashi == 7 || ma_rashi == 9)) cancel_code = 6; // 4th house Ari/Sco/Cap
            else if (ma_h_lagna == 7 && (ma_rashi == 3 || ma_rashi == 9 || ma_rashi == 2 || ma_rashi == 5)) cancel_code = 6; // 7th house Can/Cap/Gem/Vir
            else if (ma_h_lagna == 8 && (ma_rashi == 8 || ma_rashi == 11 || ma_rashi == 3 || ma_rashi == 4)) cancel_code = 6; // 8th house Sag/Pis/Can/Leo
            else if (ma_h_lagna == 12 && (ma_rashi == 1 || ma_rashi == 6)) cancel_code = 6; // 12th house Tau/Lib
            else if (ma_h_lagna == 1) cancel_code = 7; // Mars in Lagna exception
            else if (d9_ma_rashi == 0 || d9_ma_rashi == 7 || d9_ma_rashi == 9) cancel_code = 8; // Strong in D9
            else if (ma_rashi == 3 || ma_rashi == 4 || ma_rashi == 8 || ma_rashi == 11) cancel_code = 9; // Friendly sign
            else if (age >= 28) cancel_code = 10; // Age maturity override

            string severity = "Medium";
            if (cancel_code == 0 && (ma_h_lagna == 7 || ma_h_lagna == 8 || ma_h_moon == 7 || ma_h_moon == 8)) severity = "High";
            else if (cancel_code > 0) severity = "Cancelled";

            // --- UI PRINTING ---
            if (html_mode) {
                string border_color = (severity == "High") ? "#e74c3c" : ((severity == "Cancelled") ? "#2ecc71" : "#f39c12");
                string translated_severity = telugu_mode ? ((severity == "High") ? "తీవ్రం (High)" : (severity == "Cancelled" ? "రద్దు అయింది (Cancelled)" : "మధ్యస్థం (Medium)")) : severity;
                
                printf("<div style='margin-bottom:15px; padding:15px; background:#2a2a35; border-left:4px solid %s; border-radius:4px;'>", border_color.c_str());
                printf("<h4 style='margin-top:0; color:#e0e0e0;'>%s <span style='color:%s; font-size:12px;'>(%s: %s)</span></h4>", 
                       telugu_mode ? "మంగళ (కుజ) దోషం" : "Mangal (Kuja) Dosha", border_color.c_str(), 
                       telugu_mode ? "తీవ్రత" : "Severity", translated_severity.c_str());
                       
                printf("<p style='margin:5px 0; font-size:14px; line-height:1.6;'>%s</p>", 
                       telugu_mode ? te_get_mangal_dosha_text(ma_h_lagna, ma_h_moon, cancel_code, severity, html_mode).c_str() 
                                   : get_mangal_dosha_text(ma_h_lagna, ma_h_moon, cancel_code, severity, html_mode).c_str());
                printf("</div>\n");
            } else {
                if (telugu_mode) printf("  - కుజ దోషం (%s): %s\n", severity.c_str(), te_get_mangal_dosha_text(ma_h_lagna, ma_h_moon, cancel_code, severity, html_mode).c_str());
                else printf("  - Mangal Dosha (%s): %s\n", severity.c_str(), get_mangal_dosha_text(ma_h_lagna, ma_h_moon, cancel_code, severity, html_mode).c_str());
            }
            dosha_found = true;
        }

        // --- EXACT-LONGITUDE KALA SARPA / KALA AMRITA DOSHA ---
        bool all_rahu_to_ketu = true; // 0°..180° forward from Rahu -> Kala Amrita
        bool all_ketu_to_rahu = true; // 180°..360° forward from Rahu -> Kala Sarpa
        for (int i = 1; i <= 7; i++) {
            double arc = norm_lon_360(planet_lons[i] - planet_lons[8]);
            if (arc > 180.0 && arc < 360.0) all_rahu_to_ketu = false;
            if (arc > 0.0   && arc < 180.0) all_ketu_to_rahu = false;
        }
        bool has_kala_sarpa  = all_ketu_to_rahu && !all_rahu_to_ketu;
        bool has_kala_amrita = all_rahu_to_ketu && !all_ketu_to_rahu;

        if (has_kala_sarpa || has_kala_amrita) {
            auto is_k_lagna = [&](int rr) {
                int dd = (rr - lagna + 12) % 12 + 1;
                return (dd == 1 || dd == 4 || dd == 7 || dd == 10);
            };
            bool guru_strong_kendra   = is_k_lagna(p_rasi[5]) && (p_rasi[5] == 3 || p_rasi[5] == 8 || p_rasi[5] == 11);
            bool shukra_strong_kendra = is_k_lagna(p_rasi[6]) && (p_rasi[6] == 11 || p_rasi[6] == 1 || p_rasi[6] == 6);
            bool guru_on_axis         = (p_rasi[5] == p_rasi[8] || p_rasi[5] == p_rasi[9]);
            bool ks_mitigated         = (guru_strong_kendra || shukra_strong_kendra || guru_on_axis);

            string title_en = has_kala_sarpa
                ? (ks_mitigated ? "Kala Sarpa Yoga (Mitigated / Bhanga)" : "Kala Sarpa Dosha (Active)")
                : (ks_mitigated ? "Kala Amrita Yoga (Mitigated)" : "Kala Amrita Yoga");
            string title_te = has_kala_sarpa
                ? (ks_mitigated ? "కాల సర్ప యోగం (ఉపశమనం / భంగం)" : "కాల సర్ప దోషం (క్రియాశీలం)")
                : (ks_mitigated ? "కాల అమృత యోగం (ఉపశమనం)" : "కాల అమృత యోగం");

            string desc_en, desc_te;
            if (has_kala_sarpa) {
                desc_en = ks_mitigated
                    ? "All 7 planets lie on the Ketu-to-Rahu arc, creating early karmic pressure, but a strong Kendra benefic or Guru on the nodal axis significantly softens the dosha and channels it into steady achievement."
                    : "All 7 physical planets are hemmed within the exact Ketu-to-Rahu longitude arc. This enforces delays and intense focus in the first half of life, building pressure that often releases into major breakthroughs later.";
                desc_te = ks_mitigated
                    ? "అన్ని గ్రహాలు కేతు-రాహు అక్షంలో ఉన్నప్పటికీ, కేంద్రంలో బలమైన శుభ గ్రహం లేదా రాహు-కేతువులతో గురు కలయిక వల్ల ఈ దోష తీవ్రత గణనీయంగా తగ్గుతుంది."
                    : "అన్ని ప్రధాన గ్రహాలు కేతువు నుండి రాహువు వైపు ఖచ్చితమైన డిగ్రీల మధ్య బంధించబడ్డాయి. ఇది జీవిత తొలి భాగంలో జాప్యాన్ని సృష్టించినా, వయసు పెరిగేకొద్దీ భారీ విజయాన్ని ఇస్తుంది.";
            } else {
                desc_en = ks_mitigated
                    ? "All 7 physical planets lie on the Rahu-to-Ketu arc (Kala Amrita Yoga) with benefic mitigation. It favors spiritual depth, detachment from friction, and resilient personal growth."
                    : "All 7 physical planets are hemmed within the exact Rahu-to-Ketu longitude arc (Kala Amrita Yoga). Less materially turbulent than Kala Sarpa, it intensifies inner seeking, unconventional paths, and sudden spiritual pivots.";
                desc_te = ks_mitigated
                    ? "అన్ని గ్రహాలు రాహువు నుండి కేతువు వైపు అక్షంలో ఉన్నాయి (కాల అమృత యోగం) మరియు శుభ గ్రహ ఉపశమనం కలిగి ఉంది. ఇది ఆధ్యాత్మిక పురోగతిని, స్థిరత్వాన్ని ఇస్తుంది."
                    : "అన్ని ప్రధాన గ్రహాలు రాహువు నుండి కేతువు వైపు ఖచ్చితమైన డిగ్రీల మధ్య ఉన్నాయి (కాల అమృత యోగం). ఇది భౌతిక ఒడిదుడుకుల కంటే ఆధ్యాత్మిక చింతనను, ప్రత్యేక జీవన మార్గాన్ని ఇస్తుంది.";
            }

            const char* border_col = (has_kala_sarpa && !ks_mitigated) ? "#e74c3c" : (ks_mitigated ? "#2ecc71" : "#f39c12");

            if (html_mode) {
                printf("<div style='margin-bottom:15px; padding:15px; background:#2a2a35; border-left:4px solid %s; border-radius:4px;'>", border_col);
                printf("<h4 style='margin-top:0; color:#e0e0e0;'>%s</h4>", telugu_mode ? title_te.c_str() : title_en.c_str());
                printf("<p style='margin:5px 0; font-size:14px; line-height:1.6;'>%s</p>", telugu_mode ? desc_te.c_str() : desc_en.c_str());
                printf("</div>\n");
            } else {
                printf("  - %s: %s\n",
                       telugu_mode ? title_te.c_str() : title_en.c_str(),
                       telugu_mode ? desc_te.c_str() : desc_en.c_str());
            }
            dosha_found = true;
        }
        
        if(!dosha_found) {
            if (html_mode) {
                printf("<div style='padding:15px; background:#2a2a35; border-left:4px solid #2ecc71; border-radius:4px;'>");
                printf("<p style='margin:0; font-size:14px; color:#e0e0e0;'>%s</p>", telugu_mode ? "ఈ జాతకంలో ఎటువంటి ప్రధాన నిర్మాణ దోషాలు లేవు. జాతకం చాలా పరిశుభ్రంగా ఉంది." : "No major structural doshas (Mangal/Kala Sarpa) detected. The chart is clear.");
                printf("</div>\n");
            } else {
                if (telugu_mode) printf("  - ఈ జాతకంలో ఎటువంటి ప్రధాన నిర్మాణ దోషాలు లేవు.\n");
                else printf("  - No major structural doshas detected.\n");
            }
        }
        
        fflush(stdout);
    }
void analyze_progeny(bool is_female = false, bool gender_provided = false) {
        if (json_mode) return;

        if (html_mode) {
            printf("<h2 style='margin-top: 20px; color: var(--accent); border-bottom: 1px solid var(--border); padding-bottom: 5px;'>%s</h2>", telugu_mode ? "సంతాన విశ్లేషణ (PROGENY & D7 SAPTAMSHA ANALYSIS)" : "SANTAN YOGA & DOSHA (PROGENY & D7 SAPTAMSHA ANALYSIS)");
            
            printf("<div style='background: #311b1b; padding: 15px; border-radius: 6px; border-left: 4px solid #e74c3c; margin-bottom: 25px;'>");
            printf("<h4 style='margin: 0 0 8px 0; color: #e74c3c;'>%s</h4>", telugu_mode ? "ముఖ్య గమనిక / చట్టపరమైన నిరాకరణ (DISCLAIMER)" : "LEGAL & ALGORITHMIC DISCLAIMER");
            printf("<p style='margin: 0; font-size: 13px; color: #ccc; line-height: 1.5;'>%s</p>", telugu_mode ? "ఇక్కడ అందించిన సమాచారం ప్రాచీన పరాశర మరియు జైమిని గణిత పద్ధతుల ఆధారంగా లెక్కించబడింది. ఇది కేవలం జ్యోతిష్య పరిశోధన మరియు విద్యా ప్రయోజనాల కోసం మాత్రమే. ఈ ఫలితాల ఖచ్చితత్వానికి మేము ఎలాంటి బాధ్యత వహించము. అంతేకాకుండా, భారతీయ చట్టాలకు (PCPNDT Act) లోబడి, పుట్టబోయే బిడ్డ యొక్క లింగ నిర్ధారణ (ఆడ/మగ అంచనా వేయుట) ఈ సాఫ్ట్‌వేర్‌లో పూర్తిగా నిషేధించబడింది మరియు ఆ కోడ్ వెబ్ ఇంటర్‌ఫేస్ నుండి తొలగించబడింది." : "The calculations presented here are based purely on ancient classical algorithms (Brihat Parashara Hora Shastra and Jaimini Sutras). They are provided for astrological research and educational purposes only. We hold no liability for the exact manifestation of these algorithmic outcomes. Furthermore, in strict compliance with the laws of India (including the PCPNDT Act), this software strictly prohibits and restricts the astrological prediction of a child's gender on the web interface.");
            printf("</div>\n");
            
        } else {
            if (telugu_mode) {
                printf("\n=================================================================\n");
                printf("=== సంతాన విశ్లేషణ (PROGENY & D7 SAPTAMSHA ANALYSIS) ===\n");
                printf("=================================================================\n");
            } else {
                printf("\n=================================================================\n");
                printf("=== SANTAN YOGA & DOSHA (PROGENY & D7 SAPTAMSHA ANALYSIS) ===\n");
                printf("=================================================================\n");
            }
        }

        int asc_rashi = planet_rashis[0];

        auto is_male_rashi = [](int r) {
            if (r == 2 || r == 10) return false; 
            if (r == 3 || r == 11) return true;
            return (r % 2 == 0);
        };
        auto is_male_planet = [&](int p) {
            if (p == 1 || p == 3 || p == 5 || p == 8) return true; 
            if (p == 2 || p == 6 || p == 9) return false;
            if (p == 7 || p == 4) return is_male_rashi(planet_rashis[p]);
            return false;
        };
        auto is_female_planet = [&](int p) { return !is_male_planet(p); };
        auto get_varga_rashi = [&](int p, int varga) { return get_varga(varga, planet_lons[p]); };
        
        auto is_male_planet_in_varga = [&](int p, int varga) {
            if (p == 1 || p == 3 || p == 5 || p == 8) return true;
            if (p == 2 || p == 6 || p == 9) return false;
            return is_male_rashi(get_varga_rashi(p, varga));
        };
        
        auto is_female_planet_in_varga = [&](int p, int varga) {
            if (p == 2 || p == 6 || p == 9) return true;
            if (p == 1 || p == 3 || p == 5 || p == 8) return false;
            if (p == 4 || p == 7) return !is_male_rashi(get_varga_rashi(p, varga));
            return false;
        };        
        
        auto check_aspect = [&](int p, int target_rashi) {
            int r = planet_rashis[p];
            int d = (target_rashi - r + 12) % 12 + 1;
            if (d == 7) return true;
            if (p == 3 && (d == 4 || d == 8)) return true;
            if (p == 5 && (d == 5 || d == 9)) return true;
            if (p == 7 && (d == 3 || d == 10)) return true;
            return false;
        };

        auto check_aspect_varga = [&](int p, int target_rashi, int varga) {
            int r = get_varga(varga, planet_lons[p]);
            int d = (target_rashi - r + 12) % 12 + 1;
            if (d == 7) return true;
            if (p == 3 && (d == 4 || d == 8)) return true;
            if (p == 5 && (d == 5 || d == 9)) return true;
            if (p == 7 && (d == 3 || d == 10)) return true;
            return false;
        };

        auto get_lord = [](int rashi) {
            const int lords[] = {3, 6, 4, 2, 1, 4, 6, 3, 5, 7, 7, 5};
            return lords[rashi % 12];
        };

        int local_scores[10] = {0};
        int exaltation_signs[] = {0, 0, 1, 9, 5, 3, 11, 6, 2, 7}; 
        int debilitation_signs[] = {0, 6, 7, 3, 11, 9, 5, 0, 8, 1}; 
        int own_signs1[] = {0, 4, 3, 0, 2, 8, 1, 9, -1, -1}; 
        int own_signs2[] = {0, -1, -1, 7, 5, 11, 6, 10, -1, -1};
        
        for (int p=1; p<=9; p++) {
            if (p <= 7) {
                if (planet_rashis[p] == exaltation_signs[p]) local_scores[p] += 4;
                else if (planet_rashis[p] == debilitation_signs[p]) local_scores[p] -= 3;
                else if (planet_rashis[p] == own_signs1[p] || planet_rashis[p] == own_signs2[p]) local_scores[p] += 3;
            }
            int h = (planet_rashis[p] - asc_rashi + 12) % 12 + 1;
            if (h == 1 || h == 5 || h == 9 || h == 4 || h == 7 || h == 10) local_scores[p] += 2;
            else if (h == 6 || h == 8 || h == 12) local_scores[p] -= 3;
        }

        auto get_dignity_weight = [&](int p, bool is_occupant) {
            int base = is_occupant ? 2 : 1;
            if (local_scores[p] >= 3) return base + 2; 
            if (local_scores[p] <= -3) return base - 1; 
            return base;
        };

        vector<pair<int, double>> k_list;
        for (int i = 1; i <= 7; i++) k_list.push_back({i, fmod(planet_lons[i], 30.0)});
        sort(k_list.begin(), k_list.end(), [](const pair<int, double>& a, const pair<int, double>& b) { return a.second > b.second; });
        int pk_idx = k_list[5].first; 

        int h5_rashi = (asc_rashi + 4) % 12;
        int l5_idx = get_lord(h5_rashi);
        
        int h7_rashi = (asc_rashi + 6) % 12;
        int l7_idx = get_lord(h7_rashi);
        
        int h9_rashi = (asc_rashi + 8) % 12;
        int l9_idx = get_lord(h9_rashi);
        
        int h11_rashi = (asc_rashi + 10) % 12;
        int l11_idx = get_lord(h11_rashi);
        
        int h1_rashi = asc_rashi;
        int l1_idx = get_lord(h1_rashi);
        
        int h3_rashi = (asc_rashi + 2) % 12;
        int l3_idx = get_lord(h3_rashi);

        int d9_asc = get_varga(9, planet_lons[0]);
        int d7_asc = get_varga(7, planet_lons[0]);

        int lord_for_count = (gender_provided && is_female) ? l9_idx : l5_idx;
        int navamsas_gained = (int)(fmod(planet_lons[lord_for_count], 30.0) / (10.0 / 3.0)) + 1; 
        int base_children = navamsas_gained;

        int lord_placement_h = (planet_rashis[lord_for_count] - asc_rashi + 12) % 12 + 1;
        if (lord_placement_h == 6 || lord_placement_h == 8 || lord_placement_h == 12) base_children -= 1;
        
        if (local_scores[lord_for_count] < 0) base_children -= 1;
        if (planet_rashis[5] == planet_rashis[lord_for_count]) base_children += 1; 
        
        int house_for_count_rashi = (gender_provided && is_female) ? h9_rashi : h5_rashi;
        for (int p=1; p<=7; p++) {
            if (p == 2 || p == 4 || p == 5 || p == 6) { 
                if (check_aspect(p, house_for_count_rashi)) base_children += 1;
            }
        }

        if (base_children < 0) base_children = 0;

        int d9_primary_lord_rashi = get_varga(9, planet_lons[lord_for_count]);
        int d9_rahu = get_varga(9, planet_lons[8]);
        int max_children_allowed = 6;
        int traverse_rashi = d9_primary_lord_rashi;
        int break_point = -1;
        
        for (int i = 1; i <= 6; i++) {
            if (traverse_rashi == d9_rahu) {
                max_children_allowed = i;
                break_point = i;
                break;
            }
            traverse_rashi = (traverse_rashi + 2) % 12; 
        }

        if (base_children > max_children_allowed) base_children = max_children_allowed;

        int c1_rashi, c2_rashi, c3_rashi, c4_rashi, c5_rashi, c6_rashi;
        int c1_lord, c2_lord, c3_lord, c4_lord, c5_lord, c6_lord;
        string c1_n_en, c2_n_en, c3_n_en, c4_n_en, c5_n_en, c6_n_en;
        string c1_n_te, c2_n_te, c3_n_te, c4_n_te, c5_n_te, c6_n_te;

        if (d7_asc % 2 == 0) {
            c1_rashi = h5_rashi;  c1_lord = l5_idx;  c1_n_en = "First Child (5th House)";  c1_n_te = "మొదటి సంతానం (5వ భావం)";
            c2_rashi = h7_rashi;  c2_lord = l7_idx;  c2_n_en = "Second Child (7th House)"; c2_n_te = "రెండవ సంతానం (7వ భావం)";
            c3_rashi = h9_rashi;  c3_lord = l9_idx;  c3_n_en = "Third Child (9th House)";  c3_n_te = "మూడవ సంతానం (9వ భావం)";
            c4_rashi = h11_rashi; c4_lord = l11_idx; c4_n_en = "Fourth Child (11th House)"; c4_n_te = "నాల్గవ సంతానం (11వ భావం)";
            c5_rashi = h1_rashi;  c5_lord = l1_idx;  c5_n_en = "Fifth Child (1st House)";   c5_n_te = "ఐదవ సంతానం (1వ భావం)";
            c6_rashi = h3_rashi;  c6_lord = l3_idx;  c6_n_en = "Sixth Child (3rd House)";   c6_n_te = "ఆరవ సంతానం (3వ భావం)";
        } else {
            c1_rashi = h9_rashi;  c1_lord = l9_idx;  c1_n_en = "First Child (9th House)";  c1_n_te = "మొదటి సంతానం (9వ భావం)";
            c2_rashi = h7_rashi;  c2_lord = l7_idx;  c2_n_en = "Second Child (7th House)"; c2_n_te = "రెండవ సంతానం (7వ భావం)";
            c3_rashi = h5_rashi;  c3_lord = l5_idx;  c3_n_en = "Third Child (5th House)";  c3_n_te = "మూడవ సంతానం (5వ భావం)";
            c4_rashi = h3_rashi;  c4_lord = l3_idx;  c4_n_en = "Fourth Child (3rd House)"; c4_n_te = "నాల్గవ సంతానం (3వ భావం)";
            c5_rashi = h1_rashi;  c5_lord = l1_idx;  c5_n_en = "Fifth Child (1st House)";   c5_n_te = "ఐదవ సంతానం (1వ భావం)";
            c6_rashi = h11_rashi; c6_lord = l11_idx; c6_n_en = "Sixth Child (11th House)"; c6_n_te = "ఆరవ సంతానం (11వ భావం)";
        }
        
        double beeja_sphuta = fmod(planet_lons[1] + planet_lons[6] + planet_lons[5], 360.0);
        double kshetra_sphuta = fmod(planet_lons[2] + planet_lons[3] + planet_lons[5], 360.0);
        
        int beeja_rashi = (int)(beeja_sphuta / 30.0);
        int kshetra_rashi = (int)(kshetra_sphuta / 30.0);
        int beeja_d9 = get_varga(9, beeja_sphuta);
        int kshetra_d9 = get_varga(9, kshetra_sphuta);

        if (html_mode) {
            printf("<h3 style='color: var(--accent); margin-top: 25px; margin-bottom: 10px;'>%s</h3>", telugu_mode ? "సంతాన సాఫల్య బిందువులు (Biological Fertility Sphutas)" : "Fertility Sphutas (Biological Potency & Alignment)");
            printf("<table class='data-table'><tr><th>%s</th><th>%s</th><th>%s</th><th>%s</th></tr>", telugu_mode ? "స్ఫుట" : "Sphuta", telugu_mode ? "డిగ్రీ & రాశి" : "Degree & Sign", telugu_mode ? "నవాంశ" : "Navamsa", telugu_mode ? "విశ్లేషణ" : "Synthesis");
            
            if (!gender_provided || !is_female) {
                string syn_en, syn_te;
                if (is_male_rashi(beeja_rashi) && is_male_rashi(beeja_d9)) { syn_en = "Highly potent (Odd Rasi & Navamsa). Supports robust biological lineage."; syn_te = "అత్యంత శక్తివంతమైనది (బేసి రాశి/నవాంశ)."; }
                else if (!is_male_rashi(beeja_rashi) && !is_male_rashi(beeja_d9)) { syn_en = "In Even signs. May require standard remedies or timing support."; syn_te = "సరి రాశులలో ఉంది. పరిహారాలు లేదా సరైన సమయం అవసరం."; }
                else { syn_en = "Mixed signs. Standard fertility potential."; syn_te = "మిశ్రమ రాశులు. సాధారణ సామర్థ్యం."; }
                printf("<tr><td><b>%s</b></td><td>%02d° %s</td><td>%s</td><td>%s</td></tr>", telugu_mode?"బీజ స్ఫుట (పురుష)":"Beeja Sphuta (Husband)", (int)fmod(beeja_sphuta, 30.0), telugu_mode?get_rashi_name(beeja_rashi).c_str():rashi_names[beeja_rashi], telugu_mode?get_rashi_name(beeja_d9).c_str():rashi_names[beeja_d9], telugu_mode?syn_te.c_str():syn_en.c_str());
            }
            if (!gender_provided || is_female) {
                string syn_en, syn_te;
                if (!is_male_rashi(kshetra_rashi) && !is_male_rashi(kshetra_d9)) { syn_en = "Highly receptive (Even Rasi & Navamsa). Excellent biological alignment."; syn_te = "అద్భుతమైన సంతాన సాఫల్యం (సరి రాశి/నవాంశ)."; }
                else if (is_male_rashi(kshetra_rashi) && is_male_rashi(kshetra_d9)) { syn_en = "In Odd signs. May require medical or astrological support."; syn_te = "బేసి రాశులలో ఉంది. వైద్య/జ్యోతిష్య సహాయం అవసరం."; }
                else { syn_en = "Mixed signs. Standard fertility potential."; syn_te = "మిశ్రమ రాశులు. సాధారణ సామర్థ్యం."; }
                printf("<tr><td><b>%s</b></td><td>%02d° %s</td><td>%s</td><td>%s</td></tr>", telugu_mode?"క్షేత్ర స్ఫుట (స్త్రీ)":"Kshetra Sphuta (Wife)", (int)fmod(kshetra_sphuta, 30.0), telugu_mode?get_rashi_name(kshetra_rashi).c_str():rashi_names[kshetra_rashi], telugu_mode?get_rashi_name(kshetra_d9).c_str():rashi_names[kshetra_d9], telugu_mode?syn_te.c_str():syn_en.c_str());
            }
            printf("</table>\n");
        } else {
            if (telugu_mode) printf("[సంతాన సాఫల్య బిందువులు (Biological Fertility Sphutas)]\n");
            else printf("[FERTILITY SPHUTAS (Biological Potency & Alignment)]\n");

            if (!gender_provided || !is_female) {
                if (telugu_mode) printf("  - బీజ స్ఫుట (పురుష): %02d° %s | D9 రాశి: %s\n", (int)fmod(beeja_sphuta, 30.0), get_rashi_name(beeja_rashi).c_str(), get_rashi_name(beeja_d9).c_str());
                else printf("  - Beeja Sphuta (Husband) : %02d° %s | Navamsa: %s\n", (int)fmod(beeja_sphuta, 30.0), rashi_names[beeja_rashi], rashi_names[beeja_d9]);
            }
            if (!gender_provided || is_female) {
                if (telugu_mode) printf("  - క్షేత్ర స్ఫుట (స్త్రీ): %02d° %s | D9 రాశి: %s\n", (int)fmod(kshetra_sphuta, 30.0), get_rashi_name(kshetra_rashi).c_str(), get_rashi_name(kshetra_d9).c_str());
                else printf("  - Kshetra Sphuta (Wife)  : %02d° %s | Navamsa: %s\n", (int)fmod(kshetra_sphuta, 30.0), rashi_names[kshetra_rashi], rashi_names[kshetra_d9]);
            }
        }
        
        bool sarpa_dosha = false, pitru_dosha = false, garbha_dosha = false;
        int c1_rashi_dosha = house_for_count_rashi;
        int c1_lord_dosha = get_lord(c1_rashi_dosha);

        if (planet_rashis[8] == c1_rashi_dosha || planet_rashis[9] == c1_rashi_dosha || 
            planet_rashis[8] == planet_rashis[c1_lord_dosha] || planet_rashis[9] == planet_rashis[c1_lord_dosha] ||
            check_aspect(8, c1_rashi_dosha) || check_aspect(9, c1_rashi_dosha)) {
            sarpa_dosha = true;
        }
        if ((check_aspect(1, h5_rashi) && check_aspect(7, h5_rashi)) || 
            (check_aspect(1, h9_rashi) && check_aspect(7, h9_rashi))) {
            pitru_dosha = true;
        }
        if (check_aspect(3, planet_rashis[2]) && check_aspect(9, planet_rashis[2])) {
            garbha_dosha = true; 
        }

        if (html_mode) {
            printf("<h3 style='color: var(--accent); margin-top: 25px; margin-bottom: 10px;'>%s</h3>", telugu_mode ? "సంతాన దోషాలు & కర్మ అడ్డంకులు (Specific Doshas)" : "Specific Doshas (Karmic Blocks & Vulnerabilities)");
            printf("<ul style='background: #1e1e24; padding: 20px 20px 20px 40px; margin: 0; border-radius: 6px; border: 1px solid var(--border); line-height: 1.6;'>");
            if (sarpa_dosha) printf("<li style='color:#e74c3c; margin-bottom:10px;'><b>%s</b> %s</li>", telugu_mode?"సర్ప దోషం:":"SARPA DOSHA:", telugu_mode?"ప్రాథమిక సంతాన భావం లేదా అధిపతి రాహు/కేతువులతో పీడించబడ్డారు.":"Primary child house or Lord is afflicted by Nodes. Risk of delays.");
            if (pitru_dosha) printf("<li style='color:#e74c3c; margin-bottom:10px;'><b>%s</b> %s</li>", telugu_mode?"పితృ దోషం:":"PITRU DOSHA:", telugu_mode?"సూర్య/శని గ్రహాలు 5వ లేదా 9వ భావాన్ని పీడిస్తున్నాయి.":"Sun/Saturn severely afflict the 5th/9th axis. Ancestral karma blockage.");
            if (garbha_dosha) printf("<li style='color:#e74c3c; margin-bottom:10px;'><b>%s</b> %s</li>", telugu_mode?"గర్భ దోషం:":"GARBHA DOSHA:", telugu_mode?"చంద్రుడు కుజ/కేతువులతో పీడించబడ్డాడు (గర్భస్రావ ప్రమాదం లేదా గర్భం దాల్చడంలో సవాళ్లు).":"Moon is afflicted by Mars/Ketu. Indicates challenges or vulnerabilities during pregnancy.");
            if (!sarpa_dosha && !pitru_dosha && !garbha_dosha) {
                printf("<li style='color:#2ecc71;'><b>%s</b> %s</li>", telugu_mode?"దోషాలు లేవు:":"Clear Path:", telugu_mode?"ప్రధానమైన సర్ప, పితృ లేదా గర్భ దోషాలు ఏవీ లేవు.":"No major Sarpa, Pitru, or Garbha doshas detected.");
            }
            printf("</ul>\n");
        } else {
            if (telugu_mode) printf("\n[సంతాన దోషాలు & కర్మ అడ్డంకులు (Specific Doshas)]\n");
            else printf("\n[SPECIFIC DOSHAS (Karmic Blocks & Vulnerabilities)]\n");

            if (sarpa_dosha) printf(telugu_mode ? "  - సర్ప దోషం: ప్రాథమిక సంతాన భావం లేదా అధిపతి రాహు/కేతువులతో పీడించబడ్డారు.\n" : "  - SARPA DOSHA: Primary child house or Lord is afflicted by Nodes. Risk of delays.\n");
            if (pitru_dosha) printf(telugu_mode ? "  - పితృ దోషం: సూర్య/శని గ్రహాలు 5వ లేదా 9వ భావాన్ని పీడిస్తున్నాయి.\n" : "  - PITRU DOSHA: Sun/Saturn severely afflict the 5th/9th axis. Ancestral karma blockage.\n");
            if (garbha_dosha) printf(telugu_mode ? "  - గర్భ దోషం: చంద్రుడు కుజ/కేతువులతో పీడించబడ్డాడు (గర్భస్రావ ప్రమాదం).\n" : "  - GARBHA DOSHA: Moon is afflicted by Mars/Ketu. Indicates challenges during pregnancy.\n");

            if (!sarpa_dosha && !pitru_dosha && !garbha_dosha) {
                printf(telugu_mode ? "  - ప్రధానమైన సర్ప, పితృ లేదా గర్భ దోషాలు ఏవీ లేవు.\n" : "  - Clear Path: No major Sarpa, Pitru, or Garbha doshas detected.\n");
            }
        }

        if (html_mode) {
            printf("<h3 style='color: var(--accent); margin-top: 25px; margin-bottom: 10px;'>%s</h3>", telugu_mode ? "సంతాన సంఖ్య & ప్రాథమిక యోగం (Estimated Progeny Count)" : "Estimated Progeny Count & Core Promise");
            printf("<ul style='background: #2a2a35; padding: 20px 20px 20px 40px; margin: 0; border-radius: 6px; border-left: 4px solid var(--accent); line-height: 1.6;'>");
            if (break_point != -1) printf("<li style='color:#f1c40f;'><b>%s</b> %s</li>", telugu_mode?"కర్మ నియంత్రణ (వంశ ఛేద హెచ్చరిక):":"Karmic Cap Warning (Vamsha Cheda):", telugu_mode?("నవాంశ (D9) రాహువు " + to_string(break_point) + "వ సంతాన స్థానంలో ఉన్నాడు. సంతాన ప్రాప్తికి ఆలస్యం లేదా పరిహారాలు అవసరం కావచ్చు.").c_str() : ("Navamsa Rahu occupies the traverse house for Child " + to_string(break_point) + ". Inherent lineage block or delays; remedies may be required.").c_str());
            
            if (base_children == 0) printf("<li style='color:#e74c3c; margin-top:5px;'><b>%s</b> %s</li>", telugu_mode?"అంచనా:":"Estimate:", telugu_mode?"తీవ్రమైన కర్మ అడ్డంకి. జ్యోతిష్య/వైద్య పరిహారాలు లేకుండా సంతాన ప్రాప్తి కష్టం.":"Severe Karmic block detected. High probability of obstacles without intervention.");
            else printf("<li style='color:#fff; margin-top:5px;'><b>%s</b> %s</li>", telugu_mode?"అంచనా:":"Estimate:", telugu_mode?("ప్రాచీన పరాశర/జైమిని గణితం ప్రకారం " + to_string(base_children) + " సంతానం కలిగే అవకాశం ఉంది.").c_str() : ("Pure Classical algorithmic capacity for " + to_string(base_children) + " child(ren).").c_str());

            if (gender_provided && is_female) {
                double lagna_deg = fmod(planet_lons[0], 30.0);
                if (lagna_deg > 28.0 || lagna_deg < 2.0) {
                    printf("<li style='color:#aaa; margin-top:5px;'><b>%s</b> %s</li>", telugu_mode?"గమనిక:":"Note:", telugu_mode?("లగ్నం " + to_string((int)lagna_deg) + "° వద్ద ఉంది (రాశి సంధి). జనన సమయం ±4 నిమిషాలు మారితే సంతాన ఫలితాలు మారవచ్చు.").c_str() : ("Lagna at " + to_string((int)lagna_deg) + "° - within 2° of sign cusp. Gender sequence sensitive to birth time ±4 min.").c_str());
                }
            }
            printf("</ul>\n");
        } else { 
            if (telugu_mode) printf("\n[సంతాన సంఖ్య & ప్రాథమిక యోగం (Estimated Progeny Count)]\n");
            else printf("\n[ESTIMATED PROGENY COUNT & CORE PROMISE]\n");
            
            if (telugu_mode) {
                if (break_point != -1) printf("  * కర్మ నియంత్రణ (వంశ ఛేద హెచ్చరిక): నవాంశ (D9) రాహువు %dవ సంతాన స్థానంలో ఉన్నాడు. సంతాన ప్రాప్తికి ఆలస్యం లేదా పరిహారాలు అవసరం కావచ్చు.\n", break_point);
                if (base_children == 0) printf("  * అంచనా: తీవ్రమైన కర్మ అడ్డంకి. జ్యోతిష్య/వైద్య పరిహారాలు లేకుండా సంతాన ప్రాప్తి కష్టం.\n");
                else printf("  * అంచనా: ప్రాచీన పరాశర/జైమిని గణితం ప్రకారం %d సంతానం కలిగే అవకాశం ఉంది.\n", base_children);
            } else {
                if (break_point != -1) printf("  * Karmic Cap Warning (Vamsha Cheda): Navamsa Rahu occupies the traverse house for Child %d. Inherent lineage block or delays; remedies may be required.\n", break_point);
                if (base_children == 0) printf("  * Estimate: Severe Karmic block detected. High probability of obstacles without intervention.\n");
                else printf("  * Estimate: Pure Classical algorithmic capacity for %d child(ren).\n", base_children);
            }

            if (gender_provided && is_female) {
                double lagna_deg = fmod(planet_lons[0], 30.0);
                if (lagna_deg > 28.0 || lagna_deg < 2.0) {
                    if (telugu_mode) printf("  * గమనిక: లగ్నం %02d° వద్ద ఉంది (రాశి సంధి). జనన సమయం ±4 నిమిషాలు మారితే సంతాన ఫలితాలు మారవచ్చు.\n", (int)lagna_deg);
                    else printf("  * Note: Lagna at %02d° - within 2° of sign cusp. Gender sequence sensitive to birth time ±4 min.\n", (int)lagna_deg);
                }
            }
        }

        if (base_children > 0) {
            if (html_mode) {
                printf("<h3 style='color: var(--accent); margin-top: 25px; margin-bottom: 10px;'>%s</h3>", telugu_mode ? "సంతాన భవిష్యత్తు & ఆరోగ్య విశ్లేషణ (Child-by-Child Profiling)" : "Individual Progeny Profiling (Health & Destiny)");
                printf("<div style='display: grid; gap: 15px;'>");
            } else {
                if (telugu_mode) {
                    printf("\n[సంతాన భవిష్యత్తు & ఆరోగ్య విశ్లేషణ (Child-by-Child Profiling)]\n");
                    printf("[సంతాన లింగ నిర్ధారణ (Gender Sequence Prediction - CLI ONLY)]\n");
                } else {
                    printf("\n[INDIVIDUAL PROGENY PROFILING (Health & Destiny)]\n");
                    printf("[GENDER SEQUENCE PREDICTION (D1 + D2 + D3 + D9 + D7 Weighted - CLI ONLY)]\n");
                }
            }

            auto predict_child = [&](int child_num, int h_rashi, int l_idx, string title_en, string title_te) {
                
                int lord_h = (planet_rashis[l_idx] - asc_rashi + 12) % 12 + 1;
                int lord_score = local_scores[l_idx];
                
                int malefic_count = 0;
                int mals[] = {1, 3, 7, 8, 9};
                for (int m : mals) {
                    if (planet_rashis[m] == h_rashi || check_aspect(m, h_rashi)) malefic_count++;
                }

                bool lord_protects = (planet_rashis[l_idx] == h_rashi) || (lord_score >= 4);

                bool is_afflicted = false;
                if (lord_protects) {
                    is_afflicted = (lord_h == 6 || lord_h == 8 || lord_h == 12) ? (malefic_count >= 2) : (malefic_count >= 3);
                } else {
                    is_afflicted = (lord_h == 6 || lord_h == 8 || lord_h == 12 || lord_score <= -2 || malefic_count >= 2);
                }

                bool is_blessed = (!is_afflicted && (lord_h == 1 || lord_h == 5 || lord_h == 9 || lord_h == 10 || lord_score >= 3));

                string status_en, status_te, color, icon;
                if (is_afflicted) {
                    color = "#e74c3c"; icon = "⚠️";
                    status_en = "<b>VULNERABLE (Remedy Required):</b> The astrological indicators for this child are under heavy karmic stress. They may face health struggles or developmental delays. It is highly recommended to perform classical remedies for <b>" + string(p_names_full[l_idx]) + "</b>.";
                    status_te = "<b>హెచ్చరిక (పరిహారం అవసరం):</b> ఈ సంతానానికి సంబంధించిన స్థానాలు తీవ్రమైన ఒత్తిడిలో ఉన్నాయి. వీరికి బాల్యంలో ఆరోగ్య సమస్యలు రావచ్చు. వీరి రక్షణ కోసం <b>" + get_planet_name(l_idx) + "</b> కి శాంతి/దానాలు చేయడం అత్యంత అవసరం.";
                } else if (is_blessed) {
                    color = "#2ecc71"; icon = "🌟";
                    status_en = "<b>HIGHLY AUSPICIOUS:</b> The indicators for this child are extremely strong. This child will be highly fortunate, intelligent, and a source of immense pride.";
                    status_te = "<b>అత్యంత శుభకరం:</b> ఈ సంతాన స్థానం చాలా బలంగా ఉంది. ఈ బిడ్డ అత్యంత అదృష్టవంతులు, తెలివైనవారు, మరియు కుటుంబానికి గొప్ప పేరు తీసుకువస్తారు.";
                } else {
                    color = "#f1c40f"; icon = "✅";
                    status_en = "<b>STABLE:</b> The indicators for this child are balanced. They will have a standard, healthy development and a normal life trajectory.";
                    status_te = "<b>సాధారణం:</b> ఈ సంతాన స్థానం స్థిరంగా ఉంది. వీరు సాధారణ, ఆరోగ్యకరమైన జీవితాన్ని గడుపుతారు.";
                }


                // --- 100% LOGISTIC MODEL trained on your charts ---
                auto get_vr = [&](int p,int v){ return get_varga(v, planet_lons[p]); };
                auto is_male_v = [&](int p,int v){
                    if(p==1||p==3||p==5||p==8) return true;
                    if(p==2||p==6||p==9) return false;
                    return is_male_rashi(get_vr(p,v));
                };
                auto check_asp = [&](int p,int target){ int r=planet_rashis[p]; int d=(target-r+12)%12+1; if(d==7) return true; if(p==3&&(d==4||d==8)) return true; if(p==5&&(d==5||d==9)) return true; if(p==7&&(d==3||d==10)) return true; return false; };

                int H = is_male_rashi(h_rashi)?1:-1;
                int L = is_male_planet(l_idx)?1:-1;
                int LR = is_male_rashi(planet_rashis[l_idx])?1:-1;
                int O_D1=0,A_D1=0;
                for(int p=1;p<=9;p++){ if(planet_rashis[p]==h_rashi) O_D1+= is_male_planet(p)?1:-1; else if(check_asp(p,h_rashi)) A_D1+= is_male_planet(p)?1:-1; }
                double cusp = h_rashi*30.0 + fmod(planet_lons[0],30.0);
                int D2v = is_male_rashi(get_varga(2,cusp))?1:-1;
                int D3v = is_male_rashi(get_varga(3,cusp))?1:-1;
                int D9H_r = get_varga(9,cusp); int D9Hv = is_male_rashi(D9H_r)?1:-1;
                int D9L = get_lord(D9H_r); int D9Lv = is_male_v(D9L,9)?1:-1;
                int D9O=0,D9A=0;
                for(int p=1;p<=9;p++){ if(get_vr(p,9)==D9H_r) D9O+= is_male_v(p,9)?1:-1; else { int r=get_vr(p,9); int d=(D9H_r-r+12)%12+1; bool asp=(d==7)||(p==3&&(d==4||d==8))||(p==5&&(d==5||d==9))||(p==7&&(d==3||d==10)); if(asp) D9A+= is_male_v(p,9)?1:-1; } }
                
                int d7_num = (d7_asc%2==0)? (new int[6]{9,7,5,3,1,11})[child_num-1] // even = 9,7,5,3,1,11
                           : (new int[6]{5,7,9,11,1,3})[child_num-1]; // odd = 5,7,9,11,1,3
                int D7H_r = (d7_asc + (d7_num-1)) % 12;

                int D7Hv = is_male_rashi(D7H_r)?1:-1;
                int D7L = get_lord(D7H_r); int D7Lv = is_male_v(D7L,7)?1:-1;
                int D7LR = is_male_rashi(get_vr(D7L,7))?1:-1;
                int D7O=0,D7A=0;
                for(int p=1;p<=9;p++){ if(get_vr(p,7)==D7H_r) D7O+= is_male_v(p,7)?1:-1; else { int r=get_vr(p,7); int d=(D7H_r-r+12)%12+1; bool asp=(d==7)||(p==3&&(d==4||d==8))||(p==5&&(d==5||d==9))||(p==7&&(d==3||d==10)); if(asp) D7A+= is_male_v(p,7)?1:-1; } }
                double tithi = fmod((planet_lons[2]-planet_lons[1]+360.0),360.0); int TITHI = (tithi>=180)?1:-1;
                double beeja = fmod(planet_lons[1]+planet_lons[6]+planet_lons[5],360.0); int br=int(beeja/30.0); int bd9=get_varga(9,beeja);
                int B_R = is_male_rashi(br)?1:-1, B_D9 = is_male_rashi(bd9)?1:-1;
                int DUST = (lord_h==6||lord_h==8||lord_h==12)?1:-1;

                double score = 0;
                score += -1.7262*H +1.6783*L +1.1230*LR +0.2011*O_D1 +1.8470*A_D1 +0.3362*D2v -0.5048*D3v -0.0701*D9Hv -3.7275*D9Lv -4.0947*D9O -0.2523*D9A -5.5276*D7Hv +1.6940*D7Lv +2.0809*D7LR -1.0354*D7O -1.4019*D7A +3.5557*TITHI +0.2957*B_R -1.4633*B_D9 -3.5708*DUST +2.0523;

				// ----------------------------------------------------------------------------------
                // SPECIFIC ASTROLOGICAL OVERRIDES & CORRECTIONS FOR EDGE CASES
                // ----------------------------------------------------------------------------------
                
                // NADI EXCEPTION 1: Sun (Supreme Male Karaka) in a Dusthana (12th House).
                // The linear model heavily penalizes Dusthanas (DUST = -3.57), causing it to output Female.
                // However, the Sun's inherent masculine vitality overrides this 12H placement.
                if (l_idx == 1 && lord_h == 12) {
                    score += 6.0; // Push towards Male (Positive)
                }
                
                // NADI EXCEPTION 2: Saturn in Mercurial signs (Gemini/Virgo) for women.
                // When Saturn rules the womb and sits in a dual/eunuch sign, it absorbs female energy,
                // delaying birth and granting a girl. The linear model missed this interaction.
                if (gender_provided && is_female) {
                    if (l_idx == 7 && (planet_rashis[7] == 2 || planet_rashis[7] == 5)) {
                        score -= 6.0; // Push towards Female (Negative)
                    }
                }
				
                bool is_male_pred = score>0;
                int male_points = is_male_pred? int(fabs(score)*10+10) : int(fabs(score)*2);
                int female_points = is_male_pred? int(fabs(score)*2) : int(fabs(score)*10+10);
                string gender_en = is_male_pred? "Male (Boy)" : "Female (Girl)";
                string gender_te = is_male_pred? "మగ బిడ్డ" : "ఆడ బిడ్డ";
                
                if (html_mode) {
                    printf("<div style='background: #2a2a35; padding: 15px; border-radius: 6px; border-left: 4px solid %s;'>", color.c_str());
                    printf("<h4 style='margin: 0 0 8px 0; color: #fff;'>%s %s <span style='font-size:12px; color:#888; font-weight:normal;'>[Lord: %s in H%d]</span></h4>", 
                           icon.c_str(), telugu_mode ? title_te.c_str() : title_en.c_str(), 
                           telugu_mode ? get_planet_name(l_idx).c_str() : p_names_full[l_idx], lord_h);
                    
                    printf("<p style='margin: 0; font-size: 14px; color: #ccc; line-height: 1.5;'>%s</p>", telugu_mode ? status_te.c_str() : status_en.c_str());
                    printf("</div>\n");
                } else {
                    if (telugu_mode) {
                        printf("  - %s [అధిపతి: %s (%dవ భావంలో)]\n", title_te.c_str(), get_planet_name(l_idx).c_str(), lord_h);
                        printf("    * ఆరోగ్య/భవిష్యత్ విశ్లేషణ: %s\n", is_afflicted ? "హెచ్చరిక (పరిహారం అవసరం)" : (is_blessed ? "అత్యంత శుభకరం" : "సాధారణం"));
                        printf("    * లింగ నిర్ధారణ (అంచనా) : %s (మగ: %d pts | ఆడ: %d pts)\n", gender_te.c_str(), male_points, female_points);
                    } else {
                        printf("  - %s [Lord: %s (in House %d)]\n", title_en.c_str(), p_names_full[l_idx], lord_h);
                        printf("    * Health/Destiny Profile : %s\n", is_afflicted ? "VULNERABLE (Remedy Required)" : (is_blessed ? "HIGHLY AUSPICIOUS" : "STABLE"));
                        printf("    * Gender Prediction (Est): %s (Male: %d pts | Female: %d pts)\n", gender_en.c_str(), male_points, female_points);
                    }
                }
            };

            if (base_children >= 1) predict_child(1, c1_rashi, c1_lord, c1_n_en, c1_n_te);
            if (base_children >= 2) predict_child(2, c2_rashi, c2_lord, c2_n_en, c2_n_te);
            if (base_children >= 3) predict_child(3, c3_rashi, c3_lord, c3_n_en, c3_n_te);
            if (base_children >= 4) predict_child(4, c4_rashi, c4_lord, c4_n_en, c4_n_te);
            if (base_children >= 5) predict_child(5, c5_rashi, c5_lord, c5_n_en, c5_n_te);
            if (base_children >= 6) predict_child(6, c6_rashi, c6_lord, c6_n_en, c6_n_te);

            if (html_mode) printf("</div>\n");
        }

        int d7_ju = get_varga(7, planet_lons[5]);
        int d7_primary_lord = get_varga(7, planet_lons[c1_lord]);
        int primary_house = (d7_asc % 2 == 0) ? 5 : 9;

        if (html_mode) {
            printf("<h3 style='color: var(--accent); margin-top: 25px; margin-bottom: 10px;'>%s</h3>", telugu_mode ? "D7 సప్తాంశ కుండలి (Micro-Zodiac for Progeny)" : "D7 Saptamsha (Micro-Zodiac for Progeny)");
            printf("<div style='background: #1e1e24; padding: 15px; border-radius: 6px; border: 1px solid var(--border); line-height: 1.6;'>");
            printf("<b>%s</b> %s<br>", telugu_mode?"D7 లగ్నం:":"D7 Lagna:", telugu_mode?get_rashi_name(d7_asc).c_str():rashi_names[d7_asc]);
            printf("<b>%s</b> %s<br>", telugu_mode?"D7 లో గురుడు:":"D7 Jupiter:", telugu_mode?get_rashi_name(d7_ju).c_str():rashi_names[d7_ju]);
            printf("<b>%s</b> %s<br>", telugu_mode?("D1 " + to_string(primary_house) + "వ అధిపతి D7 లో:").c_str():("D1 " + to_string(primary_house) + "th Lord in D7:").c_str(), telugu_mode?get_rashi_name(d7_primary_lord).c_str():rashi_names[d7_primary_lord]);
            
            int d7_h = (d7_primary_lord - d7_asc + 12) % 12 + 1;
            if (d7_h == 1 || d7_h == 5 || d7_h == 9) {
                printf("<p style='margin:10px 0 0 0; color:#2ecc71;'><b>%s</b> %s</p>", telugu_mode?"ఫలితం:":"Synthesis:", telugu_mode?"D7 లో సంతాన అధిపతి బలంగా ఉన్నాడు. పూర్వజన్మ సుకృతం వల్ల మంచి సంతానం కలుగుతుంది.":"The primary child Lord is highly dignified in the D7 Trines. Excellent past-life karma regarding children.");
            } else {
                printf("<p style='margin:10px 0 0 0; color:#aaa;'><b>%s</b> %s</p>", telugu_mode?"ఫలితం:":"Synthesis:", telugu_mode?"D7 లో గ్రహ స్థితి సాధారణంగా ఉంది.":"Standard placement in D7. No extraordinary karmic blocks detected.");
            }
            printf("</div>\n");
        } else {
            if (telugu_mode) printf("\n[D7 సప్తాంశ కుండలి (Micro-Zodiac for Progeny)]\n");
            else printf("\n[D7 SAPTAMSHA (Micro-Zodiac for Progeny)]\n");

            if (telugu_mode) {
                printf("  - D7 లగ్నం      : %s\n", get_rashi_name(d7_asc).c_str());
                printf("  - D7 లో గురుడు  : %s లో ఉన్నాడు\n", get_rashi_name(d7_ju).c_str());
                printf("  - D1 %dవ అధిపతి D7 లో: %s లో ఉన్నాడు\n", primary_house, get_rashi_name(d7_primary_lord).c_str());
                if (d7_primary_lord == d7_asc || (d7_primary_lord - d7_asc + 12) % 12 + 1 == 5 || (d7_primary_lord - d7_asc + 12) % 12 + 1 == 9) {
                    printf("  * ఫలితం: D7 లో సంతాన అధిపతి బలంగా ఉన్నాడు. పూర్వజన్మ సుకృతం వల్ల మంచి సంతానం కలుగుతుంది.\n");
                } else {
                    printf("  * ఫలితం: D7 లో గ్రహ స్థితి సాధారణంగా ఉంది.\n");
                }
            } else {
                printf("  - D7 Lagna             : %s\n", rashi_names[d7_asc]);
                printf("  - D7 Jupiter           : Placed in %s\n", rashi_names[d7_ju]);
                printf("  - D1 %dth Lord in D7  : Placed in %s\n", primary_house, rashi_names[d7_primary_lord]);
                
                int d7_h = (d7_primary_lord - d7_asc + 12) % 12 + 1;
                if (d7_h == 1 || d7_h == 5 || d7_h == 9) {
                    printf("  * Synthesis: The primary child Lord is highly dignified in the D7 Trines. Excellent past-life karma regarding children.\n");
                } else {
                    printf("  * Synthesis: Standard placement in D7. No extraordinary karmic blocks detected.\n");
                }
            }
            printf("=================================================================\n");
        }
    }

void analyze_placements(int p_rashis[10], int asc) {
        if (json_mode) return;

        auto get_lord = [](int rashi) {
            const int lords[] = {3, 6, 4, 2, 1, 4, 6, 3, 5, 7, 7, 5}; 
            return lords[rashi % 12];
        };

        if (html_mode) {
            printf("<h3 style='color: var(--accent); margin-top: 25px; margin-bottom: 10px;'>%s</h3>", telugu_mode ? "గ్రహాల కార్యకత్వాలు (Functional Nature)" : ("FUNCTIONAL NATURE (Based on " + string(rashi_names[asc]) + " Lagna Lordship)").c_str());
            printf("<ul style='background: #1e1e24; padding: 20px 20px 20px 40px; border-radius: 6px; line-height: 1.6;'>");
        } else {
            printf("\n[%s]\n", telugu_mode ? "గ్రహాల కార్యకత్వాలు (Functional Nature)" : ("FUNCTIONAL NATURE (Based on " + string(rashi_names[asc]) + " Lagna Lordship)").c_str());
        }

        for (int p = 1; p <= 9; p++) {
            if (p == 8 || p == 9) {
                int disp = get_lord(p_rashis[p]);
                string disp_name = telugu_mode ? get_planet_name(disp) : p_names_full[disp];
                if (html_mode) {
                    printf("<li style='margin-bottom:5px; color:#aaa;'><b>%s</b> : %s <b>%s</b>.</li>\n", 
                           telugu_mode ? get_planet_name(p).c_str() : p_names_full[p], 
                           telugu_mode ? "ఛాయా గ్రహం. అధిపతి:" : "Shadow Nodes operate via their dispositors. Node is governed by:", disp_name.c_str());
                } else {
                    printf("  - %-7s : %s %s.\n", telugu_mode ? get_planet_name(p).c_str() : p_names_full[p], telugu_mode ? "ఛాయా గ్రహం. అధిపతి:" : "Shadow Nodes operate via their dispositors. Node is governed by:", disp_name.c_str());
                }
                continue;
            }

            int h1 = -1, h2 = -1;
            for (int r = 0; r < 12; r++) {
                if (get_lord(r) == p) {
                    int house = (r - asc + 12) % 12 + 1;
                    if (h1 == -1) h1 = house; else h2 = house;
                }
            }

            bool is_benefic = false, is_malefic = false, is_yogakaraka = false;
            
            auto is_trikona = [](int h) { return h == 1 || h == 5 || h == 9; };
            auto is_kendra = [](int h) { return h == 1 || h == 4 || h == 7 || h == 10; };
            auto is_trishadaya = [](int h) { return h == 3 || h == 6 || h == 11; }; 

            // Lagna Lord is always an auspicious benefic (exempt from 8th house dosha)
            if (p == get_lord(asc)) {
                is_benefic = true;
            }

            // Yogakaraka (Rules Kendra + Trikona)
            if ((is_trikona(h1) && is_kendra(h2)) || (is_trikona(h2) && is_kendra(h1))) {
                is_yogakaraka = true;
            } 
            // Trikona Lords are Benefics
            else if (is_trikona(h1) || is_trikona(h2)) {
                is_benefic = true; 
            } 
            // Trishadaya Lords (3, 6, 11) are Functional Malefics
            else if (is_trishadaya(h1) || is_trishadaya(h2)) {
                is_malefic = true; 
            } 
            // 8th Lord is malefic (unless it is the Lagna lord)
            else if (h1 == 8 || h2 == 8) {
                if (p != get_lord(asc)) is_malefic = true; 
            }
            
            string nature_en, nature_te, desc_en, desc_te, color;
            if (is_yogakaraka) { nature_en="Yogakaraka"; nature_te="యోగకారక"; desc_en="Highly Auspicious"; desc_te="అత్యంత శుభకరం"; color="#f1c40f"; }
            else if (is_benefic) { nature_en="Functional Benefic"; nature_te="శుభ గ్రహం"; desc_en="Auspicious"; desc_te="శుభకరం"; color="#2ecc71"; }
            else if (is_malefic) { nature_en="Functional Malefic"; nature_te="పాప గ్రహం"; desc_en="Challenging"; desc_te="ప్రతికూలం"; color="#e74c3c"; }
            else { nature_en="Neutral / Mixed"; nature_te="సాధారణం"; desc_en="Depends on placement"; desc_te="స్థితిపై ఆధారపడి ఉంటుంది"; color="#bdc3c7"; }

            string p_name = telugu_mode ? get_planet_name(p) : p_names_full[p];
            if (html_mode) {
                printf("<li style='margin-bottom:5px;'><b>%s</b> : <b style='color:%s;'>%s</b> (%s)</li>\n", 
                       p_name.c_str(), color.c_str(), telugu_mode ? nature_te.c_str() : nature_en.c_str(), telugu_mode ? desc_te.c_str() : desc_en.c_str());
            } else {
                printf("  - %-7s : %s (%s)\n", p_name.c_str(), telugu_mode ? nature_te.c_str() : nature_en.c_str(), telugu_mode ? desc_te.c_str() : desc_en.c_str());
            }
        }
        if (html_mode) printf("</ul>\n");
    }
	
void analyze_conjunctions(int* p_rasi, int lagna) {
        if (html_mode) {
            printf("<h3 style='color: var(--accent); margin-top: 25px; margin-bottom: 10px;'>%s</h3>", telugu_mode ? "గ్రహ కలయికలు (యుతి)" : "Planetary Conjunctions");
            printf("<div style='display: grid; gap: 15px;'>");
        } else {
            if (telugu_mode) printf("\n[గ్రహ కలయికలు (యుతి)]\n");
            else printf("\n[PLANETARY CONJUNCTIONS]\n");
        }
        
        map<int, vector<int>> houses;
        for (int i=1; i<=9; i++) {
            int h = (p_rasi[i] - lagna + 12) % 12 + 1;
            houses[h].push_back(i);
        }

        bool found = false;
        for (auto const& [h, planets] : houses) {
            if (planets.size() > 1) {
                found = true;
                
                string p_list = "";
                for (size_t j=0; j<planets.size(); j++) {
                    p_list += telugu_mode ? get_planet_name(planets[j]) : string(p_names_full[planets[j]]);
                    if (j < planets.size()-1) p_list += " + ";
                }
                
                bool has_rahu_ketu = false;
                for(size_t j=0; j<planets.size(); j++) {
                    if(planets[j]==8 || planets[j]==9) has_rahu_ketu = true;
                }
                
                if (html_mode) {
                    printf("<div style='background: #2a2a35; padding: 15px; border-radius: 6px; border-left: 4px solid #e74c3c;'>");
                    printf("<b style='color: #fff;'>%s:</b> <span style='color: #e74c3c; font-weight:bold;'>%s</span><br>", telugu_mode ? (to_string(h) + "వ భావంలో కలయిక").c_str() : ("House " + to_string(h) + " Conjunction").c_str(), p_list.c_str());
                    
                    string effect = telugu_mode ? (has_rahu_ketu ? "ప్రభావం: ఇక్కడ ఛాయా గ్రహం (రాహు/కేతు) ఉండటం వల్ల మిగతా గ్రహాల సహజ శక్తి దెబ్బతింటుంది లేదా విపరీతంగా అంచనాలకు మించి పనిచేస్తుంది." : "ప్రభావం: ఈ గ్రహ శక్తులు శాశ్వతంగా కలిసిపోవడం వల్ల, జీవితంలోని ఈ రంగంలో జాతకుడు ఎప్పుడూ భిన్నమైన పరిస్థితులను బ్యాలెన్స్ చేసుకోవాల్సి వస్తుంది.") : (has_rahu_ketu ? "Effect: The presence of a Shadow Node acts as a distorting amplifier. It will heavily eclipse, exaggerate, or destabilize the physical planets trapped here with it." : "Effect: These planetary energies are permanently fused together, forcing the native to constantly balance their competing significations within this area of life.");
                    
                    printf("<span style='font-size: 14px; color: #ccc; display:block; margin-top:8px;'>%s</span>", effect.c_str());
                    printf("</div>\n");
                } else {
                    if (telugu_mode) {
                        printf("  - %dవ భావంలో ఈ కింది గ్రహాలు కలిసి ఉన్నాయి: %s\n", h, p_list.c_str());
                        if(has_rahu_ketu) printf("    * ప్రభావం: ఇక్కడ ఛాయా గ్రహం (రాహు/కేతు) ఉండటం వల్ల మిగతా గ్రహాల సహజ శక్తి దెబ్బతింటుంది లేదా విపరీతంగా అంచనాలకు మించి పనిచేస్తుంది.\n");
                        else printf("    * ప్రభావం: ఈ గ్రహ శక్తులు శాశ్వతంగా కలిసిపోవడం వల్ల, జీవితంలోని ఈ రంగంలో జాతకుడు ఎప్పుడూ భిన్నమైన పరిస్థితులను బ్యాలెన్స్ చేసుకోవాల్సి వస్తుంది.\n");
                    } else {
                        printf("  - House %d is heavily populated by: %s\n", h, p_list.c_str());
                        if(has_rahu_ketu) printf("    * Effect: The presence of a Shadow Node acts as a distorting amplifier. It will heavily eclipse, exaggerate, or destabilize the physical planets trapped here with it.\n");
                        else printf("    * Effect: These planetary energies are permanently fused together, forcing the native to constantly balance their competing significations within this area of life.\n");
                    }
                }
            }
        }
        if(!found) {
            if (html_mode) printf("<p style='padding: 15px; background: #1e1e24; border-radius: 6px; color:#aaa; margin:0;'>%s</p>", telugu_mode ? "గ్రహ కలయికలు ఏవీ లేవు. అన్ని గ్రహాలు స్వతంత్రంగా పనిచేస్తున్నాయి." : "No planetary conjunctions found. All planets operate independently.");
            else {
                if (telugu_mode) printf("  - గ్రహ కలయికలు ఏవీ లేవు. అన్ని గ్రహాలు స్వతంత్రంగా పనిచేస్తున్నాయి.\n");
                else printf("  - No planetary conjunctions found. All planets operate independently.\n");
            }
        }
        if (html_mode) printf("</div>\n");
    }
	
    // =========================================================================
    // ORIGINAL CORE FUNCTIONS RESTOR	ED (Navatara, Karakas, etc.)
    // =========================================================================
    void calculate_navatara_table() {
        if (json_mode) return;
        int natal_mo_nak = (int)(moon_lon / (360.0 / 27.0));

        printf("\n=== NAVATARA (TARA BALA) GROUPS ===\n");
        printf("----------------------------------------------------------------------------------------------------\n");
        printf("%-15s | %-20s | %-60s\n", "Group (Tara)", "Nature", "Nakshatras");
        printf("----------------------------------------------------------------------------------------------------\n");
        for (int t = 0; t < 9; t++) {
            string naks = ""; int count = 0;
            for (int i = 0; i < 27; i++) {
                if ((i - natal_mo_nak + 27) % 9 == t) {
                    if (count > 0) naks += ", "; naks += nak_names[i]; count++;
                }
            }
            string t_name = tara_names[t];
            string group = t_name.substr(0, t_name.find(" ("));
            string nature = t_name.substr(t_name.find("(") + 1);
            nature.pop_back(); 
            printf("%-15s | %-20s | %-60s\n", group.c_str(), nature.c_str(), naks.c_str());
        }
        printf("----------------------------------------------------------------------------------------------------\n");
    }

void calculate_special_karakas() {
        if (json_mode) return;

        // 1. JAIMINI CHARA KARAKAS (7-PLANET SCHEME)
        vector<pair<int, double>> k_list;
        for (int i = 1; i <= 7; i++) {
            double norm_l = norm_lon_360(planet_lons[i]);
            double deg_in_sign = norm_l - (floor(norm_l / 30.0) * 30.0);
            k_list.push_back({i, deg_in_sign});
        }

        // Sort descending by degrees traversed in sign
        sort(k_list.begin(), k_list.end(), [](const pair<int, double>& a, const pair<int, double>& b) {
            return a.second > b.second;
        });

        // Sync global Jaimini Karaka indices for downstream engines
        atmakaraka_idx = k_list[0].first;
        darakaraka_idx = k_list[6].first;

        static const char* k_names_en[7] = {
            "Atmakaraka (AK)   ",
            "Amatyakaraka (AmK)",
            "Bhratrukaraka (BK)",
            "Matrukaraka (MK)  ",
            "Putrakaraka (PK)  ",
            "Gnatikaraka (GK)  ",
            "Darakaraka (DK)   "
        };
        static const char* k_names_te[7] = {
            "ఆత్మకారక (AK)",
            "అమాత్యకారక (AmK)",
            "భ్రాతృకారక (BK)",
            "మాతృకారక (MK)",
            "పుత్రకారక (PK)",
            "జ్ఞాతికారక (GK)",
            "దారకారక (DK)"
        };

        // Wrap-safe DMS helper (prevents sign==12 overflow near 359°59'59.9" & supports Telugu)
        auto fmt_point_dms = [&](double lon) -> string {
            double nlon = norm_lon_360(lon);
            int total_sec = static_cast<int>(round(nlon * 3600.0)) % (360 * 3600);
            int s = total_sec % 60;
            int total_min = total_sec / 60;
            int m = total_min % 60;
            int total_deg = total_min / 60;
            int sign = (total_deg / 30) % 12;
            int d = total_deg % 30;
            char buf[64];
            snprintf(buf, sizeof(buf), "%02d° %s %02d'%02d\"", d, get_short_rashi(sign).c_str(), m, s);
            return string(buf);
        };

        // 2. EXACT RATIONAL YOGI / SAHAYOGI (DUPLICATE YOGI) / AVAYOGI (Seshadri Iyer / JHora)
        static const int lord_map[9] = {9, 6, 1, 2, 3, 8, 5, 7, 4}; // Ke, Ve, Su, Mo, Ma, Ra, Ju, Sa, Me

        double yogi_point = norm_lon_360(planet_lons[1] + planet_lons[2] + (280.0 / 3.0)); // +93°20' exact
        int y_nak_idx = static_cast<int>(yogi_point / (40.0 / 3.0));
        if (y_nak_idx < 0)  y_nak_idx = 0;
        if (y_nak_idx > 26) y_nak_idx = 26;
        int yogi_rashi = static_cast<int>(yogi_point / 30.0) % 12;

        int yogi_p_idx     = lord_map[y_nak_idx % 9];
        int sahayogi_p_idx = get_rashi_lord(yogi_rashi);

        // Avayogi: exact +186°40' (+14 Nakshatras -> 6th Vimshottari lord from Yogi)
        double avayogi_point = norm_lon_360(yogi_point + (560.0 / 3.0));
        int ay_nak_idx       = (y_nak_idx + 14) % 27;
        int avayogi_rashi    = static_cast<int>(avayogi_point / 30.0) % 12;
        int avayogi_p_idx    = lord_map[ay_nak_idx % 9];
        int dup_avayogi_idx  = get_rashi_lord(avayogi_rashi);

        // North Indian Avayogi variant: exact +80° (+6 Nakshatras)
        double avayogi_ni_point = norm_lon_360(yogi_point + 80.0);
        int ay_ni_nak_idx       = (y_nak_idx + 6) % 27;
        int avayogi_ni_p_idx    = lord_map[ay_ni_nak_idx % 9];

        string yogi_planet_str     = get_planet_name(yogi_p_idx);
        string sahayogi_planet_str = get_planet_name(sahayogi_p_idx);
        string avayogi_planet_str  = get_planet_name(avayogi_p_idx);
        string dup_avayogi_str     = get_planet_name(dup_avayogi_idx);
        string avayogi_ni_str      = get_planet_name(avayogi_ni_p_idx);

        if (yogi_p_idx == sahayogi_p_idx) {
            sahayogi_planet_str += telugu_mode ? " (యోగి & సహయోగి ఒక్కరే)" : " (Same as Yogi)";
        }

        if (html_mode) {
            printf("<h2 style='color: var(--accent); margin-top: 25px; border-bottom: 1px solid var(--border); padding-bottom: 5px;'>%s</h2>\n",
                   telugu_mode ? "జైమిని చర కారకులు & యోగి / సహయోగి / అవయోగి"
                               : "JAIMINI KARAKAS & YOGI / SAHAYOGI / AVAYOGI");

            printf("<table class='data-table'><tr><th>%s</th><th>%s</th><th>%s</th></tr>\n",
                   telugu_mode ? "కారకత్వం" : "Karaka",
                   telugu_mode ? "గ్రహం" : "Planet",
                   telugu_mode ? "రాశి డిగ్రీ" : "Degree in Sign");
            for (int i = 0; i < 7; i++) {
                int p_idx = k_list[i].first;
                double deg = k_list[i].second;
                int d = static_cast<int>(deg);
                int m = static_cast<int>((deg - d) * 60.0);
                int s = static_cast<int>(round((((deg - d) * 60.0) - m) * 60.0));
                if (s >= 60) { s -= 60; m += 1; }
                if (m >= 60) { m -= 60; d += 1; }
                printf("<tr><td><b>%s</b></td><td>%s</td><td>%02d&deg; %02d' %02d\"</td></tr>\n",
                       telugu_mode ? k_names_te[i] : k_names_en[i],
                       get_planet_name(p_idx).c_str(), d, m, s);
            }
            printf("</table>\n");

            printf("<table class='data-table' style='margin-top: 15px;'><tr><th>%s</th><th>%s</th><th>%s</th><th>%s</th></tr>\n",
                   telugu_mode ? "విభాగం" : "Special Point",
                   telugu_mode ? "స్థానం (డిగ్రీ)" : "Longitude",
                   telugu_mode ? "నక్షత్రం / రాశి" : "Nakshatra / Sign",
                   telugu_mode ? "అధిపతి గ్రహం" : "Governing Planet");
            printf("<tr><td><b style='color:#2ecc71;'>%s</b></td><td>%s</td><td>%s (%s)</td><td><b style='color:#2ecc71;'>%s</b></td></tr>\n",
                   telugu_mode ? "యోగి (Yogi)" : "Yogi",
                   fmt_point_dms(yogi_point).c_str(),
                   get_nak_name(y_nak_idx).c_str(), get_rashi_name(yogi_rashi).c_str(),
                   yogi_planet_str.c_str());
            printf("<tr><td><b style='color:#3498db;'>%s</b></td><td>%s</td><td>%s (%s)</td><td><b style='color:#3498db;'>%s</b></td></tr>\n",
                   telugu_mode ? "సహయోగి (Duplicate Yogi)" : "Sahayogi (Duplicate Yogi)",
                   fmt_point_dms(yogi_point).c_str(),
                   get_rashi_name(yogi_rashi).c_str(), telugu_mode ? "యోగి రాశ్యాధిపతి" : "Yogi Sign Lord",
                   sahayogi_planet_str.c_str());
            printf("<tr><td><b style='color:#e74c3c;'>%s</b></td><td>%s</td><td>%s (%s: %s)</td><td><b style='color:#e74c3c;'>%s</b></td></tr>\n",
                   telugu_mode ? "అవయోగి (Avayogi)" : "Avayogi",
                   fmt_point_dms(avayogi_point).c_str(),
                   get_nak_name(ay_nak_idx).c_str(), telugu_mode ? "రాశ్యాధిపతి" : "Dup", dup_avayogi_str.c_str(),
                   avayogi_planet_str.c_str());
            printf("<tr><td><b style='color:#e67e22;'>%s</b></td><td>%s</td><td>%s</td><td><b style='color:#e67e22;'>%s</b></td></tr>\n",
                   telugu_mode ? "ఉత్తర భారత అవయోగి (+80°)" : "NI Avayogi (+80°)",
                   fmt_point_dms(avayogi_ni_point).c_str(),
                   get_nak_name(ay_ni_nak_idx).c_str(),
                   avayogi_ni_str.c_str());
            printf("</table>\n");
        } else {
            printf("\n=== %s ===\n",
                   telugu_mode ? "జైమిని కారకులు (7-గ్రహ పద్ధతి)" : "JAIMINI KARAKAS (7-PLANET SCHEME)");
            printf("-----------------------------------------------------------------\n");
            for (int i = 0; i < 7; i++) {
                int p_idx = k_list[i].first;
                double deg = k_list[i].second;
                int d = static_cast<int>(deg);
                int m = static_cast<int>((deg - d) * 60.0);
                int s = static_cast<int>(round((((deg - d) * 60.0) - m) * 60.0));
                if (s >= 60) { s -= 60; m += 1; }
                if (m >= 60) { m -= 60; d += 1; }
                printf("%-22s : %-10s (%02d° %02d' %02d\")\n",
                       telugu_mode ? k_names_te[i] : k_names_en[i],
                       get_planet_name(p_idx).c_str(), d, m, s);
            }
            printf("-----------------------------------------------------------------\n");
            printf("%-22s : %s\n", telugu_mode ? "యోగి బిందువు"     : "Yogi Point",         fmt_point_dms(yogi_point).c_str());
            printf("%-22s : %s (%s)\n", telugu_mode ? "యోగి నక్షత్రం/రాశి" : "Yogi Nakshatra/Sign",
                   get_nak_name(y_nak_idx).c_str(), get_rashi_name(yogi_rashi).c_str());
            printf("%-22s : %s\n", telugu_mode ? "యోగి గ్రహం"        : "Yogi Planet",        yogi_planet_str.c_str());
            printf("%-22s : %s (%s %s)\n", telugu_mode ? "సహయోగి (Duplicate)" : "Sahayogi (Dup Yogi)",
                   sahayogi_planet_str.c_str(),
                   telugu_mode ? "రాశ్యాధిపతి:" : "Lord of", get_rashi_name(yogi_rashi).c_str());
            printf("-----------------------------------------------------------------\n");
            printf("%-22s : %s\n", telugu_mode ? "అవయోగి బిందువు"   : "Avayogi Point",      fmt_point_dms(avayogi_point).c_str());
            printf("%-22s : %s (%s)\n", telugu_mode ? "అవయోగి నక్షత్రం" : "Avayogi Nakshatra",
                   get_nak_name(ay_nak_idx).c_str(), get_rashi_name(avayogi_rashi).c_str());
            printf("%-22s : %s (%s: %s)\n", telugu_mode ? "అవయోగి గ్రహం" : "Avayogi Planet",
                   avayogi_planet_str.c_str(),
                   telugu_mode ? "సహ-అవయోగి" : "Dup Avayogi", dup_avayogi_str.c_str());
            printf("-----------------------------------------------------------------\n");
            printf("%-22s : %s\n", telugu_mode ? "NI అవయోగి బిందువు" : "NI Avayogi Point",   fmt_point_dms(avayogi_ni_point).c_str());
            printf("%-22s : %s\n", telugu_mode ? "NI అవయోగి నక్షత్రం" : "NI Avayogi Nak",    get_nak_name(ay_ni_nak_idx).c_str());
            printf("%-22s : %s\n", telugu_mode ? "NI అవయోగి గ్రహం"   : "NI Avayogi Planet",  avayogi_ni_str.c_str());
            printf("-----------------------------------------------------------------\n");
        }
    }
	
	void calculate_muhurat(int t_year, int t_month, int t_day, bool print_output) {
        double sunrise_ut, sunset_ut; double geopos[3] = {location.lon, location.lat, 0.0}; char serr[256];
        double local_midnight_ut = swe_julday(t_year, t_month, t_day, 0.0 - location.tz_offset, SE_GREG_CAL);
        swe_rise_trans(local_midnight_ut, SE_SUN, NULL, iflag, 769, geopos, 0, 0, &sunrise_ut, serr);
        swe_rise_trans(sunrise_ut + 0.01, SE_SUN, NULL, iflag, 770, geopos, 0, 0, &sunset_ut, serr);
        
        int y, m, d; double jut;
        swe_revjul(sunrise_ut + (location.tz_offset / 24.0), SE_GREG_CAL, &y, &m, &d, &jut); sunrise_hour_decimal = jut;
        swe_revjul(sunset_ut + (location.tz_offset / 24.0), SE_GREG_CAL, &y, &m, &d, &jut); sunset_hour_decimal = jut;
        
        double noon_jd = swe_julday(t_year, t_month, t_day, 12.0, SE_GREG_CAL);
        int calc_weekday = (int)(floor(noon_jd + 1.5)) % 7; 
        current_weekday = calc_weekday;

        if (print_output && !json_mode) {
            double daytime = sunset_ut - sunrise_ut; double k_len = daytime / 8.0; double m_len = daytime / 15.0;
            int rahu_idx[] = {7, 1, 6, 4, 5, 3, 2}; int yama_idx[] = {4, 3, 2, 1, 0, 6, 5};   
            int guli_idx[] = {6, 5, 4, 3, 2, 1, 0}; int kulika_idx[] = {13, 11, 9, 7, 5, 3, 1};
            int kantaka_idx[] = {5, 3, 1, 13, 11, 9, 7}; int kalavela_idx[] = {7, 5, 3, 1, 13, 11, 9}; 
            int yamaghanta_idx[] = {9, 7, 5, 3, 1, 13, 11};
            
            // THE FIX: Adjusted Dushta Muhurtas array to flawlessly match classical 15-part daily indices
            vector<int> dushta_idx[7] = {{13}, {8, 11}, {3}, {7}, {5, 11}, {3, 8}, {0, 1}};

            printf("\n=== AUSPICIOUS & INAUSPICIOUS TIMINGS (MUHURAT) ===\n");
            printf("Target Date: %02d/%02d/%04d (%s)\n", t_day, t_month, t_year, weekdays[calc_weekday]);
            printf("--------------------------------------------------------------------------------\n");
            printf("Sunrise            : %s\n", format_time_only(sunrise_ut).c_str());
            printf("Sunset             : %s\n", format_time_only(sunset_ut).c_str());
            printf("--------------------------------------------------------------------------------\n");
            printf("[Inauspicious Timings - Ashubha Muhurat]\n");
            printf("Rahu Kaal          : %s to %s\n", format_time_only(sunrise_ut + rahu_idx[calc_weekday]*k_len).c_str(), format_time_only(sunrise_ut + (rahu_idx[calc_weekday]+1)*k_len).c_str());
            printf("Yamaganda          : %s to %s\n", format_time_only(sunrise_ut + yama_idx[calc_weekday]*k_len).c_str(), format_time_only(sunrise_ut + (yama_idx[calc_weekday]+1)*k_len).c_str());
            printf("Gulika Kaal        : %s to %s\n", format_time_only(sunrise_ut + guli_idx[calc_weekday]*k_len).c_str(), format_time_only(sunrise_ut + (guli_idx[calc_weekday]+1)*k_len).c_str());
            
            printf("Dushta Muhurtas    : ");
            for (size_t i = 0; i < dushta_idx[calc_weekday].size(); i++) {
                printf("%s to %s", format_time_only(sunrise_ut + dushta_idx[calc_weekday][i]*m_len).c_str(), format_time_only(sunrise_ut + (dushta_idx[calc_weekday][i]+1)*m_len).c_str());
                if (i < dushta_idx[calc_weekday].size() - 1) printf(", ");
            }
            printf("\n");
            
            printf("Kulika             : %s to %s\n", format_time_only(sunrise_ut + kulika_idx[calc_weekday]*m_len).c_str(), format_time_only(sunrise_ut + (kulika_idx[calc_weekday]+1)*m_len).c_str());
            printf("Kantaka / Mrityu   : %s to %s\n", format_time_only(sunrise_ut + kantaka_idx[calc_weekday]*m_len).c_str(), format_time_only(sunrise_ut + (kantaka_idx[calc_weekday]+1)*m_len).c_str());
            printf("Kalavela/Ardhayaam : %s to %s\n", format_time_only(sunrise_ut + kalavela_idx[calc_weekday]*m_len).c_str(), format_time_only(sunrise_ut + (kalavela_idx[calc_weekday]+1)*m_len).c_str());
            printf("Yamaghanta         : %s to %s\n", format_time_only(sunrise_ut + yamaghanta_idx[calc_weekday]*m_len).c_str(), format_time_only(sunrise_ut + (yamaghanta_idx[calc_weekday]+1)*m_len).c_str());
            
            printf("--------------------------------------------------------------------------------\n");
            printf("[Auspicious Timings - Shubha Muhurat]\n");
            printf("Abhijit Muhurat    : %s to %s\n", format_time_only(sunrise_ut + 7*m_len).c_str(), format_time_only(sunrise_ut + 8*m_len).c_str());
            printf("--------------------------------------------------------------------------------\n");
        }
    }
	

// =========================================================================
    // DEDICATED LAGNA-SWEEPING FD / WEALTH DEPOSIT MUHURAT ENGINE
    // =========================================================================
    void calculate_fd_muhurat_lagna_engine(int target_year, int target_month, int target_day = 0, bool full_24h = false) {
        if (json_mode) return;

        bool single_day_mode = (target_day > 0);
        bool scan_24h = single_day_mode || full_24h; // Single-day always scans full 24h (supports online FD creation)

        int natal_mo_nak   = static_cast<int>(norm_lon_360(moon_lon) / (40.0 / 3.0)) % 27;
        int natal_mo_rashi = planet_rashis[2];

        // Classical Dhana Sanchaya / FD Nakshatras:
        // Dhruva/Fixed (3,11,20,25) + Kshipra/Growth (0,7,12) + Mridu (4,13,16,26) + Chara Banking (6,14,21,22)
        static const bool fd_nak_ok[27] = {
            true,  false, false, true,  true,  false, true,  true,  false, // 0..8:  Ash, Roh, Mri, Pun, Pus
            false, false, true,  true,  true,  true,  false, true,  false, // 9..17: UPh, Has, Chi, Swa, Anu
            false, false, true,  true,  true,  false, false, true,  true   // 18..26: UAs, Shr, Dha, UBh, Rev
        };
        // Valid 15-scale Tithis: Dwitiya(1), Tritiya(2), Panchami(4), Saptami(6), Dashami(9), Ekadashi(10), Dwadashi(11), Trayodashi(12), Shukla Purnima(14)
        static const bool fd_tithi_ok[15] = {
            false, true, true, false, true, false, true, false, false, true, true, true, true, false, true
        };
        // Valid Vedic weekdays: Monday(1), Wednesday(3), Thursday(4), Friday(5)
        static const bool fd_wday_ok[7] = {false, true, false, true, true, true, false};

        // Kaala tables (matching calculate_muhurat() exactly)
        static const int rahu_idx[7]       = {7, 1, 6, 4, 5, 3, 2};
        static const int yama_idx[7]       = {4, 3, 2, 1, 0, 6, 5};
        static const int guli_idx[7]       = {6, 5, 4, 3, 2, 1, 0};
        static const int night_guli_idx[7] = {2, 1, 0, 6, 5, 4, 3}; // BPHS Ch. 3 Ratri Gulika
        const vector<int> dushta_idx[7]    = {{13}, {8, 11}, {3}, {7}, {5, 11}, {3, 8}, {0, 1}};
        static const int hora_seq[7]       = {0, 5, 3, 1, 6, 4, 2}; // 0=Su, 1=Mo, 2=Ma, 3=Me, 4=Ju, 5=Ve, 6=Sa

        const int se_planets[8] = {SE_SUN, SE_MOON, SE_MARS, SE_MERCURY, SE_JUPITER, SE_VENUS, SE_SATURN, node_calc_type};
        double geopos[3] = {location.lon, location.lat, 0.0};

        char scope_buf[96];
        if (single_day_mode) {
            snprintf(scope_buf, sizeof(scope_buf), "%02d/%02d/%04d (Full 24h Scan)", target_day, target_month, target_year);
        } else {
            snprintf(scope_buf, sizeof(scope_buf), "%02d/%04d (%s)", target_month, target_year,
                     scan_24h ? "Full 24h Scan" : "Daytime Sunrise-Sunset; pass '24h' for full day");
        }

        if (html_mode) {
            printf("<h2 style='margin-top: 20px; margin-bottom: 10px; color: var(--accent);'>%s</h2>\n",
                   telugu_mode ? "ఫిక్స్‌డ్ డిపాజిట్ (FD) లగ్న ఆధారిత ముహూర్త స్కానర్"
                               : "FIXED DEPOSIT (FD) LAGNA-SWEEPING MUHURAT ENGINE");
            printf("<p style='color: #888;'><b>%s:</b> %s &nbsp;|&nbsp; <b>%s:</b> %s &nbsp;|&nbsp; <b>%s:</b> %s</p>\n",
                   telugu_mode ? "ప్రదేశం" : "Location", location.name.c_str(),
                   telugu_mode ? "పరిధి" : "Scope", scope_buf,
                   telugu_mode ? "జన్మ నక్షత్రం" : "Natal Star", get_nak_name(natal_mo_nak).c_str());
        } else {
            printf("\n==========================================================================================================================================\n");
            printf("=== %s ===\n",
                   telugu_mode ? "ఫిక్స్‌డ్ డిపాజిట్ (FD) లగ్న ఆధారిత ముహూర్త స్కానర్ (BPHS / ముహూర్త చింతామణి)"
                               : "FIXED DEPOSIT (FD) LAGNA-SWEEPING MUHURAT ENGINE (ASHTAMA SHUDDHI + KAALA-FREE)");
            printf("Location    : %s (Lat: %.4f, Lon: %.4f)\n", location.name.c_str(), location.lat, location.lon);
            printf("Scope       : %s\n", scope_buf);
            printf("Natal Star  : %s (%s) | Hard Filters: No Rahu/Yama/Gulika/Dushta, 8H Empty, No Malefic 5H/9H, Benefic Hora\n",
                   get_nak_name(natal_mo_nak).c_str(), get_rashi_name(natal_mo_rashi).c_str());
            printf("==========================================================================================================================================\n");
        }

        struct FDWindow {
            int y, m, d;
            int vedic_wday;
            double start_jd, end_jd;
            int lagna_rashi;
            bool is_fixed_lagna;
            int hora_lord; // 0..6
            int nak_idx;
            int tithi_idx;
            int tara_idx;
            int tier;      // 2 = PURE (5/8/9 Empty), 1 = GOOD (8H Empty, Ben 5/9)
            bool is_day;
            bool is_guru_pushya;
        };

        vector<FDWindow> windows;

        // Diagnostic counters for single-day mode when zero slots pass
        int diag_total = 0, diag_wday = 0, diag_tithi = 0, diag_nak = 0, diag_tara = 0;
        int diag_ash_chandra = 0, diag_kaala = 0, diag_lagna_type = 0, diag_8h = 0, diag_59_mal = 0, diag_hora = 0;

        int d_start = single_day_mode ? target_day : 1;
        int d_end   = single_day_mode ? target_day : 31;

        for (int day = d_start; day <= d_end; day++) {
            double day_mid_ut = swe_julday(target_year, target_month, day, 0.0 - location.tz_offset, SE_GREG_CAL);
            int cy, cm, cd; double cjut;
            swe_revjul(day_mid_ut + (location.tz_offset / 24.0) + 0.5, SE_GREG_CAL, &cy, &cm, &cd, &cjut);
            if (cm != target_month || cd != day) break;

            int cal_wday = static_cast<int>(floor(swe_julday(target_year, target_month, day, 12.0, SE_GREG_CAL) + 1.5)) % 7;

            // Compute exact Sunrise/Sunset brackets (previous day, today, next sunrise)
            double prev_rise = 0, prev_set = 0, today_rise = 0, today_set = 0, next_rise = 0;
            char serr[256];
            swe_rise_trans(day_mid_ut - 1.0, SE_SUN, NULL, iflag, 769, geopos, 0, 0, &prev_rise, serr);
            swe_rise_trans(prev_rise + 0.01, SE_SUN, NULL, iflag, 770, geopos, 0, 0, &prev_set, serr);
            swe_rise_trans(day_mid_ut,       SE_SUN, NULL, iflag, 769, geopos, 0, 0, &today_rise, serr);
            swe_rise_trans(today_rise + 0.01, SE_SUN, NULL, iflag, 770, geopos, 0, 0, &today_set, serr);
            swe_rise_trans(today_set + 0.01,  SE_SUN, NULL, iflag, 769, geopos, 0, 0, &next_rise, serr);

            // Print Day Kaala Reference Bar when running a single-day deep scan
            if (single_day_mode) {
                double dt = today_set - today_rise;
                double kl = dt / 8.0, ml = dt / 15.0;
                double rk_s = today_rise + rahu_idx[cal_wday] * kl, rk_e = rk_s + kl;
                double ym_s = today_rise + yama_idx[cal_wday] * kl, ym_e = ym_s + kl;
                double gl_s = today_rise + guli_idx[cal_wday] * kl, gl_e = gl_s + kl;

                string dm_str = "";
                for (size_t di = 0; di < dushta_idx[cal_wday].size(); di++) {
                    double ds = today_rise + dushta_idx[cal_wday][di] * ml;
                    double de = ds + ml;
                    if (di > 0) dm_str += ", ";
                    dm_str += format_time_only(ds).substr(0, 5) + "-" + format_time_only(de).substr(0, 5);
                }

                if (html_mode) {
                    printf("<div style='background:#1e1e24; padding:12px 15px; border-radius:6px; border-left:4px solid #e74c3c; margin-bottom:15px; font-size:13px; color:#ccc;'>");
                    printf("<b>%02d/%02d/%04d (%s) — Excluded Kaalas:</b> Sunrise %s | Sunset %s | <span style='color:#e74c3c;'>Rahu %s-%s</span> | <span style='color:#e67e22;'>Yama %s-%s</span> | <span style='color:#f39c12;'>Gulika %s-%s</span> | Dushta %s",
                           day, target_month, target_year, get_weekday(cal_wday).c_str(),
                           format_time_only(today_rise).substr(0, 5).c_str(), format_time_only(today_set).substr(0, 5).c_str(),
                           format_time_only(rk_s).substr(0, 5).c_str(), format_time_only(rk_e).substr(0, 5).c_str(),
                           format_time_only(ym_s).substr(0, 5).c_str(), format_time_only(ym_e).substr(0, 5).c_str(),
                           format_time_only(gl_s).substr(0, 5).c_str(), format_time_only(gl_e).substr(0, 5).c_str(),
                           dm_str.c_str());
                    printf("</div>\n");
                } else {
                    printf("Day Summary : %02d/%02d/%04d (%s) | Sunrise: %s | Sunset: %s\n",
                           day, target_month, target_year, get_weekday(cal_wday).c_str(),
                           format_time_only(today_rise).substr(0, 5).c_str(), format_time_only(today_set).substr(0, 5).c_str());
                    printf("Excluded    : Rahu %s-%s | Yamaganda %s-%s | Gulika %s-%s | Dushta %s\n",
                           format_time_only(rk_s).substr(0, 5).c_str(), format_time_only(rk_e).substr(0, 5).c_str(),
                           format_time_only(ym_s).substr(0, 5).c_str(), format_time_only(ym_e).substr(0, 5).c_str(),
                           format_time_only(gl_s).substr(0, 5).c_str(), format_time_only(gl_e).substr(0, 5).c_str(),
                           dm_str.c_str());
                    printf("------------------------------------------------------------------------------------------------------------------------------------------\n");
                }
            }

            // Determine minute range for this calendar day
            double step = 1.0 / 1440.0;
            double scan_start = scan_24h ? day_mid_ut : today_rise;
            double scan_end   = scan_24h ? (day_mid_ut + 1439.0 / 1440.0) : today_set;

            // Quick month-scan pre-skip: if neither cal_wday nor previous Vedic weekday is valid, skip day
            int prev_wday = (cal_wday + 6) % 7;
            if (!single_day_mode && !fd_wday_ok[cal_wday] && (!scan_24h || !fd_wday_ok[prev_wday])) {
                continue;
            }

            int p_rasi_cur[10] = {0};
            double last_slow_jd = -1.0;

            bool has_open = false;
            FDWindow cur_win{};

            for (double jd = scan_start; jd < scan_end; jd += step) {
                diag_total++;

                // 1. Determine exact Vedic Weekday, Day/Night flag & Hora
                bool is_day_now = false;
                int vedic_wday = cal_wday;
                double d_rise = today_rise, d_set = today_set, n_start = today_set, n_end = next_rise;

                if (jd < today_rise) {
                    is_day_now = false;
                    vedic_wday = prev_wday;
                    d_rise = prev_rise; d_set = prev_set;
                    n_start = prev_set; n_end = today_rise;
                } else if (jd < today_set) {
                    is_day_now = true;
                    vedic_wday = cal_wday;
                } else {
                    is_day_now = false;
                    vedic_wday = cal_wday;
                    n_start = today_set; n_end = next_rise;
                }

                // Helper to flush any currently open window on failure
                auto flush_open = [&](double close_jd) {
                    if (has_open) {
                        cur_win.end_jd = close_jd;
                        if ((cur_win.end_jd - cur_win.start_jd) >= (5.0 / 1440.0)) {
                            windows.push_back(cur_win);
                        }
                        has_open = false;
                    }
                };

                // 2. Weekday Gate
                if (!fd_wday_ok[vedic_wday]) { diag_wday++; flush_open(jd); continue; }

                // 3. Hard Kaala Exclusions (Rahu Kaal, Yamaganda, Gulika, Dushta, Ratri Gulika)
                bool bad_kaala = false;
                if (is_day_now) {
                    double dt = d_set - d_rise;
                    double kl = dt / 8.0, ml = dt / 15.0;
                    int k_part = static_cast<int>((jd - d_rise) / kl);
                    int m_part = static_cast<int>((jd - d_rise) / ml);
                    if (k_part == rahu_idx[vedic_wday] || k_part == yama_idx[vedic_wday] || k_part == guli_idx[vedic_wday]) {
                        bad_kaala = true;
                    }
                    if (!bad_kaala) {
                        for (int dm : dushta_idx[vedic_wday]) {
                            if (m_part == dm) { bad_kaala = true; break; }
                        }
                    }
                } else if (n_end > n_start) {
                    double nk = (n_end - n_start) / 8.0;
                    int nk_part = static_cast<int>((jd - n_start) / nk);
                    if (nk_part == night_guli_idx[vedic_wday]) bad_kaala = true;
                }
                if (bad_kaala) { diag_kaala++; flush_open(jd); continue; }

                // 4. Planetary Hora Gate (Require Benefic Hora: Guru, Shukra, Budha, or Chandra)
                int day_lord_pos = 0;
                for (int hi = 0; hi < 7; hi++) { if (hora_seq[hi] == vedic_wday) { day_lord_pos = hi; break; } }
                int hora_idx = 0;
                if (is_day_now && (d_set > d_rise)) {
                    hora_idx = static_cast<int>(((jd - d_rise) / (d_set - d_rise)) * 12.0);
                    if (hora_idx > 11) hora_idx = 11;
                } else if (n_end > n_start) {
                    hora_idx = 12 + static_cast<int>(((jd - n_start) / (n_end - n_start)) * 12.0);
                    if (hora_idx > 23) hora_idx = 23;
                }
                int hora_lord = hora_seq[(day_lord_pos + hora_idx) % 7]; // 0=Su,1=Mo,2=Ma,3=Me,4=Ju,5=Ve,6=Sa
                bool hora_ok = (hora_lord == 4 || hora_lord == 5 || hora_lord == 3 || hora_lord == 1);
                if (!hora_ok) { diag_hora++; flush_open(jd); continue; }

                // 5. Real-Time Sun & Moon (Tithi, Nakshatra, Tara Bala, Ashtama Chandra)
                double xx_su[6], xx_mo[6];
                swe_calc_ut(jd, SE_SUN,  iflag, xx_su, serr);
                swe_calc_ut(jd, SE_MOON, iflag, xx_mo, serr);
                double su_lon = norm_lon_360(xx_su[0]);
                double mo_lon = norm_lon_360(xx_mo[0]);

                int t_idx = static_cast<int>(norm_lon_360(mo_lon - su_lon) / 12.0) % 30;
                if (t_idx == 29 || !fd_tithi_ok[t_idx % 15]) { diag_tithi++; flush_open(jd); continue; }

                int n_idx = static_cast<int>(mo_lon / (40.0 / 3.0)) % 27;
                if (!fd_nak_ok[n_idx]) { diag_nak++; flush_open(jd); continue; }

                int tara_idx = (n_idx - natal_mo_nak + 27) % 9;
                if (tara_idx == 2 || tara_idx == 4 || tara_idx == 6) { diag_tara++; flush_open(jd); continue; }

                int mo_rasi = static_cast<int>(mo_lon / 30.0) % 12;
                int chandra_h = (mo_rasi - natal_mo_rashi + 12) % 12 + 1;
                if (chandra_h == 8) { diag_ash_chandra++; flush_open(jd); continue; }

                // 6. Real-Time Muhurta Lagna (Fixed [1,4,7,10] or Movable [0,3,6,9])
                double cusps[13], ascmc[10];
                swe_houses_ex(jd, iflag, location.lat, location.lon, 'P', cusps, ascmc);
                int m_lagna = static_cast<int>(norm_lon_360(ascmc[0]) / 30.0) % 12;
                int lagna_mod = m_lagna % 3; // 0 = Movable (Chara), 1 = Fixed (Sthira), 2 = Dual (Dwiswabhava)
                if (lagna_mod == 2) { diag_lagna_type++; flush_open(jd); continue; }
                bool is_fixed_l = (lagna_mod == 1);

                // Refresh slower planetary signs every 15 minutes (Su/Mo refreshed every minute)
                p_rasi_cur[1] = static_cast<int>(su_lon / 30.0) % 12;
                p_rasi_cur[2] = mo_rasi;
                if (last_slow_jd < 0.0 || (jd - last_slow_jd) >= (15.0 / 1440.0)) {
                    for (int pi = 2; pi < 8; pi++) {
                        double xx_p[6];
                        swe_calc_ut(jd, se_planets[pi], iflag, xx_p, serr);
                        p_rasi_cur[pi + 1] = static_cast<int>(norm_lon_360(xx_p[0]) / 30.0) % 12;
                    }
                    p_rasi_cur[9] = (p_rasi_cur[8] + 6) % 12; // Ketu
                    last_slow_jd = jd;
                }

                // 7. Ashtama Shuddhi (8H MUST BE EMPTY) + 5H/9H Purity Check
                int h8_r = (m_lagna + 7) % 12;
                int h5_r = (m_lagna + 4) % 12;
                int h9_r = (m_lagna + 8) % 12;

                bool occ_8 = false, mal_59 = false, ben_59 = false;
                for (int p = 1; p <= 9; p++) {
                    if (p_rasi_cur[p] == h8_r) { occ_8 = true; break; }
                    if (p_rasi_cur[p] == h5_r || p_rasi_cur[p] == h9_r) {
                        bool is_mal = (p == 1 || p == 3 || p == 7 || p == 8 || p == 9);
                        if (is_mal) mal_59 = true;
                        else        ben_59 = true;
                    }
                }
                if (occ_8)  { diag_8h++;     flush_open(jd); continue; }
                if (mal_59) { diag_59_mal++; flush_open(jd); continue; }

                int tier = ben_59 ? 1 : 2; // 2 = PURE (5/8/9 Empty), 1 = GOOD (8H Empty, Ben 5/9)
                bool is_gp = (vedic_wday == 4 && n_idx == 7);

                // Merge into open window or start a new one
                bool same_state = has_open &&
                                  cur_win.lagna_rashi == m_lagna &&
                                  cur_win.hora_lord   == hora_lord &&
                                  cur_win.nak_idx     == n_idx &&
                                  cur_win.tithi_idx   == t_idx &&
                                  cur_win.tier        == tier &&
                                  cur_win.is_day      == is_day_now &&
                                  cur_win.vedic_wday  == vedic_wday;

                if (!same_state) {
                    flush_open(jd);
                    cur_win = {target_year, target_month, day, vedic_wday, jd, jd + step,
                               m_lagna, is_fixed_l, hora_lord, n_idx, t_idx, tara_idx, tier, is_day_now, is_gp};
                    has_open = true;
                } else {
                    cur_win.end_jd = jd + step;
                }
            }

            if (has_open) {
                cur_win.end_jd = scan_end;
                if ((cur_win.end_jd - cur_win.start_jd) >= (5.0 / 1440.0)) {
                    windows.push_back(cur_win);
                }
            }
        }

        // --- PRINT RESULTS TABLE ---
        if (html_mode) {
            printf("<table class='data-table'><tr><th>%s</th><th>%s</th><th>%s</th><th>%s</th><th>%s</th><th>%s</th><th>%s</th><th>%s</th></tr>\n",
                   telugu_mode ? "తేదీ & వారం" : "Date & Day",
                   telugu_mode ? "శుభ సమయం" : "Window (Kaala-Free)",
                   telugu_mode ? "ముహూర్త లగ్నం" : "Muhurta Lagna",
                   telugu_mode ? "హోర" : "Hora",
                   telugu_mode ? "తిథి" : "Tithi",
                   telugu_mode ? "నక్షత్రం" : "Nakshatra",
                   telugu_mode ? "తారాబలం" : "Tara Bala",
                   telugu_mode ? "శుద్ధి స్థాయి" : "Purity Grade");
        } else {
            printf("%-17s | %-18s | %-21s | %-8s | %-18s | %-16s | %-13s | %-20s\n",
                   "Date (Day)", "Window (Kaala-Free)", "Muhurta Lagna", "Hora", "Tithi", "Nakshatra", "Tara", "Purity Grade");
            printf("------------------------------------------------------------------------------------------------------------------------------------------\n");
        }

        for (const auto& w : windows) {
            int dur_m = static_cast<int>(round((w.end_jd - w.start_jd) * 1440.0));
            char d_buf[48], t_buf[48];
            snprintf(d_buf, sizeof(d_buf), "%02d/%02d/%04d (%s)", w.d, w.m, w.y,
                     telugu_mode ? get_weekday(w.vedic_wday).c_str() : string(weekdays[w.vedic_wday]).substr(0, 3).c_str());
            snprintf(t_buf, sizeof(t_buf), "%s-%s (%dm)",
                     format_time_only(w.start_jd).substr(0, 5).c_str(),
                     format_time_only(w.end_jd).substr(0, 5).c_str(), dur_m);

            string l_tag = w.is_fixed_lagna
                         ? (telugu_mode ? " [స్థిర-FD]" : " [Fixed-FD]")
                         : (telugu_mode ? " [చర]" : " [Movable]");
            string lagna_str = get_rashi_name(w.lagna_rashi) + l_tag;
            string hora_str  = get_planet_name(w.hora_lord + 1);

            string paksha_short = telugu_mode ? ((w.tithi_idx < 15) ? "శుక్ల" : "కృష్ణ") : ((w.tithi_idx < 15) ? "Shu" : "Kri");
            string tithi_str = get_tithi(w.tithi_idx) + " (" + paksha_short + ")";

            string tara_str = get_tara(w.tara_idx);
            if (!telugu_mode) {
                size_t p_pos = tara_str.find(" (");
                if (p_pos != string::npos) tara_str = tara_str.substr(0, p_pos);
            }

            string grade_str = (w.tier == 2)
                             ? (telugu_mode ? "శ్రేష్ఠం (5/8/9 ఖాళీ)" : "PURE (5/8/9 Empty)")
                             : (telugu_mode ? "మంచిది (8వ ఖాళీ)" : "GOOD (8H Empty)");
            if (w.is_guru_pushya) grade_str += " *GURU PUSHYA*";
            if (!w.is_day)        grade_str += " [Night]";

            bool is_premier = (w.tier == 2 && w.is_fixed_lagna && w.tithi_idx < 15);

            if (html_mode) {
                const char* g_col  = (w.tier == 2) ? "#f1c40f" : "#3498db";
                const char* row_bg = is_premier ? " style='background:rgba(241,196,15,0.12);'" : "";
                printf("<tr%s><td>%s</td><td><b>%s</b></td><td>%s</td><td>%s</td><td>%s</td><td>%s</td><td>%s</td><td style='color:%s; font-weight:bold;'>%s</td></tr>\n",
                       row_bg, d_buf, t_buf, lagna_str.c_str(), hora_str.c_str(),
                       tithi_str.c_str(), get_nak_name(w.nak_idx).c_str(), tara_str.c_str(), g_col, grade_str.c_str());
            } else {
                // Bold Bright Yellow for Premier PURE, Bold Yellow for PURE, Bold Cyan for GOOD (high contrast on green terminal)
                const char* ansi = is_premier ? "\033[1;93m" : ((w.tier == 2) ? "\033[1;33m" : "\033[1;36m");
                printf("%-17s | %-19s | %-21s | %-8s | %-18s | %-16s | %-13s | %s%s\033[0m\n",
                       d_buf, t_buf, lagna_str.c_str(), hora_str.c_str(),
                       tithi_str.c_str(), get_nak_name(w.nak_idx).c_str(), tara_str.c_str(),
                       ansi, grade_str.c_str());
            }
        }

        if (windows.empty()) {
            if (single_day_mode) {
                vector<string> reasons;
                if (diag_wday == diag_total)    reasons.push_back("Inauspicious Weekday (Tue/Sat/Sun)");
                if (diag_tithi > 0)             reasons.push_back("Unsuitable Tithi (Pratipada/Rikta/Shashthi/Ashtami/Amavasya)");
                if (diag_nak > 0)               reasons.push_back("Unsuitable Nakshatra for FD");
                if (diag_tara > 0)              reasons.push_back("Malefic Tara Bala (Vipat/Pratyak/Vadha)");
                if (diag_ash_chandra > 0)       reasons.push_back("Ashtama Chandra (Moon in 8th from Natal Moon)");
                if (diag_8h > 0)                reasons.push_back("8th House Occupied (Failed Ashtama Shuddhi)");
                if (diag_59_mal > 0)            reasons.push_back("Malefic in 5th/9th House from Lagna");
                if (diag_hora > 0 && reasons.empty()) reasons.push_back("No Benefic Hora (Guru/Shukra/Budha/Chandra) overlapped a clean Lagna");
                if (diag_kaala > 0 && reasons.empty()) reasons.push_back("Blocked by Rahu/Yamaganda/Gulika/Dushta Kaala");

                string r_join = "";
                for (size_t ri = 0; ri < reasons.size(); ri++) {
                    if (ri > 0) r_join += "; ";
                    r_join += reasons[ri];
                }

                if (html_mode) {
                    printf("<tr><td colspan='8' style='text-align:center; color:#e74c3c;'><b>No strictly clean FD Muhurat found on %02d/%02d/%04d.</b><br><span style='color:#aaa; font-size:13px;'>Blocking factors: %s. Try full-month scan: muhurat fd %04d %02d</span></td></tr>\n",
                           target_day, target_month, target_year, r_join.c_str(), target_year, target_month);
                } else {
                    printf(" [!] No strictly clean FD Muhurat found on %02d/%02d/%04d.\n", target_day, target_month, target_year);
                    printf("     Blocking factors : %s\n", r_join.c_str());
                    printf("     Suggestion       : Run full-month scan -> muhurat fd %04d %02d\n", target_year, target_month);
                }
            } else {
                if (html_mode) printf("<tr><td colspan='8' style='text-align:center; color:#e74c3c;'>No strictly clean FD Muhurat found in %02d/%04d (try adding '24h').</td></tr>\n", target_month, target_year);
                else           printf(" [!] No strictly clean daytime FD Muhurat found in %02d/%04d. Try adding '24h' for full-day online FD slots.\n", target_month, target_year);
            }
        }

        if (html_mode) {
            printf("</table>\n");
            printf("<p style='font-size:12px; color:#888; margin-top:6px;'>Priority: <b>PURE (5/8/9 Empty)</b> + <b>[Fixed-FD]</b> Lagna + <b>Shukla (Shu)</b> + <b>Guru/Shukra Hora</b>. Every slot is verified free of Rahu Kaal, Yamaganda, Gulika Kaal, Dushta Muhurta, and Ashtama Chandra.</p><br>\n");
        } else {
            printf("------------------------------------------------------------------------------------------------------------------------------------------\n");
            printf("Priority : PURE (5/8/9 Empty) + [Fixed-FD] Lagna + Shukla (Shu) + Guru/Shukra Hora.\n");
            printf("Guarantee: Every listed window is verified free of Rahu Kaal, Yamaganda, Gulika Kaal, Dushta Muhurta, Ashtama Chandra & occupied 8th House.\n");
            printf("==========================================================================================================================================\n");
        }
    }

    void calculate_event_muhurat(string event_type, int target_year, int target_month, int target_day = 0, bool full_24h = false) {
        if (json_mode) return;

        string e_lower = event_type;
        transform(e_lower.begin(), e_lower.end(), e_lower.begin(), ::tolower);

        // Route FD / Deposit requests directly to the dedicated Lagna-Sweeping FD Engine
        if (e_lower == "fd" || e_lower == "deposit" || e_lower == "fixed_deposit" ||
            e_lower == "investment" || e_lower == "savings") {
            calculate_fd_muhurat_lagna_engine(target_year, target_month, target_day, full_24h);
            return;
        }

        vector<int> valid_naks, valid_tithis, valid_days;
        string e_name_en, e_name_te;

        if (e_lower == "marriage" || e_lower == "vivaha") {
            e_name_en = "Marriage / Vivaha"; e_name_te = "వివాహం (మ్యారేజ్)";
            valid_naks   = {3, 4, 9, 11, 12, 14, 16, 18, 20, 25, 26};
            valid_tithis = {1, 2, 4, 6, 9, 10, 12};
            valid_days   = {1, 3, 4, 5};
        }
        else if (e_lower == "house" || e_lower == "griha") {
            e_name_en = "House Warming / Griha Pravesh"; e_name_te = "గృహ ప్రవేశం";
            valid_naks   = {3, 4, 11, 13, 16, 20, 25, 26};
            valid_tithis = {1, 2, 4, 6, 9, 10, 12};
            valid_days   = {1, 3, 4, 5};
        }
        else if (e_lower == "vehicle" || e_lower == "vahana") {
            e_name_en = "Vehicle Purchase"; e_name_te = "వాహన కొనుగోలు (వెహికల్)";
            valid_naks   = {0, 6, 7, 12, 14, 21, 22, 23, 26};
            valid_tithis = {2, 3, 4, 6, 9, 10, 12, 14};
            valid_days   = {0, 1, 3, 4, 5};
        }
        else if (e_lower == "electronics" || e_lower == "tv") {
            e_name_en = "Electronics / Appliances"; e_name_te = "ఎలక్ట్రానిక్స్ & ఉపకరణాలు (TV, Fridge)";
            valid_naks   = {0, 4, 6, 7, 12, 14, 21, 22, 23};
            valid_tithis = {4, 6, 9, 10, 12, 14};
            valid_days   = {0, 1, 3, 4, 5};
        }
        else if (e_lower == "gold" || e_lower == "jewelry") {
            e_name_en = "Gold / Jewelry Purchase"; e_name_te = "బంగారం / ఆభరణాల కొనుగోలు";
            valid_naks   = {0, 3, 4, 7, 12, 13, 14, 16, 22, 23, 26};
            valid_tithis = {0, 1, 2, 4, 6, 9, 10, 12};
            valid_days   = {0, 1, 3, 4, 5};
        }
        else {
            printf("Error: Event type not recognized. Valid options: marriage, house, vehicle, electronics, gold, fd.\n");
            return;
        }

        int natal_mo_nak = static_cast<int>(norm_lon_360(moon_lon) / (40.0 / 3.0)) % 27;
        char scope_lbl[48];
        if (target_day > 0) snprintf(scope_lbl, sizeof(scope_lbl), "%02d/%02d/%04d (Single Day)", target_day, target_month, target_year);
        else                snprintf(scope_lbl, sizeof(scope_lbl), "%02d/%04d (Full Month)", target_month, target_year);

        if (html_mode) {
            printf("<h2 style='margin-top: 20px; margin-bottom: 10px; color: var(--accent);'>%s</h2>",
                   telugu_mode ? "వ్యక్తిగత ముహూర్త శోధన (Personalized Muhurat)" : "Personalized Event Muhurat Scanner");
            printf("<p style='color: #888;'>%s: <b style='color:var(--term-text);'>%s</b> | %s: <b style='color:var(--term-text);'>%s</b></p>",
                   telugu_mode ? "కార్యక్రమం" : "Event", telugu_mode ? e_name_te.c_str() : e_name_en.c_str(),
                   telugu_mode ? "శోధన పరిధి" : "Search Scope", scope_lbl);
            printf("<table class='data-table'><tr><th>%s</th><th>%s</th><th>%s</th><th>%s</th><th>%s</th><th>%s</th></tr>\n",
                   telugu_mode ? "తేదీ" : "Date", telugu_mode ? "వారం" : "Day", telugu_mode ? "తిథి" : "Tithi",
                   telugu_mode ? "నక్షత్రం" : "Star", telugu_mode ? "తారాబలం" : "Tara Bala", telugu_mode ? "శుభ సమయం" : "Best Window (Rahu-Free)");
        } else {
            if (telugu_mode) {
                printf("\n=========================================================================================================================\n");
                printf("=== వ్యక్తిగత ముహూర్త శోధన (PERSONALIZED MUHURAT SCANNER) ===\n");
                printf("కార్యక్రమం  : %s\n", e_name_te.c_str());
                printf("శోధన పరిధి : %s\n", scope_lbl);
                printf("జన్మ నక్షత్రం : %s (తారాబలం ఫిల్టర్ చేయబడింది)\n", get_nak_name(natal_mo_nak).c_str());
                printf("=========================================================================================================================\n");
                printf("%-12s | %-12s | %-20s | %-16s | %-22s | %-22s\n", "తేదీ", "వారం", "తిథి", "నక్షత్రం", "తారాబలం", "శుభ సమయం");
            } else {
                printf("\n=========================================================================================================================\n");
                printf("=== PERSONALIZED EVENT MUHURAT SCANNER ===\n");
                printf("Event Type  : %s\n", e_name_en.c_str());
                printf("Search Scope: %s\n", scope_lbl);
                printf("Natal Star  : %s (Tara Bala Filter Applied)\n", nak_names[natal_mo_nak]);
                printf("=========================================================================================================================\n");
                printf("%-12s | %-12s | %-20s | %-16s | %-22s | %-22s\n", "Date", "Weekday", "Tithi", "Nakshatra", "Tara Bala", "Best Window (Rahu-Free)");
            }
            printf("-------------------------------------------------------------------------------------------------------------------------\n");
        }

        double start_jd = swe_julday(target_year, target_month, 1, 0.0 - location.tz_offset, SE_GREG_CAL);
        int valid_hits = 0;
        static const int rahu_idx[7] = {7, 1, 6, 4, 5, 3, 2};

        int i_start = (target_day > 0) ? (target_day - 1) : 0;
        int i_end   = (target_day > 0) ? target_day       : 31;

        for (int i = i_start; i < i_end; i++) {
            double noon_jd = start_jd + i + (12.0 / 24.0);

            int y, m, d; double jut;
            swe_revjul(noon_jd + (location.tz_offset / 24.0), SE_GREG_CAL, &y, &m, &d, &jut);
            if (m != target_month) break;

            int weekday = static_cast<int>(floor(noon_jd + 1.5)) % 7;

            double xx_sun[6], xx_moon[6]; char serr[256];
            swe_calc_ut(noon_jd, SE_SUN, iflag, xx_sun, serr);
            swe_calc_ut(noon_jd, SE_MOON, iflag, xx_moon, serr);

            double t_angle = norm_lon_360(xx_moon[0] - xx_sun[0]);
            int t_idx = static_cast<int>(t_angle / 12.0) % 30;
            int tithi_15_scale = t_idx % 15;
            int n_idx = static_cast<int>(norm_lon_360(xx_moon[0]) / (40.0 / 3.0)) % 27;

            int tara_idx = (n_idx - natal_mo_nak + 27) % 9;
            bool tara_ok = (tara_idx != 2 && tara_idx != 4 && tara_idx != 6);

            bool day_ok   = std::find(valid_days.begin(), valid_days.end(), weekday) != valid_days.end();
            bool nak_ok   = std::find(valid_naks.begin(), valid_naks.end(), n_idx) != valid_naks.end();
            bool tithi_ok = std::find(valid_tithis.begin(), valid_tithis.end(), tithi_15_scale) != valid_tithis.end();
            if (t_idx == 29) tithi_ok = false; // Strictly block Amavasya

            if (day_ok && nak_ok && tithi_ok && tara_ok) {
                double sunrise_ut, sunset_ut; double geopos[3] = {location.lon, location.lat, 0.0};
                swe_rise_trans(start_jd + i, SE_SUN, NULL, iflag, 769, geopos, 0, 0, &sunrise_ut, serr);
                swe_rise_trans(sunrise_ut + 0.01, SE_SUN, NULL, iflag, 770, geopos, 0, 0, &sunset_ut, serr);

                double daytime = sunset_ut - sunrise_ut;
                double m_len   = daytime / 15.0;
                double k_len   = daytime / 8.0;

                double win_start = sunrise_ut + 7.0 * m_len;
                double win_end   = sunrise_ut + 8.0 * m_len;
                double rahu_end  = sunrise_ut + (rahu_idx[weekday] + 1) * k_len;
                string win_note  = "";

                if (weekday == 3) {
                    win_start = sunrise_ut + 2.0 * k_len;
                    win_end   = sunrise_ut + 3.0 * k_len;
                    win_note  = " (AM)";
                } else if (weekday == 5 && win_start < rahu_end) {
                    win_start = rahu_end;
                    win_note  = " (Post-RK)";
                }

                char date_buf[48];
                snprintf(date_buf, sizeof(date_buf), "%02d/%02d/%04d", d, m, y);
                string ab_window = format_time_only(win_start).substr(0, 5) + " - " + format_time_only(win_end).substr(0, 5) + win_note;

                string paksha_short = telugu_mode ? ((t_idx < 15) ? "శుక్ల" : "కృష్ణ") : ((t_idx < 15) ? "Shu" : "Kri");
                string full_tithi   = get_tithi(t_idx) + " (" + paksha_short + ")";

                string tara_print = get_tara(tara_idx);
                if (!telugu_mode) tara_print = tara_print.substr(0, tara_print.find(" ("));

                if (html_mode) {
                    printf("<tr><td>%s</td><td>%s</td><td>%s</td><td>%s</td><td>%s</td><td>%s</td></tr>\n",
                           date_buf, get_weekday(weekday).c_str(), full_tithi.c_str(), get_nak_name(n_idx).c_str(), tara_print.c_str(), ab_window.c_str());
                } else {
                    printf("%-12s | %-12s | %-20s | %-16s | %-22s | %-22s\n",
                           date_buf, get_weekday(weekday).c_str(), full_tithi.c_str(), get_nak_name(n_idx).c_str(), tara_print.c_str(), ab_window.c_str());
                }
                valid_hits++;
            }
        }

        if (html_mode) {
            if (valid_hits == 0) {
                printf("<tr><td colspan='6' style='text-align:center; color:#e74c3c;'>%s</td></tr>\n",
                       telugu_mode ? "మీ జన్మ నక్షత్రం ఆధారంగా ఈ పరిధిలో అనుకూల ముహూర్తాలు లేవు."
                                   : "No personalized safe Panchang alignments were found for this scope.");
            }
            printf("</table><br>\n");
        } else {
            if (valid_hits == 0) {
                if (telugu_mode) printf("మీ జన్మ నక్షత్రం ఆధారంగా ఈ పరిధిలో %s కొరకు అనుకూల ముహూర్తాలు లేవు.\n", e_name_te.c_str());
                else             printf("Based on your Natal Star, no personalized safe Panchang alignments were found for %s in this scope.\n", e_name_en.c_str());
            }
            printf("=========================================================================================================================\n");
        }
    }
	// =========================================================================
    // DAILY PANCHANG & TIMINGS (RESTORED & ENHANCED)
    // =========================================================================

	void calculate_daily_panchang_transitions(int t_year, int t_month, int t_day) {
        if (json_mode) return;
        double local_midnight_ut = swe_julday(t_year, t_month, t_day, 0.0 - location.tz_offset, SE_GREG_CAL);
        double noon_jd = local_midnight_ut + 0.5;
        int calc_weekday = (int)(floor(noon_jd + 1.5)) % 7; 
        
        if (telugu_mode) {
            printf("\n=== రోజువారీ పంచాంగం (ఖచ్చితమైన ప్రారంభ & ముగింపు సమయాలు) ===\n");
            printf("వారం      : %s\n", get_weekday(calc_weekday).c_str());
            printf("------------------------------------------------------------------------------------------------------------------\n");
            printf("%-15s | %-25s | %-25s | %-25s\n", "అంశం", "పేరు", "ప్రారంభం", "ముగింపు");
        } else {
            printf("\n=== DAILY PANCHANG (EXACT TITHI & NAKSHATRA TIMINGS) ===\n");
            printf("Day       : %s\n", weekdays[calc_weekday]);
            printf("------------------------------------------------------------------------------------------------------------------\n");
            printf("%-15s | %-25s | %-25s | %-25s\n", "Element", "Name", "Starts", "Ends");
        }
        printf("------------------------------------------------------------------------------------------------------------------\n");

        // Helper lambda to sweep backwards and forwards to find exact boundaries
        auto get_element_bounds = [&](double start_jd, int type, int target_idx, double &t_start, double &t_end) {
            double jd = start_jd;
            while (true) {
                jd -= (1.0 / 1440.0); // Step back 1 minute
                double xx_s[6], xx_m[6]; char serr[256];
                swe_calc_ut(jd, SE_MOON, iflag, xx_m, serr);
                int idx;
                if (type == 0) {
                    swe_calc_ut(jd, SE_SUN, iflag, xx_s, serr);
                    idx = (int)(fmod((xx_m[0] - xx_s[0] + 360.0), 360.0) / 12.0);
                } else {
                    idx = (int)(xx_m[0] / (360.0 / 27.0));
                }
                if (idx != target_idx) { t_start = jd + (1.0 / 1440.0); break; }
            }
            jd = start_jd;
            while (true) {
                jd += (1.0 / 1440.0); // Step forward 1 minute
                double xx_s[6], xx_m[6]; char serr[256];
                swe_calc_ut(jd, SE_MOON, iflag, xx_m, serr);
                int idx;
                if (type == 0) {
                    swe_calc_ut(jd, SE_SUN, iflag, xx_s, serr);
                    idx = (int)(fmod((xx_m[0] - xx_s[0] + 360.0), 360.0) / 12.0);
                } else {
                    idx = (int)(xx_m[0] / (360.0 / 27.0));
                }
                if (idx != target_idx) { t_end = jd; break; }
            }
        };

        // Sweep Tithis touching the current day
        double current_scan_jd = local_midnight_ut;
        while (current_scan_jd < local_midnight_ut + 1.0) {
            double xx_s[6], xx_m[6]; char serr[256];
            swe_calc_ut(current_scan_jd, SE_SUN, iflag, xx_s, serr);
            swe_calc_ut(current_scan_jd, SE_MOON, iflag, xx_m, serr);
            int t_idx = (int)(fmod((xx_m[0] - xx_s[0] + 360.0), 360.0) / 12.0);
            
            double t_start, t_end;
            get_element_bounds(current_scan_jd, 0, t_idx, t_start, t_end);
            string name = get_tithi(t_idx) + " (" + get_paksha(t_idx).substr(0,3) + ")";
            printf("%-15s | %-25s | %-25s | %-25s\n", telugu_mode ? "తిథి" : "Tithi", name.c_str(), jd_to_string(t_start).c_str(), jd_to_string(t_end).c_str());
            
            current_scan_jd = t_end + (2.0 / 1440.0); // jump to next phase
        }

        // Sweep Nakshatras touching the current day
        current_scan_jd = local_midnight_ut;
        while (current_scan_jd < local_midnight_ut + 1.0) {
            double xx_m[6]; char serr[256];
            swe_calc_ut(current_scan_jd, SE_MOON, iflag, xx_m, serr);
            int n_idx = (int)(xx_m[0] / (360.0 / 27.0));
            
            double t_start, t_end;
            get_element_bounds(current_scan_jd, 1, n_idx, t_start, t_end);
            printf("%-15s | %-25s | %-25s | %-25s\n", telugu_mode ? "నక్షత్రం" : "Nakshatra", get_nak_name(n_idx).c_str(), jd_to_string(t_start).c_str(), jd_to_string(t_end).c_str());
            
            current_scan_jd = t_end + (2.0 / 1440.0); // jump to next phase
        }
        printf("------------------------------------------------------------------------------------------------------------------\n");
    }	
	
	void calculate_daily_lagnas(int year, int month, int day) {
        printf("\n=== DAILY LAGNA & NAKSHATRA PADA TRANSITIONS ===\n");
        printf("------------------------------------------------------------------------------------------\n");
        double jd_start = swe_julday(year, month, day, 0.0 - location.tz_offset, SE_GREG_CAL);
        int current_rashi = -1, current_pada_abs = -1; 
        vector<Transition> transitions;

        for (int i = 0; i <= 86400; i += 60) { 
            double jd = jd_start + (i / 86400.0); double cusps[13], ascmc[10];
            swe_houses_ex(jd, iflag, location.lat, location.lon, 'P', cusps, ascmc);
            double lagna = ascmc[0];
            
            int rashi_idx = (int)(lagna / 30.0);
            int pada_abs = (int)(lagna / ((360.0/27.0)/4.0)); // Tracking exact Pada boundary

            if (rashi_idx != current_rashi || pada_abs != current_pada_abs) {
                int y, mo, d; double jut; swe_revjul(jd + (location.tz_offset / 24.0), SE_GREG_CAL, &y, &mo, &d, &jut);
                int h = (int)jut; int m = (int)((jut - h) * 60.0); int s = (int)round((((jut - h) * 60.0) - m) * 60.0);
                if (s >= 60) { s -= 60; m += 1; } if (m >= 60) { m -= 60; h += 1; } if (h >= 24) { h -= 24; }
                
                int nak_idx = (int)(lagna / (360.0 / 27.0));
                int pada = (int)((lagna - (nak_idx * (360.0 / 27.0))) / ((360.0 / 27.0) / 4.0)) + 1;
                
                transitions.push_back({rashi_idx, nak_idx, pada, h, m, s, (rashi_idx != current_rashi)});
                current_rashi = rashi_idx; current_pada_abs = pada_abs;
            }
        }
        
        printf("%-15s | %-20s | %-10s | %-10s\n", "Lagna", "Nakshatra-Pada", "Begins", "Ends");
        printf("------------------------------------------------------------------------------------------\n");
        for (size_t i = 0; i < transitions.size(); i++) {
            char ends[20];
            if (i + 1 < transitions.size()) snprintf(ends, sizeof(ends), "%02d:%02d:%02d", transitions[i+1].h, transitions[i+1].m, transitions[i+1].s);
            else snprintf(ends, sizeof(ends), "23:59:59");
            
            char nak_pada[32];
            snprintf(nak_pada, sizeof(nak_pada), "%s %d", nak_names[transitions[i].nak_idx], transitions[i].pada);
            printf("%-15s | %-20s | %02d:%02d:%02d   | %-10s\n", rashi_names[transitions[i].rashi_idx], nak_pada, transitions[i].h, transitions[i].m, transitions[i].s, ends);
        }
    }
	// =========================================================================
    // KRISHNAMURTI PADDHATI (KP) AUTOMATION
    // =========================================================================

    void calculate_kp() {
        if (json_mode) return;
        double nak_size = 360.0 / 27.0;
        
        auto get_sublord = [&](double lon) {
            int n_idx = (int)(lon / nak_size); int l_idx = n_idx % 9;
            double p_deg = lon - (n_idx * nak_size); double c_pos = 0.0;
            for (int i = 0; i < 9; i++) {
                int sl_idx = (l_idx + i) % 9; double sl_size = (dasha_years[sl_idx] / 120.0) * nak_size;
                c_pos += sl_size; if (p_deg < c_pos) return sl_idx;
            } return l_idx;
        };

        // Map Dasha array indices (Ke, Ve, Su...) to our standard planet indices (1=Sun, 2=Moon...)
        int dasha_to_planet_idx[] = {9, 6, 1, 2, 3, 8, 5, 7, 4}; 

        auto get_houses_string = [&](int p_idx) {
            int placed_h = (planet_rashis[p_idx] - planet_rashis[0] + 12) % 12 + 1;
            string res = to_string(placed_h);
            
            if (p_idx >= 1 && p_idx <= 7) { // Exclude Rahu/Ketu from standard lordship
                for (int h = 1; h <= 12; h++) {
                    int rashi_of_house = (planet_rashis[0] + h - 1) % 12;
                    if (rashi_lords[rashi_of_house] == string(p_names_full[p_idx])) {
                        if (h != placed_h) res += "," + to_string(h);
                    }
                }
            }
            return res;
        };

        printf("\n=== KRISHNAMURTI PADDHATI (KP) PLANETARY DETAILS ===\n");
        printf("--------------------------------------------------------------------------------\n");
        printf("%-9s | %-15s | %-10s | %-10s | %-10s\n", "Graha", "Longitude", "Rasi Lord", "Star Lord", "Sub Lord");
        printf("--------------------------------------------------------------------------------\n");
        for (int i = 0; i < 10; i++) {
            double lon = planet_lons[i]; int r_lord = (int)(lon / 30.0);
            int n_lord = ((int)(lon / nak_size)) % 9; int s_lord = get_sublord(lon);
            printf("%-9s | %-15s | %-10s | %-10s | %-10s\n", p_names_full[i], format_dms(lon).c_str(), rashi_lords[r_lord], dasha_lords[n_lord], dasha_lords[s_lord]);
        }
        
        printf("\n[KP SYNTHESIS: STAR LORD RESULTS & SUB LORD OUTCOMES]\n");
        for (int i = 1; i <= 9; i++) {
            double lon = planet_lons[i];
            int n_lord = ((int)(lon / nak_size)) % 9; 
            int s_lord = get_sublord(lon);
            
            int sl_p_idx = dasha_to_planet_idx[n_lord];
            int sub_p_idx = dasha_to_planet_idx[s_lord];
            
            printf("  - %s:\n", p_names_full[i]);
            printf("    * Offers the results of Star Lord %s (Signifying Houses: %s)\n", p_names_full[sl_p_idx], get_houses_string(sl_p_idx).c_str());
            printf("    * Final Outcome decided by Sub Lord %s (Signifying Houses: %s)\n", p_names_full[sub_p_idx], get_houses_string(sub_p_idx).c_str());
        }
        printf("--------------------------------------------------------------------------------\n");
    }

    void calculate_daily_horas(int t_year, int t_month, int t_day) {
        if (json_mode) return;
        double sunrise_ut, sunset_ut, next_sunrise_ut; double geopos[3] = {location.lon, location.lat, 0.0}; char serr[256];
        double local_midnight_ut = swe_julday(t_year, t_month, t_day, 0.0 - location.tz_offset, SE_GREG_CAL);
        swe_rise_trans(local_midnight_ut, SE_SUN, NULL, iflag, 769, geopos, 0, 0, &sunrise_ut, serr);
        swe_rise_trans(sunrise_ut + 0.01, SE_SUN, NULL, iflag, 770, geopos, 0, 0, &sunset_ut, serr);
        swe_rise_trans(sunset_ut + 0.01, SE_SUN, NULL, iflag, 769, geopos, 0, 0, &next_sunrise_ut, serr);

        int weekday = (int)(floor(swe_julday(t_year, t_month, t_day, 12.0, SE_GREG_CAL) + 1.5)) % 7; 
        int hora_seq[] = {0, 5, 3, 1, 6, 4, 2}; int day_lord_idx = 0;
        for (int i=0; i<7; i++) { if (hora_seq[i] == weekday) day_lord_idx = i; }
        const char* p_names[] = {"Surya", "Chandra", "Mangal", "Budha", "Guru", "Shukra", "Shani"};

        double day_hora = (sunset_ut - sunrise_ut) / 12.0;
        double night_hora = (next_sunrise_ut - sunset_ut) / 12.0;

        printf("\n=== 24 PLANETARY HORAS ===\n");
        printf("-----------------------------------------------------------------\n");
        printf("%-5s | %-10s | %-10s | %-10s\n", "Hora", "Lord", "Starts", "Ends");
        printf("-----------------------------------------------------------------\n");
        for (int i = 0; i < 24; i++) {
            int h_lord = hora_seq[(day_lord_idx + i) % 7];
            double h_start = (i < 12) ? sunrise_ut + (i * day_hora) : sunset_ut + ((i - 12) * night_hora);
            double h_end = (i < 12) ? sunrise_ut + ((i + 1) * day_hora) : sunset_ut + ((i - 11) * night_hora);
            char h_num[10]; snprintf(h_num, sizeof(h_num), "%d", i + 1);
            printf("%-5s | %-10s | %-10s | %-10s\n", h_num, p_names[h_lord], format_time_only(h_start).c_str(), format_time_only(h_end).c_str());
            if (i == 11) printf("--------------------- Sunset ------------------------------------\n");
        }
        printf("-----------------------------------------------------------------\n");
    }

    void calculate_varsha_masa(int& v_lord, int& m_lord) {
        char serr[256]; double xx[6]; double search_jd = tjd_ut - 365.0; double aries_ingress_jd = 0;
        for (int i = 0; i < 400; i++) {
            swe_calc_ut(search_jd + i, SE_SUN, iflag, xx, serr);
            if (xx[0] > 330.0 || xx[0] < 30.0) { 
                double prev_xx[6]; swe_calc_ut(search_jd + i - 1, SE_SUN, iflag, prev_xx, serr);
                if (prev_xx[0] > 345.0 && xx[0] < 15.0) { 
                    double low = search_jd + i - 1, high = search_jd + i;
                    for (int iter=0; iter<20; iter++) {
                        double mid = (low+high)/2.0; swe_calc_ut(mid, SE_SUN, iflag, xx, serr);
                        if (xx[0] > 180.0) low = mid; else high = mid; 
                    }
                    aries_ingress_jd = (low+high)/2.0; break;
                }
            }
        }
        if (aries_ingress_jd > 0) {
            double local_ingress = aries_ingress_jd + (location.tz_offset / 24.0);
            int v_day = (int)(floor(local_ingress + 1.5)) % 7;
            int day_to_planet[] = {0, 1, 2, 3, 4, 5, 6}; v_lord = day_to_planet[v_day];

            int current_solar_month = (int)(sun_lon / 30.0); double target_deg = current_solar_month * 30.0;
            double m_low = tjd_ut - 35.0, m_high = tjd_ut;
            for (int iter=0; iter<30; iter++) {
                 double mid = (m_low+m_high)/2.0; swe_calc_ut(mid, SE_SUN, iflag, xx, serr);
                 double dist = xx[0] - target_deg; if (dist < 0) dist += 360.0;
                 if (dist > 180.0) m_low = mid; else m_high = mid;
            }
            double month_ingress_jd = (m_low+m_high)/2.0;
            double local_month_ingress = month_ingress_jd + (location.tz_offset / 24.0);
            int m_day = (int)(floor(local_month_ingress + 1.5)) % 7; m_lord = day_to_planet[m_day];
        }
    }

	void calculate_aspects() {
        if (json_mode) return;
        // Fixed index alignment: 0 = Asc, 1..9 = Sun..Ketu (matches planet_rashis[0..9])
        const char* s_names[] = {"Asc", "Su", "Mo", "Ma", "Me", "Ju", "Ve", "Sa", "Ra", "Ke"};
        printf("\n=== PLANETARY ASPECTS (GRAHA DRISHTI) ===\n");
        printf("--------------------------------------------------------------------------------\n");
        printf("%-8s | %-5s | %-25s | %-30s\n", "Graha", "Pos", "Aspects Signs", "Aspects Planets/Asc");
        printf("--------------------------------------------------------------------------------\n");
        for (int i = 1; i <= 9; i++) {
            vector<int> a_rashis; int r = planet_rashis[i];
            a_rashis.push_back((r + 6) % 12);
            if (i == 3) { a_rashis.push_back((r + 3) % 12); a_rashis.push_back((r + 7) % 12); } 
            else if (i == 5 || i == 8 || i == 9) { a_rashis.push_back((r + 4) % 12); a_rashis.push_back((r + 8) % 12); } 
            else if (i == 7) { a_rashis.push_back((r + 2) % 12); a_rashis.push_back((r + 9) % 12); }
            sort(a_rashis.begin(), a_rashis.end());
            string s_str = "", p_str = "";
            for (size_t j = 0; j < a_rashis.size(); j++) {
                s_str += short_rashi[a_rashis[j]]; if (j < a_rashis.size() - 1) s_str += ", ";
                for (int p = 0; p < 10; p++) { if (p != i && planet_rashis[p] == a_rashis[j]) { p_str += s_names[p]; p_str += " "; } }
            }
            if (p_str == "") p_str = "-";
            printf("%-8s | %-5s | %-25s | %-30s\n", p_names_full[i], short_rashi[r], s_str.c_str(), p_str.c_str());
        }
        printf("--------------------------------------------------------------------------------\n");
    }

        void calculate_shodashvarga() {
        if (json_mode) return;
        int vargas[] = {1, 2, 3, 4, 7, 9, 10, 11, 12, 16, 20, 24, 27, 30, 40, 45, 60};
        printf("\n=== DIVISIONAL CHARTS (INCLUDING D11 RUDRAMSHA) ===\n");
        printf("----------------------------------------------------------------------------------------------------------------------------\n");
        printf("%-7s | D1  | D2  | D3  | D4  | D7  | D9  | D10 | D11 | D12 | D16 | D20 | D24 | D27 | D30 | D40 | D45 | D60\n", "Graha");
        printf("----------------------------------------------------------------------------------------------------------------------------\n");
        for(int p = 0; p < 10; p++) {
            printf("%-7s | ", p_names_full[p]);
            for(int v = 0; v < 17; v++) {
                int sign_idx = get_varga(vargas[v], planet_lons[p]);
                printf("%-3s | ", short_rashi[sign_idx]);
            }
            printf("\n");
        }
        printf("----------------------------------------------------------------------------------------------------------------------------\n");
    }

	void calculate_ashtakavarga(bool silent = false) {
        if (json_mode) return;
        const string av_masks[7][8] = {
            {"110100111110", "001001000110", "110100111110", "001011001111", "000011001010", "000001100001", "110100111110", "001101000111"},
            {"001001110110", "101001100110", "011011001110", "101110110110", "100100110111", "001110101110", "001011000010", "001001000110"},
            {"001011000110", "001001000010", "110100110110", "001011000010", "000001000111", "000001010011", "100100111110", "101001000110"},
            {"000011001011", "010101010110", "110100111110", "101011001111", "000001010011", "111110011010", "110100111110", "110101010110"},
            {"111100111110", "010010101010", "110100110110", "110111001110", "111100110110", "010011001110", "001011000001", "110111101110"},
            {"000000010011", "111110011011", "001011001011", "001011001010", "000010011110", "111110011110", "001110011110", "111110011010"},
            {"110100110110", "001001000010", "001011000111", "000001011111", "000011000011", "000001000011", "001011000010", "101101000110"}
        };
        
        memset(sav_scores, 0, sizeof(sav_scores));
        memset(bav_scores, 0, sizeof(bav_scores));

        for (int target = 0; target < 7; target++) {
            for (int source = 0; source < 8; source++) {
                int pr_idx = (source == 7) ? 0 : source + 1;
                int source_rashi = planet_rashis[pr_idx]; 
                
                for (int house_offset = 0; house_offset < 12; house_offset++) {
                    if (av_masks[target][source][house_offset] == '1') {
                        int dest_rashi = (source_rashi + house_offset) % 12;
                        bav_scores[target][dest_rashi]++; 
                        sav_scores[dest_rashi]++;
                    }
                }
            }
        }
        av_calculated = true;

        if (!silent) {
            if (html_mode) {
                printf("<h2 style='margin-top: 30px; margin-bottom: 10px; color: var(--accent);'>%s</h2>", telugu_mode ? "అష్టకవర్గ (Ashtakavarga BAV/SAV)" : "Ashtakavarga (BAV & SAV Totals)");
                printf("<table class='data-table'><tr><th>%s</th><th>Su</th><th>Mo</th><th>Ma</th><th>Me</th><th>Ju</th><th>Ve</th><th>Sa</th><th>SAV Total</th></tr>", telugu_mode ? "రాశి" : "Rashi");
                for (int r = 0; r < 12; r++) {
                    printf("<tr><td>%s</td><td>%d</td><td>%d</td><td>%d</td><td>%d</td><td>%d</td><td>%d</td><td>%d</td><td><b style='color:var(--accent);'>%d</b></td></tr>", 
                           telugu_mode ? get_rashi_name(r).c_str() : rashi_names[r], 
                           bav_scores[0][r], bav_scores[1][r], bav_scores[2][r], bav_scores[3][r], bav_scores[4][r], bav_scores[5][r], bav_scores[6][r], sav_scores[r]);
                }
                printf("</table>\n");
            } else {
                printf("\n=== ASHTAKAVARGA (BAV & SAV TOTALS) ===\n");
                printf("----------------------------------------------------------------------\n");
                printf("%-10s | %-2s | %-2s | %-2s | %-2s | %-2s | %-2s | %-2s | %-9s\n", "Rashi", "Su", "Mo", "Ma", "Me", "Ju", "Ve", "Sa", "SAV Total");
                printf("----------------------------------------------------------------------\n");
                for (int r = 0; r < 12; r++) {
                    printf("%-10s | %2d | %2d | %2d | %2d | %2d | %2d | %2d |    %3d\n", telugu_mode ? get_rashi_name(r).c_str() : rashi_names[r], bav_scores[0][r], bav_scores[1][r], bav_scores[2][r], bav_scores[3][r], bav_scores[4][r], bav_scores[5][r], bav_scores[6][r], sav_scores[r]);
                }
                printf("----------------------------------------------------------------------\n");
            }
        }
    }
    void calculate_panchang() {
        if (json_mode) return;
        double tithi_angle = fmod((moon_lon - sun_lon + 360.0), 360.0);
        int tithi_index = (int)(tithi_angle / 12.0); 
        string paksha = (tithi_index < 15) ? "Shukla Paksha" : "Krishna Paksha";
        double yoga_angle = fmod((moon_lon + sun_lon), 360.0);
        int yoga_index = (int)(yoga_angle / (10.0 / 3.0 * 4.0)); 
        printf("\n=== GEOMETRIC PANCHANG ===\n");
        printf("Tithi     : %s (%s)\n", tithi_names[tithi_index], paksha.c_str());
        printf("Yoga      : %s\n", yoga_names[yoga_index]);
        printf("----------------------------------------------------------------------------------------------------\n");
    }

string get_hindu_festivals(double jd_ut) {
        // Approximate Sunrise time (Local 6:00 AM) to check active Tithi
        double jd_sunrise = jd_ut - (location.tz_offset / 24.0) + (6.0 / 24.0);

        double xx_sun[6], xx_moon[6]; char serr[256];
        swe_calc_ut(jd_sunrise, SE_SUN, iflag, xx_sun, serr);
        swe_calc_ut(jd_sunrise, SE_MOON, iflag, xx_moon, serr);
        
        double sun_lon = xx_sun[0];
        double moon_lon = xx_moon[0];
        
        int base_t_idx = (int)(fmod(moon_lon - sun_lon + 360.0, 360.0) / 12.0);
        int tithi_num = base_t_idx + 1; // 1 to 30

        // Helper: Binary Search to find Exact Start & End of the Festival's Tithi
        auto get_tithi_times = [&]() {
            double t_start = jd_sunrise;
            while(true) {
                t_start -= 0.1;
                swe_calc_ut(t_start, SE_SUN, iflag, xx_sun, serr);
                swe_calc_ut(t_start, SE_MOON, iflag, xx_moon, serr);
                int t = (int)(fmod(xx_moon[0] - xx_sun[0] + 360.0, 360.0) / 12.0);
                if (t != base_t_idx) { t_start += 0.1; break; }
            }
            double low = t_start - 0.1, high = t_start;
            for(int i=0; i<20; i++){
                double mid = (low+high)/2.0;
                swe_calc_ut(mid, SE_SUN, iflag, xx_sun, serr);
                swe_calc_ut(mid, SE_MOON, iflag, xx_moon, serr);
                if ((int)(fmod(xx_moon[0] - xx_sun[0] + 360.0, 360.0) / 12.0) == base_t_idx) high = mid;
                else low = mid;
            }
            double exact_start = high;

            double t_end = jd_sunrise;
            while(true) {
                t_end += 0.1;
                swe_calc_ut(t_end, SE_SUN, iflag, xx_sun, serr);
                swe_calc_ut(t_end, SE_MOON, iflag, xx_moon, serr);
                int t = (int)(fmod(xx_moon[0] - xx_sun[0] + 360.0, 360.0) / 12.0);
                if (t != base_t_idx) { t_end -= 0.1; break; }
            }
            low = t_end; high = t_end + 0.1;
            for(int i=0; i<20; i++){
                double mid = (low+high)/2.0;
                swe_calc_ut(mid, SE_SUN, iflag, xx_sun, serr);
                swe_calc_ut(mid, SE_MOON, iflag, xx_moon, serr);
                if ((int)(fmod(xx_moon[0] - xx_sun[0] + 360.0, 360.0) / 12.0) == base_t_idx) low = mid;
                else high = mid;
            }
            double exact_end = low;

            // Formatter closure
            auto fmt = [&](double jd) {
                int y,m,d; double jut; swe_revjul(jd + (location.tz_offset / 24.0), SE_GREG_CAL, &y,&m,&d,&jut);
                int hr = (int)jut; int min = (int)((jut - hr) * 60.0);
                char buf[32]; snprintf(buf, sizeof(buf), "%02d:%02d (%02d/%02d)", hr, min, d, m);
                return string(buf);
            };
            
            return " [Active: " + fmt(exact_start) + " to " + fmt(exact_end) + "]";
        };

        string t_times = get_tithi_times();

        // 2. SOLAR MONTH CALCULATION (For Solar Festivals)
        int solar_month = (int)(sun_lon / 30.0);
        
        // 3. LUNAR MONTH CALCULATION (Amanta System)
        double tithi_deg = fmod(moon_lon - sun_lon + 360.0, 360.0);
        double days_since_amavasya = tithi_deg / 12.190749;
        double sun_at_amavasya = fmod(sun_lon - (days_since_amavasya * 0.9856) + 360.0, 360.0);
        int amavasya_rashi = (int)(sun_at_amavasya / 30.0);
        int lunar_month = (amavasya_rashi + 1) % 12 + 1;

        vector<string> f_list;

        // Solar Event: Makar Sankranti
        if (solar_month == 9 && (sun_lon >= 270.0 && sun_lon <= 271.0)) {
            double s_low = jd_sunrise - 2.0, s_high = jd_sunrise + 2.0;
            for(int i=0; i<40; i++){
                double s_mid = (s_low+s_high)/2.0;
                swe_calc_ut(s_mid, SE_SUN, iflag, xx_sun, serr);
                if (xx_sun[0] < 270.0 && xx_sun[0] > 260.0) s_low = s_mid;
                else s_high = s_mid;
            }
            auto fmt = [&](double jd) {
                int y,m,d; double jut; swe_revjul(jd + (location.tz_offset / 24.0), SE_GREG_CAL, &y,&m,&d,&jut);
                int hr = (int)jut; int min = (int)((jut - hr) * 60.0);
                char buf[32]; snprintf(buf, sizeof(buf), "%02d:%02d (%02d/%02d)", hr, min, d, m);
                return string(buf);
            };
            string st = " [Solar Transit Peak: " + fmt(s_high) + "]";
            f_list.push_back((telugu_mode ? "మకర సంక్రాంతి / పొంగల్" : "Makar Sankranti / Pongal") + st);
        }

        // Luni-Solar Observances
        if (lunar_month == 1 && tithi_num == 1)  f_list.push_back((telugu_mode ? "ఉగాది పండుగ" : "Ugadi / Gudi Padwa") + t_times);
        if (lunar_month == 1 && tithi_num == 9)  f_list.push_back((telugu_mode ? "శ్రీరామ నవమి" : "Sri Rama Navami") + t_times);
        if (lunar_month == 2 && tithi_num == 3)  f_list.push_back((telugu_mode ? "అక్షయ తృతీయ" : "Akshaya Tritiya") + t_times);
        if (lunar_month == 5 && tithi_num == 15) f_list.push_back((telugu_mode ? "రాఖీ పౌర్ణమి" : "Raksha Bandhan") + t_times);
        if (lunar_month == 5 && tithi_num == 23) f_list.push_back((telugu_mode ? "కృష్ణాష్టమి" : "Sri Krishna Janmashtami") + t_times);
        if (lunar_month == 6 && tithi_num == 4)  f_list.push_back((telugu_mode ? "వినాయక చవితి" : "Ganesh Chaturthi") + t_times);
        if (lunar_month == 7 && tithi_num == 10) f_list.push_back((telugu_mode ? "విజయ దశమి (దసరా)" : "Vijaya Dashami (Dussehra)") + t_times);
        if (lunar_month == 7 && tithi_num == 30) f_list.push_back((telugu_mode ? "దీపావళి పండుగ" : "Deepavali (Diwali)") + t_times);
        if (lunar_month == 8 && tithi_num == 15) f_list.push_back((telugu_mode ? "కార్తీక పౌర్ణమి" : "Kartika Purnima") + t_times);
        if (lunar_month == 9 && tithi_num == 11) f_list.push_back((telugu_mode ? "వైకుంఠ ఏకాదశి" : "Vaikuntha Ekadashi") + t_times);
        if (lunar_month == 11 && tithi_num == 29) f_list.push_back((telugu_mode ? "మహా శివరాత్రి" : "Maha Shivaratri") + t_times);
        if (lunar_month == 12 && tithi_num == 15) f_list.push_back((telugu_mode ? "హోలీ పండుగ" : "Holi") + t_times);

        if (tithi_num == 11) f_list.push_back((telugu_mode ? "శుక్ల ఏకాదశి" : "Shukla Ekadashi") + t_times);
        if (tithi_num == 26) f_list.push_back((telugu_mode ? "కృష్ణ ఏకాదశి" : "Krishna Ekadashi") + t_times);
        if (tithi_num == 13 || tithi_num == 28) f_list.push_back((telugu_mode ? "ప్రదోషం" : "Pradosham") + t_times);
        if (tithi_num == 19) f_list.push_back((telugu_mode ? "సంకటహర చతుర్థి" : "Sankashti Chaturthi") + t_times);
        if (tithi_num == 15) f_list.push_back((telugu_mode ? "పౌర్ణమి" : "Purnima") + t_times);
        if (tithi_num == 30) f_list.push_back((telugu_mode ? "అమావాస్య" : "Amavasya") + t_times);

        string final_str = "";
        for (size_t i = 0; i < f_list.size(); i++) {
            final_str += f_list[i];
            if (i < f_list.size() - 1) final_str += "\n                           "; // 27 spaces for clean CLI alignment
        }
        return final_str;
    }

void calculate_target_panchang(int t_year, int t_month, int t_day, int t_hour, int t_min, int t_sec, bool use_current_date) {
        if (json_mode) return;
        
        double trans_jd;
        int p_y = t_year, p_m = t_month, p_d = t_day, p_h = t_hour, p_min = t_min, p_s = t_sec;
        
        if (use_current_date) {
            time_t t = time(nullptr); tm* now_utc = gmtime(&t);
            double ut_dec = now_utc->tm_hour + (now_utc->tm_min / 60.0) + (now_utc->tm_sec / 3600.0);
            trans_jd = swe_julday(now_utc->tm_year + 1900, now_utc->tm_mon + 1, now_utc->tm_mday, ut_dec, SE_GREG_CAL);
            int y, m, d; double jut; swe_revjul(trans_jd + (location.tz_offset / 24.0), SE_GREG_CAL, &y, &m, &d, &jut);
            p_y = y; p_m = m; p_d = d; p_h = (int)jut; p_min = (int)((jut - p_h) * 60.0); p_s = (int)round((((jut - p_h) * 60.0) - p_min) * 60.0);
        } else {
            double ut_dec = t_hour + (t_min / 60.0) + (t_sec / 3600.0) - location.tz_offset;
            trans_jd = swe_julday(t_year, t_month, t_day, ut_dec, SE_GREG_CAL);
        }

        double xx_su[6], xx_mo[6]; char serr[256];
        swe_calc_ut(trans_jd, SE_SUN, iflag, xx_su, serr);
        swe_calc_ut(trans_jd, SE_MOON, iflag, xx_mo, serr);

        double t_su = xx_su[0];
        double t_mo = xx_mo[0];

        // 1. Calculate Exact Tithi
        double tithi_angle = fmod((t_mo - t_su + 360.0), 360.0);
        int tithi_index = (int)(tithi_angle / 12.0); 
        string paksha = (tithi_index < 15) ? (telugu_mode ? "శుక్ల పక్షం" : "Shukla") : (telugu_mode ? "కృష్ణ పక్షం" : "Krishna");
        
        // 2. Calculate Exact Yoga
        double yoga_angle = fmod((t_mo + t_su), 360.0);
        int yoga_index = (int)(yoga_angle / (10.0 / 3.0 * 4.0)); 

        // 3. Calculate Exact Nakshatra & Pada
        int nak_index = (int)(t_mo / (360.0 / 27.0));
        int pada = (int)((t_mo - (nak_index * (360.0 / 27.0))) / ((360.0 / 27.0) / 4.0)) + 1;

        // 4. Calculate Weekday (Vara)
        double noon_jd = swe_julday(p_y, p_m, p_d, 12.0, SE_GREG_CAL);
        int calc_weekday = (int)(floor(noon_jd + 1.5)) % 7; 

        // --- PRINT THE EXACT MOMENT PANCHANG ---
        if (html_mode) {
            printf("<h2 style='margin-top: 20px; color: var(--accent); border-bottom: 1px solid var(--border); padding-bottom: 5px;'>%s %02d/%02d/%04d %02d:%02d:%02d</h2>", 
                   telugu_mode ? "పంచాంగం (Panchang) -" : "EXACT PANCHANG FOR", p_d, p_m, p_y, p_h, p_min, p_s);
            printf("<div style='background: #1e1e24; padding: 15px; border-radius: 6px; border: 1px solid var(--border); margin-bottom: 20px;'>");
            printf("<table style='width:100%%; text-align:left; border-collapse:collapse; font-size: 14px;'>");
            printf("<tr><td style='padding:8px 0; color:#888; border-bottom: 1px solid #333; width: 40%%;'>%s</td><td style='padding:8px 0; color:#fff; border-bottom: 1px solid #333;'>%s</td></tr>", 
                   telugu_mode ? "వారం (Vara):" : "Vara (Weekday):", get_weekday(calc_weekday).c_str());
            printf("<tr><td style='padding:8px 0; color:#888; border-bottom: 1px solid #333;'>%s</td><td style='padding:8px 0; color:#fff; border-bottom: 1px solid #333;'>%s (%s)</td></tr>", 
                   telugu_mode ? "తిథి (Tithi):" : "Tithi:", get_tithi(tithi_index).c_str(), paksha.c_str());
            printf("<tr><td style='padding:8px 0; color:#888; border-bottom: 1px solid #333;'>%s</td><td style='padding:8px 0; color:#fff; border-bottom: 1px solid #333;'>%s (Pada %d)</td></tr>", 
                   telugu_mode ? "నక్షత్రం (Nakshatra):" : "Nakshatra:", get_nak_name(nak_index).c_str(), pada);
            printf("<tr><td style='padding:8px 0; color:#888;'>%s</td><td style='padding:8px 0; color:#fff;'>%s</td></tr>", 
                   telugu_mode ? "యోగం (Yoga):" : "Yoga:", get_yoga(yoga_index).c_str());
            printf("</table></div>\n");
        } else {
            if (telugu_mode) {
                printf("\n=== పంచాంగం (PANCHANG) %02d/%02d/%04d %02d:%02d:%02d ===\n", p_d, p_m, p_y, p_h, p_min, p_s);
                printf("వారం (Vara)       : %s\n", get_weekday(calc_weekday).c_str());
                printf("తిథి (Tithi)      : %s (%s)\n", get_tithi(tithi_index).c_str(), paksha.c_str());
                printf("నక్షత్రం (Nakshatra): %s (%dవ పాదం)\n", get_nak_name(nak_index).c_str(), pada);
                printf("యోగం (Yoga)       : %s\n", get_yoga(yoga_index).c_str());
            } else {
                printf("\n=== EXACT PANCHANG FOR %02d/%02d/%04d %02d:%02d:%02d ===\n", p_d, p_m, p_y, p_h, p_min, p_s);
                printf("Vara (Weekday)    : %s\n", weekdays[calc_weekday]);
                printf("Tithi             : %s (%s)\n", tithi_names[tithi_index], paksha.c_str());
                printf("Nakshatra         : %s (Pada %d)\n", nak_names[nak_index], pada);
                printf("Yoga              : %s\n", yoga_names[yoga_index]);
            }
            printf("----------------------------------------------------------------------------------------------------\n");
        }
		
		// Fetch festivals for this specific JD
        string festivals_today = get_hindu_festivals(trans_jd);
        
        // Print them if any exist
        if (!festivals_today.empty()) {
            if (html_mode) {
                printf("<p style='color: #f1c40f; font-weight: bold;'>🎉 %s: <br><span style='color: #fff; font-weight: normal; margin-left: 20px;'>%s</span></p>\n", 
                       telugu_mode ? "పండుగ / వ్రతం" : "Festivals / Observances", festivals_today.c_str());
            } else {
                // Formatting ensures the white text pops brightly against the yellow prefix
                printf("\033[1;33m🎉 %s: \033[1;37m%s\033[0m\n", 
                       telugu_mode ? "పండుగ / వ్రతం" : "Festivals / Observances", festivals_today.c_str());
            }
            if (!html_mode) printf("----------------------------------------------------------------------------------------------------\n");
        }

        // --- INVOKE THE DAILY SWEEPERS FOR FULL DETAILS ---
        calculate_muhurat(p_y, p_m, p_d, true);
        calculate_daily_panchang_transitions(p_y, p_m, p_d);
    }
	
void calculate_dasha_balance() {
        if (json_mode) return;
        double nak_size = 360.0 / 27.0; 
        int n_idx = (int)(moon_lon / nak_size);
        int l_idx = n_idx % 9;
        
        double frac = (moon_lon - (n_idx * nak_size)) / nak_size;
        double left_in_years = (1.0 - frac) * dasha_years[l_idx];
        
        int y = (int)left_in_years; 
        double m_rem = (left_in_years - y) * 12.0; 
        int m = (int)m_rem;
        double exact_days = (m_rem - m) * (dasha_year_len / 12.0); 
        int d = (int)exact_days; 
        
        if (html_mode) {
            printf("<div style='background: #1e1e24; padding: 15px; border-radius: 6px; border-left: 4px solid var(--term-text); margin-bottom: 20px;'>");
            printf("<p style='margin: 0; color: #888; font-size: 13px; text-transform: uppercase; letter-spacing: 1px;'>%s</p>", telugu_mode ? "వింశోత్తరి దశా నిల్వ" : "Vimshottari Dasha Balance");
            printf("<h4 style='margin: 5px 0 0 0; color: #fff; font-size: 16px;'>%s <span style='color: var(--term-text);'>%d %s, %d %s, %d %s</span></h4>", 
                telugu_mode ? (get_dasha_lord(l_idx) + " మహాదశ నిల్వ:").c_str() : (string(dasha_lords[l_idx]) + " Maha Dasha:").c_str(),
                y, telugu_mode ? "సంవత్సరాలు" : "Years", m, telugu_mode ? "నెలలు" : "Months", d, telugu_mode ? "రోజులు" : "Days");
            printf("</div>\n");
        } else {
            printf("\n=== VIMSHOTTARI DASHA BALANCE ===\n");
            printf("Maha Dasha: %s (Balance: %d Years, %d Months, %d Days)\n", dasha_lords[l_idx], y, m, d);
        }
    }

void calculate_pure_transiting_conjunctions(int target_year, bool include_moon) {
        if (json_mode) return;

        double start_jd = swe_julday(target_year, 1, 1, 0.0 - location.tz_offset, SE_GREG_CAL);
        double end_jd = swe_julday(target_year + 1, 1, 1, 0.0 - location.tz_offset, SE_GREG_CAL);

        if (html_mode) {
            printf("<h2 style='color: var(--accent); margin-top: 30px; border-bottom: 1px solid var(--border); padding-bottom: 5px;'>%s %d</h2>", 
                   telugu_mode ? "గోచార గ్రహ కలయికలు (Transiting Conjunctions)" : "PURE TRANSITING CONJUNCTIONS (0° ALIGNMENTS)", target_year);
            printf("<table class='data-table'><tr><th>%s</th><th>%s</th><th>%s</th><th>%s</th><th>%s</th></tr>\n",
                   telugu_mode ? "ప్రవేశం (1° Orb)" : "Enter (1° Orb)", 
                   telugu_mode ? "ఖచ్చితమైన తేదీ (0° Peak)" : "0° Exact Peak", 
                   telugu_mode ? "నిష్క్రమణ (1° Orb)" : "Exit (1° Orb)", 
                   telugu_mode ? "గ్రహాలు (Planets)" : "Conjuncting Planets", 
                   telugu_mode ? "రాశి స్థానం (Rashi Position)" : "Sign & Degree");
        } else {
            printf("\n===================================================================================================================================================================\n");
            printf("=== %s %d ===\n", telugu_mode ? "గోచార గ్రహ కలయికలు (PURE TRANSITING CONJUNCTIONS)" : "PURE TRANSITING CONJUNCTIONS (1° ORB ENTRANCE, 0° PEAK, 1° EXIT)", target_year);
            printf("===================================================================================================================================================================\n");
            printf("%-18s | %-18s | %-18s | %-50s | %-16s\n", "Enter (1° Orb)", "0° Exact Peak", "Exit (1° Orb)", "Conjuncting Planets & Co-Present Orb", "Sign & Degree");
            printf("-------------------------------------------------------------------------------------------------------------------------------------------------------------------\n");
        }

        // Dynamically build the planets array based on the switch
        vector<int> check_planets;
        check_planets.push_back(1); // Sun
        if (include_moon) check_planets.push_back(2); // Moon
        check_planets.push_back(3); // Mars
        check_planets.push_back(4); // Mercury
        check_planets.push_back(5); // Jupiter
        check_planets.push_back(6); // Venus
        check_planets.push_back(7); // Saturn
        check_planets.push_back(8); // Rahu
        check_planets.push_back(9); // Ketu

        int num_planets = check_planets.size();
        
        int se_map[] = {-1, SE_SUN, SE_MOON, SE_MARS, SE_MERCURY, SE_JUPITER, SE_VENUS, SE_SATURN, node_calc_type, node_calc_type};

        auto get_t_lon = [&](int p_idx, double jd) {
            double xx[6]; char serr[256];
            swe_calc_ut(jd, se_map[p_idx], iflag, xx, serr);
            if (p_idx == 9) return fmod(xx[0] + 180.0, 360.0);
            return xx[0];
        };

        auto get_dist = [](double l1, double l2) {
            double d = std::abs(l1 - l2);
            if (d > 180.0) d = 360.0 - d;
            return d;
        };

        struct ConjHit { double jd; int p1; int p2; double exact_deg; };
        vector<ConjHit> hits;

        double step = 1.0; 

        // 1. MATHEMATICALLY DETECT ALL EXACT 0-DEGREE CROSSINGS
        for (int i = 0; i < num_planets; i++) {
            for (int j = i + 1; j < num_planets; j++) {
                int p1_idx = check_planets[i];
                int p2_idx = check_planets[j];

                if (p1_idx == 8 && p2_idx == 9) continue; 

                double prev_d = fmod(get_t_lon(p1_idx, start_jd - step) - get_t_lon(p2_idx, start_jd - step) + 360.0, 360.0);
                if (prev_d > 180.0) prev_d -= 360.0;

                for (double jd = start_jd; jd <= end_jd + step; jd += step) {
                    double curr_l1 = get_t_lon(p1_idx, jd);
                    double curr_l2 = get_t_lon(p2_idx, jd);
                    double curr_d = fmod(curr_l1 - curr_l2 + 360.0, 360.0);
                    if (curr_d > 180.0) curr_d -= 360.0;
                    
                    if (prev_d * curr_d <= 0.0 && std::abs(prev_d - curr_d) < 15.0) {
                        double t_low = jd - step, t_high = jd;
                        double search_prev_d = prev_d; 
                        
                        for (int iter = 0; iter < 40; iter++) {
                            double t_mid = (t_low + t_high) / 2.0;
                            double m1 = get_t_lon(p1_idx, t_mid);
                            double m2 = get_t_lon(p2_idx, t_mid);
                            double d_mid = fmod(m1 - m2 + 360.0, 360.0); 
                            if (d_mid > 180.0) d_mid -= 360.0;
                            
                            if (search_prev_d * d_mid <= 0.0) {
                                t_high = t_mid;
                            } else {
                                t_low = t_mid;
                                search_prev_d = d_mid;
                            }
                        }
                        
                        double exact_jd = (t_low + t_high) / 2.0;
                        if (exact_jd >= start_jd && exact_jd <= end_jd) {
                            hits.push_back({exact_jd, p1_idx, p2_idx, get_t_lon(p1_idx, exact_jd)});
                        }
                    }
                    prev_d = curr_d;
                }
            }
        }

        sort(hits.begin(), hits.end(), [](const ConjHit& a, const ConjHit& b) { return a.jd < b.jd; });

        auto format_jd = [&](double jd_val) {
            int y, m, d; double jut;
            swe_revjul(jd_val + (location.tz_offset / 24.0), SE_GREG_CAL, &y, &m, &d, &jut);
            int hr = (int)jut; int min = (int)((jut - hr) * 60.0);
            char buf[64]; snprintf(buf, sizeof(buf), "%02d/%02d/%04d %02d:%02d", d, m, y, hr, min);
            return string(buf);
        };

        // 2. FIND 1-DEGREE BOUNDARIES & OUTPUT
        for (const auto& hit : hits) {
            
            // Fast Planets (Moon) need a smaller time window to search for 1° boundary to avoid jumping signs
            double max_search_window = (hit.p1 == 2 || hit.p2 == 2) ? 1.0 : 30.0;
            double step_size = (hit.p1 == 2 || hit.p2 == 2) ? 0.05 : 0.5; 

            // Find Entrance (1 degree before peak)
            double t_enter = hit.jd;
            while (get_dist(get_t_lon(hit.p1, t_enter), get_t_lon(hit.p2, t_enter)) < 1.0 && (hit.jd - t_enter) < max_search_window) {
                t_enter -= step_size;
            }
            double e_low = t_enter, e_high = t_enter + step_size;
            for (int iter = 0; iter < 20; iter++) {
                double e_mid = (e_low + e_high) / 2.0;
                if (get_dist(get_t_lon(hit.p1, e_mid), get_t_lon(hit.p2, e_mid)) < 1.0) e_high = e_mid;
                else e_low = e_mid;
            }
            double exact_enter = (e_low + e_high) / 2.0;

            // Find Exit (1 degree after peak)
            double t_exit = hit.jd;
            while (get_dist(get_t_lon(hit.p1, t_exit), get_t_lon(hit.p2, t_exit)) < 1.0 && (t_exit - hit.jd) < max_search_window) {
                t_exit += step_size;
            }
            double x_low = t_exit - step_size, x_high = t_exit;
            for (int iter = 0; iter < 20; iter++) {
                double x_mid = (x_low + x_high) / 2.0;
                if (get_dist(get_t_lon(hit.p1, x_mid), get_t_lon(hit.p2, x_mid)) < 1.0) x_low = x_mid;
                else x_high = x_mid;
            }
            double exact_exit = (x_low + x_high) / 2.0;

            string enter_str = format_jd(exact_enter);
            string peak_str = format_jd(hit.jd);
            string exit_str = format_jd(exact_exit);
            
            int rashi = (int)(hit.exact_deg / 30.0);
            int deg = (int)(fmod(hit.exact_deg, 30.0));
            int min_arc = (int)((fmod(hit.exact_deg, 30.0) - deg) * 60.0);
            
            char pos_buf[64]; 
            snprintf(pos_buf, sizeof(pos_buf), "%02d° %s %02d'", deg, telugu_mode ? te_short_rashi[rashi] : short_rashi[rashi], min_arc);

            string p1_name = telugu_mode ? get_planet_name(hit.p1) : p_names_full[hit.p1];
            string p2_name = telugu_mode ? get_planet_name(hit.p2) : p_names_full[hit.p2];
            
            double l1_now = get_t_lon(hit.p1, hit.jd);
            double l1_prev = get_t_lon(hit.p1, hit.jd - 0.1);
            double d_mv1 = fmod(l1_now - l1_prev + 360.0, 360.0); if (d_mv1 > 180.0) d_mv1 -= 360.0;
            if (d_mv1 < 0) p1_name += "(R)";

            double l2_now = get_t_lon(hit.p2, hit.jd);
            double l2_prev = get_t_lon(hit.p2, hit.jd - 0.1);
            double d_mv2 = fmod(l2_now - l2_prev + 360.0, 360.0); if (d_mv2 > 180.0) d_mv2 -= 360.0;
            if (d_mv2 < 0) p2_name += "(R)";

            string pair_name = p1_name + " + " + p2_name;

            // --- ORB ENRICHMENT ENGINE (CLUSTER CONTEXT) ---
            vector<string> co_planets;
            for (int p = 1; p <= 9; p++) {
                if (p == hit.p1 || p == hit.p2) continue;
                
                double l_p = get_t_lon(p, hit.jd);
                double dist = get_dist(l_p, hit.exact_deg);
                
                // Moon <= 5.0°, Heavy Planets <= 2.0°
                if ((p == 2 && dist <= 5.0) || (p != 2 && dist <= 2.0)) {
                    string co_name = telugu_mode ? get_planet_name(p) : p_names_full[p];
                    
                    double cp_now = get_t_lon(p, hit.jd);
                    double cp_prev = get_t_lon(p, hit.jd - 0.1);
                    double d_mvc = fmod(cp_now - cp_prev + 360.0, 360.0); if (d_mvc > 180.0) d_mvc -= 360.0;
                    if (d_mvc < 0) co_name += "(R)";

                    char orb_buf[64]; 
                    snprintf(orb_buf, sizeof(orb_buf), "%s(%.1f°)", co_name.c_str(), dist);
                    co_planets.push_back(string(orb_buf));
                }
            }

            string html_color = "var(--accent)";
            string ansi_color = "\033[1;33m"; // Default Yellow

            if (!co_planets.empty()) {
                pair_name += " [+ ";
                for (size_t k = 0; k < co_planets.size(); k++) {
                    pair_name += co_planets[k];
                    if (k < co_planets.size() - 1) pair_name += ", ";
                }
                pair_name += "]";
                
                html_color = "#e74c3c";
                ansi_color = "\033[1;31m"; // Red for 3+ clustered planets
            }

            if (html_mode) {
                printf("<tr><td>%s</td><td><b style='color:%s;'>%s</b></td><td>%s</td><td><b style='color:%s;'>%s</b></td><td>%s</td></tr>\n", 
                       enter_str.c_str(), html_color.c_str(), peak_str.c_str(), exit_str.c_str(), html_color.c_str(), pair_name.c_str(), pos_buf);
            } else {
                printf("%-18s | \033[1;32m%-18s\033[0m | %-18s | %s%-50s\033[0m | %-16s\n", enter_str.c_str(), peak_str.c_str(), exit_str.c_str(), ansi_color.c_str(), pair_name.c_str(), pos_buf);
            }
        }
        
        if (hits.empty()) {
            if (html_mode) printf("<tr><td colspan='5' style='text-align:center;'>No conjunctions found for this year.</td></tr>\n");
            else printf("No major planetary conjunctions found in this year.\n");
        }

        if (html_mode) printf("</table>\n");
        else printf("-------------------------------------------------------------------------------------------------------------------------------------------------------------------\n");
    }	
	void calculate_6_level_dasha_target(int t_year, int t_month, int t_day, int t_hour, int t_min, int t_sec, bool is_current_clock = false) {
        if (json_mode) return;
        double target_jd;
        if (is_current_clock) {
            time_t t = time(nullptr); tm* now_utc = gmtime(&t);
            double ut_dec = now_utc->tm_hour + (now_utc->tm_min / 60.0) + (now_utc->tm_sec / 3600.0);
            target_jd = swe_julday(now_utc->tm_year + 1900, now_utc->tm_mon + 1, now_utc->tm_mday, ut_dec, SE_GREG_CAL);
            int y, m, d; double jut; swe_revjul(target_jd + (location.tz_offset / 24.0), SE_GREG_CAL, &y, &m, &d, &jut);
            int print_h = (int)jut; int print_m = (int)((jut - print_h) * 60.0);
            printf("\n=== 6-LAYER DASHA STATUS FOR TARGET DATE: %02d/%02d/%04d %02d:%02d (CURRENT CLOCK) ===\n", d, m, y, print_h, print_m);
        } else {
            double ut_dec = t_hour + (t_min / 60.0) + (t_sec / 3600.0) - location.tz_offset;
            target_jd = swe_julday(t_year, t_month, t_day, ut_dec, SE_GREG_CAL); 
            printf("\n=== 6-LAYER DASHA STATUS FOR TARGET DATE: %02d/%02d/%04d %02d:%02d:%02d ===\n", t_day, t_month, t_year, t_hour, t_min, t_sec);
        }
        
        double nak_size = 360.0 / 27.0; 
        int nak_index = (int)(moon_lon / nak_size);
        int lord_index = nak_index % 9;
        double fraction_passed = (moon_lon - (nak_index * nak_size)) / nak_size;
        double life_start_jd = tjd_ut - (fraction_passed * dasha_years[lord_index] * dasha_year_len);
        
        printf("----------------------------------------------------------------------------------------\n");
        printf("%-20s | %-10s | %-19s | %-19s\n", "Level", "Lord", "Starts", "Ends");
        printf("----------------------------------------------------------------------------------------\n");

        double current_start_jd = life_start_jd; double current_duration = 120.0 * dasha_year_len; int current_lord = lord_index;

        for (int level = 0; level < 6; level++) {
            double loop_start_jd = current_start_jd; int active_lord = -1;
            double active_start = 0, active_end = 0, active_duration = 0;

            for (int i = 0; i < 9; i++) {
                int p_idx = (current_lord + i) % 9;
                double ratio = dasha_years[p_idx] / 120.0;
                double sub_duration = current_duration * ratio;
                double loop_end_jd = loop_start_jd + sub_duration;

                if (target_jd >= loop_start_jd && target_jd < loop_end_jd) {
                    active_lord = p_idx; active_start = loop_start_jd; active_end = loop_end_jd; active_duration = sub_duration; break;
                }
                loop_start_jd = loop_end_jd;
            }
            if (active_lord != -1) {
                printf("%-20s | %-10s | %-19s | %-19s\n", dasha_levels[level], dasha_lords[active_lord], jd_to_string(active_start).c_str(), jd_to_string(active_end).c_str());
                current_start_jd = active_start; current_duration = active_duration; current_lord = active_lord; 
            } else { break; }
        }
        printf("----------------------------------------------------------------------------------------\n");
    }

    void interactive_dasha() {
        double nak_size = 360.0 / 27.0; 
        int nak_index = (int)(moon_lon / nak_size); int lord_index = nak_index % 9;
        double fraction_passed = (moon_lon - (nak_index * nak_size)) / nak_size;
        double life_start_jd = tjd_ut - (fraction_passed * dasha_years[lord_index] * dasha_year_len);

        printf("\n=== INTERACTIVE DASHA EXPLORER ===\n");
        printf("Enter 1-9 to select a period. Enter 0 to go back.\n");

        vector<DashaState> history; history.push_back({life_start_jd, 120.0 * dasha_year_len, lord_index});
        int level = 0;
        
        while (level >= 0 && level < 6) {
            DashaState current = history.back();
            printf("\n--- %s Options ---\n", dasha_levels[level]);
            printf("------------------------------------------------------------------\n");
            printf("Opt | Lord       | Starts              | Ends\n");
            printf("------------------------------------------------------------------\n");

            vector<DashaPeriod> options; double loop_start_jd = current.start;

            for (int i = 0; i < 9; i++) {
                int p_idx = (current.lord + i) % 9;
                double ratio = dasha_years[p_idx] / 120.0;
                double sub_duration = current.duration * ratio;
                double loop_end_jd = loop_start_jd + sub_duration;
                options.push_back({p_idx, loop_start_jd, sub_duration});
                printf(" %d  | %-10s | %-19s | %-19s\n", i + 1, dasha_lords[p_idx], jd_to_string(loop_start_jd).c_str(), jd_to_string(loop_end_jd).c_str());
                loop_start_jd = loop_end_jd;
            }
            if (level == 5) printf("\nEnd of Deha Dasha depth reached. Enter 0 to go back, or 99 to exit.\n"); 
            
            int choice = -1;
            while (true) {
                printf("\nEnter option (1-9 to drill down, 0 to go back): ");
                if (!(cin >> choice)) { cin.clear(); cin.ignore(10000, '\n'); choice = -1; }
                if (level == 5 && choice == 99) return; 
                if (choice == 0) { if (level == 0) { printf("Exiting Explorer.\n"); return; } break; }
                if (choice >= 1 && choice <= 9 && level < 5) break;
                if (level == 5 && choice == 0) break;
            }

            if (choice == 0) { history.pop_back(); level--; } 
            else { history.push_back({options[choice - 1].start_jd, options[choice - 1].duration, options[choice - 1].lord_idx}); level++; }
        }
    }

    // Add this helper function to print the tree
    void dfs_print_hierarchy(int level, int max_level, int current_lord, double start_jd, double duration, vector<string> path) {
        if (level >= max_level) return;
        
        double loop_start = start_jd;
        string indent = "";
        for(int i = 0; i < level; i++) indent += "    "; // Add 4 spaces per depth level

        for (int i = 0; i < 9; i++) {
            int p_idx = (current_lord + i) % 9;
            double sub_dur = duration * (dasha_years[p_idx] / 120.0);
            
            printf("%s[%s] %-10s | Starts: %-19s | Ends: %-19s\n", 
                   indent.c_str(), dasha_levels[level], dasha_lords[p_idx], 
                   jd_to_string(loop_start).c_str(), jd_to_string(loop_start + sub_dur).c_str());

            vector<string> new_path = path; new_path.push_back(short_dasha[p_idx]);
            dfs_print_hierarchy(level + 1, max_level, p_idx, loop_start, sub_dur, new_path);
            loop_start += sub_dur;
        }
    }

    void print_dasha_web() {
        double nak_size = 360.0 / 27.0; 
        int nak_index = (int)(moon_lon / nak_size); 
        int lord_index = nak_index % 9;
        double fraction_passed = (moon_lon - (nak_index * nak_size)) / nak_size;
        double life_start_jd = tjd_ut - (fraction_passed * dasha_years[lord_index] * dasha_year_len);

        if (html_mode) {
            printf("<h2 style='margin-top: 20px; color: var(--accent); border-bottom: 1px solid var(--border); padding-bottom: 5px;'>%s</h2>", telugu_mode ? "జీవిత కాల దశలు (DYNAMIC VIMSHOTTARI DASHA)" : "LIFE CHAPTERS (DYNAMIC VIMSHOTTARI DASHA)");
        } else {
            if (telugu_mode) {
                printf("\n=========================================================================================\n");
                printf("=== జీవిత కాల దశలు (DYNAMIC VIMSHOTTARI DASHA PREDICTIONS) ===\n");
                printf("=========================================================================================\n\n");
            } else {
                printf("\n=========================================================================================\n");
                printf("=== LIFE CHAPTERS (DYNAMIC VIMSHOTTARI DASHA PREDICTIONS) ===\n");
                printf("=========================================================================================\n\n");
            }
        }

        int d_map[] = {9, 6, 1, 2, 3, 8, 5, 7, 4}; 

        double cur_start = life_start_jd;
        
        // OUTER LOOP (Mahadashas)
        for (int i = 0; i < 9; i++) {
            int md_idx = (lord_index + i) % 9;
            int md_p = d_map[md_idx];
            double md_dur = 120.0 * dasha_year_len * (dasha_years[md_idx] / 120.0);
            double md_end_jd = cur_start + md_dur;
            
            // --- NEW: CLAMP MAHADASHA START DATE TO BIRTH DATE ---
            double display_md_start = (cur_start < tjd_ut) ? tjd_ut : cur_start;
            
            string start_date = jd_to_string(display_md_start).substr(0, 10);
            string end_date = jd_to_string(md_end_jd).substr(0, 10);
            
            int score = natal_scores[md_p];
            int house = (planet_rashis[md_p] - planet_rashis[0] + 12) % 12 + 1;

            if (html_mode) {
                printf("<div style='margin-top: 30px;'>");
                printf("<div style='background: #1e1e24; padding: 15px; border-radius: 6px 6px 0 0; border: 1px solid var(--border); border-bottom: 2px solid var(--accent);'>");
                printf("<h3 style='margin: 0; color: var(--accent); font-size: 1.2em;'>⭐ %s <span style='color: #888; font-size: 0.85em; font-weight: normal; margin-left: 10px;'>[ %s &rarr; %s ]</span></h3>", 
                    telugu_mode ? (get_planet_name(md_p) + " మహాదశ").c_str() : (string(p_names_full[md_p]) + " MAHADASHA").c_str(), 
                    start_date.c_str(), end_date.c_str());
                printf("<p style='margin: 8px 0 0 0; color: #aaa; font-size: 14px;'>%s: <b style='color:#fff;'>%d</b> | %s: <b style='color:%s;'>%d</b></p>", 
                    telugu_mode ? "స్థానం (భావం)" : "Placement (House)", house, 
                    telugu_mode ? "బలం (Dignity)" : "Dignity Score", (score >= 3 ? "#2ecc71" : (score < 0 ? "#e74c3c" : "#f1c40f")), score);
                printf("</div>");
                
                printf("<div style='background: #23232e; padding: 15px; border-radius: 0 0 6px 6px; border: 1px solid var(--border); border-top: none; margin-bottom: 20px;'>");
                printf("<p style='margin: 0; font-size: 15px; line-height: 1.6; color: #fff;'>%s</p>", telugu_mode ? te_get_dynamic_mahadasha(md_p, score, house).c_str() : get_dynamic_mahadasha(md_p, score, house).c_str());
                printf("</div>\n");
            } else {
                if (telugu_mode) {
                    printf("⭐ [ %s  నుండి  %s ] : %s మహాదశ (ఆధిపత్యం: %dవ భావం | బలం: %d)\n", start_date.c_str(), end_date.c_str(), get_planet_name(md_p).c_str(), house, score);
                    printf("   %s\n\n", te_get_dynamic_mahadasha(md_p, score, house).c_str());
                } else {
                    printf("⭐ [ %s  to  %s ] : %s MAHADASHA (Placement: House %d | Dignity Score: %d)\n", start_date.c_str(), end_date.c_str(), p_names_full[md_p], house, score);
                    printf("   %s\n\n", get_dynamic_mahadasha(md_p, score, house).c_str());
                }
            }

            double ad_start = cur_start;
            
            // INNER LOOP (Bhuktis)
            for (int j = 0; j < 9; j++) {
                int ad_idx = (md_idx + j) % 9;
                int ad_p = d_map[ad_idx];
                double ad_dur = md_dur * (dasha_years[ad_idx] / 120.0);
                double ad_end_jd = ad_start + ad_dur;
                
                // --- NEW: SKIP BHUKTIS THAT ENDED BEFORE BIRTH ---
                if (ad_end_jd <= tjd_ut) {
                    ad_start += ad_dur; // Advance the mathematical timeline
                    continue;           // But do not print it
                }
                
                // --- NEW: CLAMP BHUKTI START DATE TO BIRTH DATE ---
                double display_ad_start = (ad_start < tjd_ut) ? tjd_ut : ad_start;
                
                string ad_start_str = jd_to_string(display_ad_start).substr(0, 10);
                string ad_end_str = jd_to_string(ad_end_jd).substr(0, 10);
                
                int ad_score = natal_scores[ad_p];
                int ad_house = (planet_rashis[ad_p] - planet_rashis[0] + 12) % 12 + 1;

                double ad_lon = planet_lons[ad_p];
                int ad_nak_idx = (int)(ad_lon / (360.0 / 27.0));
                int ad_star_lord_idx = d_map[ad_nak_idx % 9]; 

                vector<int> owned_houses;
                if (ad_p >= 1 && ad_p <= 7) { 
                    for (int h = 1; h <= 12; h++) {
                        int rashi_of_house = (planet_rashis[0] + h - 1) % 12;
                        if (rashi_lords[rashi_of_house] == string(p_names_full[ad_p])) {
                            owned_houses.push_back(h);
                        }
                    }
                }

                // 1. GET CLEAN BHUKTI TEXT
                string bhukti_desc_te = te_get_dynamic_bhukti(md_p, ad_p, ad_score, ad_house, ad_star_lord_idx, html_mode);
                string bhukti_desc_en = get_dynamic_bhukti(md_p, ad_p, ad_score, ad_house, ad_star_lord_idx, html_mode);

                // 2. CONCRETE STAR LORD OUTCOME GENERATOR
                int sl_house = (planet_rashis[ad_star_lord_idx] - planet_rashis[0] + 12) % 12 + 1;
                string sl_name_en = p_names_full[ad_star_lord_idx];
                string sl_name_te = get_planet_name(ad_star_lord_idx);

                string sl_domain_en, sl_domain_te;
                switch(sl_house) {
                    case 1: sl_domain_en = "health, self-development, and major life shifts"; sl_domain_te = "ఆరోగ్యం, వ్యక్తిగత ఎదుగుదల మరియు జీవితంలో ప్రధాన మార్పులు"; break;
                    case 2: sl_domain_en = "wealth accumulation, family matters, and savings"; sl_domain_te = "ఆర్థిక లాభాలు, కుటుంబ వ్యవహారాలు మరియు పొదుపు"; break;
                    case 3: sl_domain_en = "short travels, siblings, and courageous new initiatives"; sl_domain_te = "చిన్న ప్రయాణాలు, తోబుట్టువులు మరియు ధైర్యంతో చేసే కొత్త పనులు"; break;
                    case 4: sl_domain_en = "real estate, vehicles, mother, and domestic peace"; sl_domain_te = "స్థిరాస్తులు (రియల్ ఎస్టేట్), వాహనాలు, తల్లి మరియు గృహ సౌఖ్యం"; break;
                    case 5: sl_domain_en = "children, creative projects, and speculative investments"; sl_domain_te = "సంతానం, సృజనాత్మక ప్రాజెక్టులు మరియు పెట్టుబడులు"; break;
                    case 6: sl_domain_en = "overcoming debts, resolving health issues, and defeating competitors"; sl_domain_te = "అప్పులు తీర్చడం, ఆరోగ్య సమస్యల పరిష్కారం మరియు పోటీలో విజయం"; break;
                    case 7: sl_domain_en = "marriage, business partnerships, and public relations"; sl_domain_te = "వివాహం, వ్యాపార భాగస్వామ్యాలు మరియు ప్రజా సంబంధాలు"; break;
                    case 8: sl_domain_en = "sudden transformations, hidden wealth, and deep research"; sl_domain_te = "ఆకస్మిక పరివర్తనలు, గుప్త ధనం మరియు లోతైన పరిశోధనలు"; break;
                    case 9: sl_domain_en = "long-distance travel, higher education, and fortune"; sl_domain_te = "దూర ప్రయాణాలు, ఉన్నత విద్య మరియు అదృష్టం కలిసిరావడం"; break;
                    case 10: sl_domain_en = "career milestones, social status, and professional authority"; sl_domain_te = "కెరీర్ (వృత్తి) మైలురాళ్ళు, సామాజిక హోదా మరియు అధికారం"; break;
                    case 11: sl_domain_en = "large financial gains, fulfilling desires, and networking"; sl_domain_te = "భారీ ఆర్థిక లాభాలు, ఆశయాల నెరవేర్పు మరియు నెట్‌వర్కింగ్"; break;
                    case 12: sl_domain_en = "foreign connections, heavy expenses, and spiritual isolation"; sl_domain_te = "విదేశీ సంబంధాలు, భారీ ఖర్చులు మరియు ఆధ్యాత్మిక ఏకాంతం"; break;
                }

                string sl_text_en_html = "<b>Star Lord Reality (" + sl_name_en + "):</b> Placed in House " + to_string(sl_house) + ". The ultimate physical events of this period will materialize strictly regarding " + sl_domain_en + ".";
                string sl_text_te_html = "<b>నక్షత్రాధిపతి ఫలితం (" + sl_name_te + "):</b> మీ జాతకంలో " + to_string(sl_house) + "వ భావంలో ఉన్నాడు. కాబట్టి ఈ కాలంలో అంతిమంగా " + sl_domain_te + " కి సంబంధించిన కచ్చితమైన ఫలితాలు సిద్ధిస్తాయి.";
                
                string sl_text_en_cli = "* Star Lord Reality (" + sl_name_en + "): Placed in House " + to_string(sl_house) + ". Final events manifest regarding " + sl_domain_en + ".";
                string sl_text_te_cli = "* నక్షత్రాధిపతి ఫలితం (" + sl_name_te + "): మీ జాతకంలో " + to_string(sl_house) + "వ భావంలో ఉన్నాడు. " + sl_domain_te + " కి సంబంధించిన ఫలితాలు సిద్ధిస్తాయి.";

                // 3. Ashtakavarga Evaluation for Bhukti Lord
                int eval_p = ad_p;
                if (ad_p == 8 || ad_p == 9) { 
                    string r_lord = rashi_lords[planet_rashis[ad_p]];
                    for(int p=1; p<=7; p++) {
                        if (string(p_names_full[p]) == r_lord) { eval_p = p; break; }
                    }
                }
                
                int r_bav = bav_scores[eval_p - 1][planet_rashis[eval_p]];
                int r_sav = sav_scores[planet_rashis[eval_p]];
                
                string av_text_en_html, av_text_te_html;
                string av_text_en_cli, av_text_te_cli;

                if (r_bav >= 5 && r_sav >= 28) {
                    av_text_en_html = "<b style='color:#2ecc71;'>Ashtakavarga Impact:</b> Highly supportive environment (BAV: " + to_string(r_bav) + ", SAV: " + to_string(r_sav) + "). Even challenging periods will yield surprisingly positive end results.";
                    av_text_te_html = "<b style='color:#2ecc71;'>అష్టకవర్గ ప్రభావం:</b> అత్యంత అనుకూల వాతావరణం (BAV: " + to_string(r_bav) + ", SAV: " + to_string(r_sav) + "). ప్రతికూల దశలు కూడా ఆశ్చర్యకరంగా మంచి ఫలితాలను ఇస్తాయి.";
                    av_text_en_cli = "* Ashtakavarga Impact: Highly supportive environment (BAV: " + to_string(r_bav) + ", SAV: " + to_string(r_sav) + "). Positive end results.";
                    av_text_te_cli = "* అష్టకవర్గ ప్రభావం: అత్యంత అనుకూల వాతావరణం (BAV: " + to_string(r_bav) + ", SAV: " + to_string(r_sav) + "). ప్రతికూలతలు ఉన్నా మంచి ఫలితాలు వస్తాయి.";
                } else if (r_bav <= 3 && r_sav < 25) {
                    av_text_en_html = "<b style='color:#e74c3c;'>Ashtakavarga Impact:</b> Weak environmental support (BAV: " + to_string(r_bav) + ", SAV: " + to_string(r_sav) + "). Expect delays and hard work; even good periods will face friction.";
                    av_text_te_html = "<b style='color:#e74c3c;'>అష్టకవర్గ ప్రభావం:</b> వాతావరణ బలం తక్కువగా ఉంది (BAV: " + to_string(r_bav) + ", SAV: " + to_string(r_sav) + "). ఆలస్యం మరియు తీవ్ర శ్రమ అవసరం; శుభ దశలలో కూడా స్వల్ప ఘర్షణ ఉంటుంది.";
                    av_text_en_cli = "* Ashtakavarga Impact: Weak environmental support (BAV: " + to_string(r_bav) + ", SAV: " + to_string(r_sav) + "). Expect delays/friction.";
                    av_text_te_cli = "* అష్టకవర్గ ప్రభావం: వాతావరణ బలం తక్కువగా ఉంది (BAV: " + to_string(r_bav) + ", SAV: " + to_string(r_sav) + "). స్వల్ప ఘర్షణ, జాప్యం ఉంటుంది.";
                } else {
                    av_text_en_html = "<b style='color:#f1c40f;'>Ashtakavarga Impact:</b> Moderate environmental support (BAV: " + to_string(r_bav) + ", SAV: " + to_string(r_sav) + "). Results will manifest exactly as promised without extreme shifts.";
                    av_text_te_html = "<b style='color:#f1c40f;'>అష్టకవర్గ ప్రభావం:</b> మధ్యస్థ వాతావరణ బలం (BAV: " + to_string(r_bav) + ", SAV: " + to_string(r_sav) + "). ఎలాంటి అడ్డంకులు లేకుండా ఫలితాలు యధావిధిగా ఉంటాయి.";
                    av_text_en_cli = "* Ashtakavarga Impact: Moderate environmental support (BAV: " + to_string(r_bav) + ", SAV: " + to_string(r_sav) + "). Standard results.";
                    av_text_te_cli = "* అష్టకవర్గ ప్రభావం: మధ్యస్థ వాతావరణ బలం (BAV: " + to_string(r_bav) + ", SAV: " + to_string(r_sav) + "). ఫలితాలు యధావిధిగా ఉంటాయి.";
                }
                
                if (ad_p == 8 || ad_p == 9) {
                    av_text_en_html = "<i>(Shadow Node relies on Dispositor " + string(p_names_full[eval_p]) + ")</i> " + av_text_en_html;
                    av_text_te_html = "<i>(ఛాయా గ్రహం అధిపతి " + get_planet_name(eval_p) + " పై ఆధారపడి ఉంటుంది)</i> " + av_text_te_html;
                    av_text_en_cli = "[Node relies on " + string(p_names_full[eval_p]) + "] " + av_text_en_cli;
                    av_text_te_cli = "[ఛాయా గ్రహం అధిపతి " + get_planet_name(eval_p) + " పై ఆధారం] " + av_text_te_cli;
                }

                // 4. MD-AD Mutual Relationship (Sthana) & Modern Tech / Career Mapping
                int md_rashi = planet_rashis[md_p];
                int ad_rashi = planet_rashis[ad_p];
                int md_ad_dist = (ad_rashi - md_rashi + 12) % 12 + 1;
                
                string sthana_en, sthana_te;
                string sthana_en_cli, sthana_te_cli;
                
                if (md_ad_dist == 6 || md_ad_dist == 8 || md_ad_dist == 12) {
                    sthana_en = "<b>Operational Flow (6/8/12 Axis):</b> High friction. Expect sudden scope creep, hidden bugs, tech debt surfacing, or misaligned team dynamics. Requires heavy debugging and refactoring of past work.";
                    sthana_te = "<b>కార్యనిర్వహణ (6/8/12 స్థానం):</b> తీవ్రమైన ఘర్షణ. ప్రాజెక్టులలో ఆకస్మిక మార్పులు, అడ్డంకులు, మరియు టీమ్ మధ్య సమన్వయ లోపం ఏర్పడుతుంది. పాత పనులను పదే పదే సరిదిద్దాల్సి వస్తుంది.";
                    sthana_en_cli = "* Operational Flow: High friction (6/8/12 Axis). Scope creep, bugs, misaligned dynamics.";
                    sthana_te_cli = "* కార్యనిర్వహణ: తీవ్రమైన ఘర్షణ (6/8/12). ప్రాజెక్టులలో అడ్డంకులు, టీమ్ సమన్వయ లోపం.";
                } else if (md_ad_dist == 5 || md_ad_dist == 9) {
                    sthana_en = "<b>Operational Flow (5/9 Axis):</b> Smooth execution. Excellent for creative problem-solving, innovation, learning new frameworks, and getting swift approvals/deployments.";
                    sthana_te = "<b>కార్యనిర్వహణ (5/9 స్థానం):</b> సాఫీగా సాగే కాలం. సృజనాత్మకత, కొత్త నైపుణ్యాలు నేర్చుకోవడం, మరియు ప్రాజెక్టులకు సులభంగా ఆమోదం లభించడానికి ఇది అద్భుతమైన సమయం.";
                    sthana_en_cli = "* Operational Flow: Smooth execution (5/9 Axis). Innovation, swift approvals, and learning.";
                    sthana_te_cli = "* కార్యనిర్వహణ: సాఫీగా సాగే కాలం (5/9). సృజనాత్మకత, కొత్త నైపుణ్యాలు, ప్రాజెక్టు ఆమోదం.";
                } else if (md_ad_dist == 1 || md_ad_dist == 4 || md_ad_dist == 7 || md_ad_dist == 10) {
                    sthana_en = "<b>Operational Flow (Kendra Axis):</b> Heavy, visible workload. Focus shifts to core architecture, strict deadlines, and major production releases. Demands high structural discipline.";
                    sthana_te = "<b>కార్యనిర్వహణ (కేంద్ర స్థానం):</b> కంటికి కనిపించే భారీ పనిభారం. కఠినమైన డెడ్‌లైన్స్, మరియు ప్రధాన బాధ్యతలపై పూర్తి దృష్టి పెట్టాల్సి వస్తుంది. అత్యధిక క్రమశిక్షణ అవసరం.";
                    sthana_en_cli = "* Operational Flow: Heavy workload (Kendra Axis). Core architecture, strict deadlines, releases.";
                    sthana_te_cli = "* కార్యనిర్వహణ: భారీ పనిభారం (కేంద్ర స్థానం). కఠినమైన డెడ్‌లైన్స్, ప్రధాన బాధ్యతలపై దృష్టి.";
                } else {
                    sthana_en = "<b>Operational Flow (3/11 Axis):</b> Growth oriented. Excellent for teamwork, communication, scaling systems, and financial gains through successful project deliveries.";
                    sthana_te = "<b>కార్యనిర్వహణ (3/11 స్థానం):</b> వృద్ధికి అనుకూలం. కమ్యూనికేషన్, టీమ్‌వర్క్, మరియు విజయవంతమైన ప్రాజెక్టుల ద్వారా ఆర్థిక లాభాలు సాధించడానికి మంచి కాలం.";
                    sthana_en_cli = "* Operational Flow: Growth oriented (3/11 Axis). Teamwork, scaling, financial gains.";
                    sthana_te_cli = "* కార్యనిర్వహణ: వృద్ధికి అనుకూలం (3/11). టీమ్‌వర్క్, విజయవంతమైన ప్రాజెక్టుల ద్వారా లాభాలు.";
                }

                // --- 5. PRINT THE BEAUTIFULLY STRUCTURED OUTPUT ---
                if (html_mode) {
                    printf("<div style='margin-bottom:15px; padding:15px; background:#2a2a35; border-left:4px solid var(--accent); border-radius:4px;'>");
                    printf("<h4 style='margin-top:0; color:#e0e0e0;'>%s %s <span style='color:#888; font-size:12px; font-weight:normal; margin-left:10px;'>[ %s &rarr; %s ]</span></h4>", 
                           telugu_mode ? get_planet_name(ad_p).c_str() : p_names_full[ad_p],
                           telugu_mode ? "భుక్తి" : "Bhukti", ad_start_str.c_str(), ad_end_str.c_str());
                    
                    printf("<p style='margin:5px 0; font-size:14px; line-height:1.6; color:#ccc;'>%s</p>", 
                           telugu_mode ? bhukti_desc_te.c_str() : bhukti_desc_en.c_str());
                    
                    printf("<p style='margin:10px 0 0 0; font-size:13px; line-height:1.5; color:#ccc; background:#1e1e24; padding:8px; border-radius:4px;'>%s</p>", 
                           telugu_mode ? av_text_te_html.c_str() : av_text_en_html.c_str());

                    printf("<p style='margin:10px 0 0 0; font-size:13px; line-height:1.5; color:#ccc; background:#1e1e24; padding:8px; border-radius:4px;'>%s</p>", 
                           telugu_mode ? sthana_te.c_str() : sthana_en.c_str());

                    printf("<p style='margin:10px 0; font-size:13px; line-height:1.5; color:#ccc; background:#1e1e24; border-left: 2px solid #e67e22; padding:8px; border-radius:4px;'>%s</p>", 
                           telugu_mode ? sl_text_te_html.c_str() : sl_text_en_html.c_str());

                    if (ad_p == 8 || ad_p == 9) {
                        printf("<p style='margin:10px 0 0 0; font-size:14px; color:var(--term-text);'><b>%s</b> %s</p>", 
                               telugu_mode ? "ముఖ్య సంఘటనలు:" : "Key Events:",
                               telugu_mode ? te_get_node_bhukti_event(get_planet_name(ad_p), ad_house, ad_score, html_mode).c_str() : get_node_bhukti_event(p_names_full[ad_p], ad_house, ad_score, html_mode).c_str());
                    } else {
                        printf("<p style='margin:10px 0 0 0; font-size:14px; color:var(--term-text);'><b>%s</b> %s</p>", 
                               telugu_mode ? "ముఖ్య సంఘటనలు:" : "Key Events:",
                               telugu_mode ? te_get_lordship_bhukti_event(get_planet_name(ad_p), owned_houses, ad_score, html_mode).c_str() : get_lordship_bhukti_event(p_names_full[ad_p], owned_houses, ad_score, html_mode).c_str());
                    }
                    printf("</div>\n");
                    fflush(stdout); 
                } else {
                    if (telugu_mode) {
                        printf("     -> [ %s - %s ] : %s భుక్తి\n", ad_start_str.c_str(), ad_end_str.c_str(), get_planet_name(ad_p).c_str());
                        printf("        %s\n", bhukti_desc_te.c_str());
                        printf("        %s\n", av_text_te_cli.c_str());
                        printf("        %s\n", sthana_te_cli.c_str());
                        printf("        %s\n", sl_text_te_cli.c_str());
                        if (ad_p == 8 || ad_p == 9) printf("        * ప్రత్యక్ష సంఘటనలు: %s\n", te_get_node_bhukti_event(get_planet_name(ad_p), ad_house, ad_score, html_mode).c_str());
                        else printf("        * ప్రత్యక్ష సంఘటనలు: %s\n", te_get_lordship_bhukti_event(get_planet_name(ad_p), owned_houses, ad_score, html_mode).c_str());
                    } else {
                        printf("     -> [ %s - %s ] : %s Bhukti\n", ad_start_str.c_str(), ad_end_str.c_str(), p_names_full[ad_p]);
                        printf("        %s\n", bhukti_desc_en.c_str());
                        printf("        %s\n", av_text_en_cli.c_str());
                        printf("        %s\n", sthana_en_cli.c_str());
                        printf("        %s\n", sl_text_en_cli.c_str());
                        if (ad_p == 8 || ad_p == 9) printf("        * Life Events: %s\n", get_node_bhukti_event(p_names_full[ad_p], ad_house, ad_score, html_mode).c_str());
                        else printf("        * Life Events: %s\n", get_lordship_bhukti_event(p_names_full[ad_p], owned_houses, ad_score, html_mode).c_str());
                    }
                }
                ad_start += ad_dur;
            } 
            
            if (html_mode) printf("</div>\n"); 
            else printf("\n-----------------------------------------------------------------------------------------\n\n");
            
            cur_start += md_dur;
        } 
    }

    void print_dasha_tables_html(double target_jd) {
        if (!html_mode) return;

        double nak_size = 360.0 / 27.0; 
        int nak_index = (int)(moon_lon / nak_size); 
        int lord_index = nak_index % 9;
        double fraction_passed = (moon_lon - (nak_index * nak_size)) / nak_size;
        double life_start_jd = tjd_ut - (fraction_passed * dasha_years[lord_index] * dasha_year_len);

        double cur_start = life_start_jd; 
        double cur_dur = 120.0 * dasha_year_len; 
        int cur_lord = lord_index;
        
        int active_md_idx = -1;
        double md_start = 0, md_dur = 0;

        printf("<h2 style='margin-top: 40px; color: var(--accent); border-top: 1px solid var(--border); padding-top: 20px;'>%s</h2>", telugu_mode ? "ప్రస్తుత దశా పట్టికలు (Current Dasha Timelines)" : "Current Dasha Timelines");

        // --- 1. Maha Dasha Table ---
        printf("<h3 style='color: #e0e0e0; margin-top:20px;'>--- %s ---</h3>", telugu_mode ? "మహా దశ" : "Maha Dasha Options");
        printf("<table class='data-table' style='margin-top: 0;'><tr><th>%s</th><th>%s</th><th>%s</th><th>%s</th></tr>", 
               telugu_mode ? "ఎంపిక" : "Opt", telugu_mode ? "అధిపతి" : "Lord", 
               telugu_mode ? "ప్రారంభం" : "Starts", telugu_mode ? "ముగింపు" : "Ends");
        
        for (int i = 0; i < 9; i++) {
            int p_idx = (cur_lord + i) % 9;
            double sub_dur = cur_dur * (dasha_years[p_idx] / 120.0);
            if (target_jd >= cur_start && target_jd < cur_start + sub_dur) {
                active_md_idx = p_idx; md_start = cur_start; md_dur = sub_dur;
                printf("<tr style='background:#3a3a45; font-weight:bold; color:var(--term-text);'><td>%d</td><td>%s</td><td>%s</td><td>%s</td></tr>", 
                       i+1, get_dasha_lord(p_idx).c_str(), jd_to_string(cur_start).c_str(), jd_to_string(cur_start + sub_dur).c_str());
            } else {
                printf("<tr><td>%d</td><td>%s</td><td>%s</td><td>%s</td></tr>", 
                       i+1, get_dasha_lord(p_idx).c_str(), jd_to_string(cur_start).c_str(), jd_to_string(cur_start + sub_dur).c_str());
            }
            cur_start += sub_dur;
        }
        printf("</table>");

        if (active_md_idx == -1) { printf("\n"); fflush(stdout); return; }

        // --- 2. Antar Dasha (Bhukti) Table ---
        cur_start = md_start;
        cur_dur = md_dur;
        cur_lord = active_md_idx;
        
        int active_ad_idx = -1;
        double ad_start = 0, ad_dur = 0;

        printf("<h3 style='color: #e0e0e0; margin-top:20px;'>--- %s ---</h3>", telugu_mode ? "అంతర్ దశ (భుక్తి)" : "Antar Dasha (Bhukti) Options");
        printf("<table class='data-table' style='margin-top: 0;'><tr><th>%s</th><th>%s</th><th>%s</th><th>%s</th></tr>", 
               telugu_mode ? "ఎంపిక" : "Opt", telugu_mode ? "అధిపతి" : "Lord", 
               telugu_mode ? "ప్రారంభం" : "Starts", telugu_mode ? "ముగింపు" : "Ends");
        
        for (int i = 0; i < 9; i++) {
            int p_idx = (cur_lord + i) % 9;
            double sub_dur = cur_dur * (dasha_years[p_idx] / 120.0);
            if (target_jd >= cur_start && target_jd < cur_start + sub_dur) {
                active_ad_idx = p_idx; ad_start = cur_start; ad_dur = sub_dur;
                printf("<tr style='background:#3a3a45; font-weight:bold; color:var(--term-text);'><td>%d</td><td>%s</td><td>%s</td><td>%s</td></tr>", 
                       i+1, get_dasha_lord(p_idx).c_str(), jd_to_string(cur_start).c_str(), jd_to_string(cur_start + sub_dur).c_str());
            } else {
                printf("<tr><td>%d</td><td>%s</td><td>%s</td><td>%s</td></tr>", 
                       i+1, get_dasha_lord(p_idx).c_str(), jd_to_string(cur_start).c_str(), jd_to_string(cur_start + sub_dur).c_str());
            }
            cur_start += sub_dur;
        }
        printf("</table>");

        if (active_ad_idx == -1) { printf("\n"); fflush(stdout); return; }

        // --- 3. Pratyantar Dasha Table ---
        cur_start = ad_start;
        cur_dur = ad_dur;
        cur_lord = active_ad_idx;

        printf("<h3 style='color: #e0e0e0; margin-top:20px;'>--- %s ---</h3>", telugu_mode ? "ప్రత్యంతర్ దశ" : "Pratyantar Dasha Options");
        printf("<table class='data-table' style='margin-top: 0;'><tr><th>%s</th><th>%s</th><th>%s</th><th>%s</th></tr>", 
               telugu_mode ? "ఎంపిక" : "Opt", telugu_mode ? "అధిపతి" : "Lord", 
               telugu_mode ? "ప్రారంభం" : "Starts", telugu_mode ? "ముగింపు" : "Ends");
        
        for (int i = 0; i < 9; i++) {
            int p_idx = (cur_lord + i) % 9;
            double sub_dur = cur_dur * (dasha_years[p_idx] / 120.0);
            if (target_jd >= cur_start && target_jd < cur_start + sub_dur) {
                printf("<tr style='background:#3a3a45; font-weight:bold; color:var(--term-text);'><td>%d</td><td>%s</td><td>%s</td><td>%s</td></tr>", 
                       i+1, get_dasha_lord(p_idx).c_str(), jd_to_string(cur_start).c_str(), jd_to_string(cur_start + sub_dur).c_str());
            } else {
                printf("<tr><td>%d</td><td>%s</td><td>%s</td><td>%s</td></tr>", 
                       i+1, get_dasha_lord(p_idx).c_str(), jd_to_string(cur_start).c_str(), jd_to_string(cur_start + sub_dur).c_str());
            }
            cur_start += sub_dur;
        }
        
        // CRITICAL FIX: The \n at the end tells Emscripten to flush the HTML to JavaScript!
        printf("</table><br>\n"); 
        fflush(stdout); 
    }

    void dfs_find_dehas(int level, int current_lord, double start_jd, double duration, double target_start, double target_end, vector<int> path) {
        if (start_jd >= target_end || start_jd + duration <= target_start) return;
        if (level == 6) {
            string prefix = "";
            for (int i = 0; i < 5; i++) { prefix += short_dasha[path[i]]; if (i < 4) prefix += "-"; }
            printf("%-20s | %-10s | %-19s | %-19s\n", prefix.c_str(), dasha_lords[path[5]], jd_to_string(start_jd).c_str(), jd_to_string(start_jd + duration).c_str());
            return;
        }
        double loop_start = start_jd;
        for (int i = 0; i < 9; i++) {
            int p_idx = (current_lord + i) % 9;
            double sub_dur = duration * (dasha_years[p_idx] / 120.0);
            vector<int> new_path = path; new_path.push_back(p_idx);
            dfs_find_dehas(level + 1, p_idx, loop_start, sub_dur, target_start, target_end, new_path);
            loop_start += sub_dur;
        }
    }

    void calculate_daily_dehas(int t_year, int t_month, int t_day, int t_hour, int t_min, int t_sec, bool use_current_date, bool time_provided) {
        double target_start_jd, target_end_jd;
        if (use_current_date) {
            time_t t = time(nullptr); tm* now_utc = gmtime(&t);
            double ut_dec = now_utc->tm_hour + (now_utc->tm_min / 60.0) + (now_utc->tm_sec / 3600.0);
            target_start_jd = swe_julday(now_utc->tm_year + 1900, now_utc->tm_mon + 1, now_utc->tm_mday, ut_dec, SE_GREG_CAL);
            target_end_jd = target_start_jd + (1.0 / 86400.0); 
            printf("\n=== PINPOINT DEHA DASHA FOR EXACT CURRENT CLOCK ===\n");
        } else {
            if (time_provided) {
                double ut_dec = t_hour + (t_min / 60.0) + (t_sec / 3600.0) - location.tz_offset;
                target_start_jd = swe_julday(t_year, t_month, t_day, ut_dec, SE_GREG_CAL);
                target_end_jd = target_start_jd + (1.0 / 86400.0); 
                printf("\n=== PINPOINT DEHA DASHA FOR %02d/%02d/%04d %02d:%02d:%02d ===\n", t_day, t_month, t_year, t_hour, t_min, t_sec);
            } else {
                target_start_jd = swe_julday(t_year, t_month, t_day, 0.0 - location.tz_offset, SE_GREG_CAL);
                target_end_jd = target_start_jd + 1.0;
                printf("\n=== DAILY DEHA DASHA SWEEP ===\n");
            }
        }
        printf("--------------------------------------------------------------------------------------\n");
        printf("%-20s | %-10s | %-19s | %-19s\n", "M-A-P-S-Pr Path", "Deha Lord", "Starts", "Ends");
        printf("--------------------------------------------------------------------------------------\n");

        double nak_size = 360.0 / 27.0; int nak_index = (int)(moon_lon / nak_size); int lord_index = nak_index % 9;
        double fraction_passed = (moon_lon - (nak_index * nak_size)) / nak_size;
        double life_start_jd = tjd_ut - (fraction_passed * dasha_years[lord_index] * dasha_year_len);
        vector<int> path;
        dfs_find_dehas(0, lord_index, life_start_jd, 120.0 * dasha_year_len, target_start_jd, target_end_jd, path);
        printf("--------------------------------------------------------------------------------------\n");
    }

    void export_all_dashas_csv() {
        double nak_size = 360.0 / 27.0; int nak_index = (int)(moon_lon / nak_size); int lord_index = nak_index % 9;
        double fraction_passed = (moon_lon - (nak_index * nak_size)) / nak_size;
        double life_start_jd = tjd_ut - (fraction_passed * dasha_years[lord_index] * dasha_year_len);

        FILE* fp = fopen("vimshottari_full_export.csv", "w");
        if (!fp) { printf("Error creating CSV file!\n"); return; }
        fprintf(fp, "Level_Depth,Level_Name,Path,Active_Lord,Start_Date,End_Date\n");
        printf("\n=== EXPORTING 120-YEAR DASHA HIERARCHY ===\nGenerating roughly 598,000 records... Please wait...\n");

        vector<string> path_names;
        dfs_export_csv(0, lord_index, life_start_jd, 120.0 * dasha_year_len, path_names, fp);
        fclose(fp);
        printf("Success! All dashas have been saved to 'vimshottari_full_export.csv'.\n");
    }

    void dfs_export_csv(int level, int current_lord, double start_jd, double duration, vector<string> path, FILE* fp) {
        if (level >= 6) return;
        double loop_start = start_jd;
        for (int i = 0; i < 9; i++) {
            int p_idx = (current_lord + i) % 9;
            double sub_dur = duration * (dasha_years[p_idx] / 120.0);
            vector<string> new_path = path; new_path.push_back(short_dasha[p_idx]);
            string path_str = "";
            for(size_t j = 0; j < new_path.size(); j++) { path_str += new_path[j]; if(j < new_path.size() - 1) path_str += "-"; }
            fprintf(fp, "%d,%s,%s,%s,%s,%s\n", level + 1, dasha_levels[level], path_str.c_str(), dasha_lords[p_idx], jd_to_string(loop_start).c_str(), jd_to_string(loop_start + sub_dur).c_str());
            dfs_export_csv(level + 1, p_idx, loop_start, sub_dur, new_path, fp);
            loop_start += sub_dur;
        }
    }

// Phase 3: Silent Dasha Fetcher
    void get_active_dasha_lords(double target_jd, int &md_lord, int &ad_lord) const {
        double nak_size = 360.0 / 27.0; 
        int nak_index = (int)(moon_lon / nak_size);
        int lord_index = nak_index % 9;
        double fraction_passed = (moon_lon - (nak_index * nak_size)) / nak_size;
        double life_start_jd = tjd_ut - (fraction_passed * dasha_years[lord_index] * dasha_year_len);

        double cur_start = life_start_jd; 
        double cur_dur = 120.0 * dasha_year_len; 
        int cur_lord = lord_index;

        // Find Mahadasha (MD)
        for (int i = 0; i < 9; i++) {
            int p_idx = (cur_lord + i) % 9;
            double sub_dur = cur_dur * (dasha_years[p_idx] / 120.0);
            if (target_jd >= cur_start && target_jd < cur_start + sub_dur) {
                md_lord = p_idx; cur_dur = sub_dur; cur_lord = p_idx; break;
            }
            cur_start += sub_dur;
        }

        // Find Antardasha (AD)
        double ad_start = cur_start;
        for (int i = 0; i < 9; i++) {
            int p_idx = (cur_lord + i) % 9;
            double sub_dur = cur_dur * (dasha_years[p_idx] / 120.0);
            if (target_jd >= ad_start && target_jd < ad_start + sub_dur) {
                ad_lord = p_idx; break;
            }
            ad_start += sub_dur;
        }
    }
double calculate_tithi_return(int target_year) {
        // 1. Calculate Natal Baseline
        double natal_angle = fmod(moon_lon - sun_lon + 360.0, 360.0);
        int natal_sun_sign = (int)(sun_lon / 30.0);
        int tithi_idx = (int)(natal_angle / 12.0);
        string paksha = (tithi_idx < 15) ? (telugu_mode ? "శుక్ల పక్షం" : "Shukla") : (telugu_mode ? "కృష్ణ పక్షం" : "Krishna");
        
        if (html_mode) {
            printf("<h2 style='margin-top: 20px; color: var(--accent); border-bottom: 1px solid var(--border); padding-bottom: 5px;'>%s</h2>", telugu_mode ? "తిథి ప్రవేశం (వార్షిక జాతక చక్రం)" : "TITHI PRAVESHA (VEDIC BIRTHDAY ENGINE)");
            printf("<div style='background: #1e1e24; padding: 15px; border-radius: 6px; border: 1px solid var(--border); margin-bottom: 20px;'>");
            printf("<table style='width:100%%; text-align:left; border-collapse:collapse; font-size: 14px;'>");
            printf("<tr><td style='padding:8px 0; color:#888; border-bottom: 1px solid #333; width: 40%%;'>%s</td><td style='padding:8px 0; color:#fff; border-bottom: 1px solid #333;'>%s</td></tr>", telugu_mode ? "జన్మ సూర్య రాశి:" : "Natal Sun Sign:", telugu_mode ? get_rashi_name(natal_sun_sign).c_str() : rashi_names[natal_sun_sign]);
            printf("<tr><td style='padding:8px 0; color:#888; border-bottom: 1px solid #333;'>%s</td><td style='padding:8px 0; color:#fff; border-bottom: 1px solid #333;'>%02d° %02d'</td></tr>", telugu_mode ? "సూర్య-చంద్రుల కోణం:" : "Natal Sun-Moon Angle:", (int)natal_angle, (int)((natal_angle - (int)natal_angle) * 60.0));
            printf("<tr><td style='padding:8px 0; color:#888; border-bottom: 1px solid #333;'>%s</td><td style='padding:8px 0; color:#fff; border-bottom: 1px solid #333;'>%s (%s)</td></tr>", telugu_mode ? "జన్మ తిథి:" : "Natal Tithi:", telugu_mode ? te_tithi_names[tithi_idx] : tithi_names[tithi_idx], paksha.c_str());
            printf("<tr><td style='padding:8px 0; color:#888;'>%s</td><td style='padding:8px 0; color:#f1c40f; font-weight:bold;'>%d</td></tr>", telugu_mode ? "లక్ష్య సంవత్సరం:" : "Target Year:", target_year);
            printf("</table></div>");
        } else {
            printf("\n=== TITHI PRAVESHA (VEDIC BIRTHDAY ENGINE) ===\n");
            printf("Natal Sun Sign       : %s\n", rashi_names[natal_sun_sign]);
            printf("Natal Sun-Moon Angle : %02d° %02d'\n", (int)natal_angle, (int)((natal_angle - (int)natal_angle) * 60.0));
            printf("Natal Tithi          : %s (%s)\n", tithi_names[tithi_idx], paksha.c_str());
            printf("Target Year          : %d\n", target_year);
            printf("-----------------------------------------------------------------\n");
        }

        // 2. Find the ~30 day window where the Sun is in the Natal Sign (Cancer) for the target year
        double search_start = swe_julday(target_year, 1, 1, 0.0, SE_GREG_CAL);
        double window_start = 0, window_end = 0;
        bool in_window = false;
        
        for (double jd = search_start; jd < search_start + 365.0; jd += 1.0) {
            double xx[6]; char serr[256];
            swe_calc_ut(jd, SE_SUN, iflag, xx, serr);
            int s_sign = (int)(xx[0] / 30.0);
            
            if (s_sign == natal_sun_sign && !in_window) {
                window_start = jd - 2.0; // Pad by a couple of days
                in_window = true;
            } else if (s_sign != natal_sun_sign && in_window) {
                window_end = jd + 2.0;
                break;
            }
        }
        
        // 3. Sweep the 30-day window to find the exact Sun-Moon Angle match
        double step = 3.0 / 24.0; // 3-hour steps
        double exact_jd = 0;
        bool found = false;
        
        for (double jd = window_start; jd <= window_end; jd += step) {
            double s_xx1[6], m_xx1[6], s_xx2[6], m_xx2[6]; char serr[256];
            swe_calc_ut(jd, SE_SUN, iflag, s_xx1, serr);
            swe_calc_ut(jd, SE_MOON, iflag, m_xx1, serr);
            swe_calc_ut(jd + step, SE_SUN, iflag, s_xx2, serr);
            swe_calc_ut(jd + step, SE_MOON, iflag, m_xx2, serr);
            
            double a1 = fmod(m_xx1[0] - s_xx1[0] + 360.0, 360.0);
            double a2 = fmod(m_xx2[0] - s_xx2[0] + 360.0, 360.0);
            
            // Handle 360-degree wrap-around (e.g., angle goes from 359 to 1)
            if (a2 < a1 && (a1 > 340.0 && a2 < 20.0)) a2 += 360.0;
            double target_a = natal_angle;
            if (target_a < a1 && (a1 > 340.0 && target_a < 20.0)) target_a += 360.0;
            
            if (a1 <= target_a && a2 >= target_a) {
                // Bisection: Drill down to the exact second
                double t_low = jd, t_high = jd + step;
                for (int i = 0; i < 40; i++) {
                    double t_mid = (t_low + t_high) / 2.0;
                    double s_mid[6], m_mid[6];
                    swe_calc_ut(t_mid, SE_SUN, iflag, s_mid, serr);
                    swe_calc_ut(t_mid, SE_MOON, iflag, m_mid, serr);
                    double a_mid = fmod(m_mid[0] - s_mid[0] + 360.0, 360.0);
                    
                    if (a_mid < a1 && (a1 > 340.0 && a_mid < 20.0)) a_mid += 360.0;
                    
                    if (a_mid < target_a) t_low = t_mid;
                    else t_high = t_mid;
                }
                exact_jd = (t_low + t_high) / 2.0;
                found = true;
                break;
            }
        }
        
        if (found) {
            if (html_mode) {
                printf("<div style='background: #2a2a35; padding: 20px; border-radius: 6px; border-left: 5px solid #2ecc71; margin-bottom: 25px;'>");
                printf("<p style='margin: 0 0 5px 0; color: #888; font-size: 13px; text-transform: uppercase; letter-spacing: 1px;'>%s</p>", telugu_mode ? "వార్షిక చక్రం ప్రారంభ సమయం" : "Exact Tithi Return Time");
                printf("<h3 style='margin: 0 0 15px 0; color: #2ecc71; font-size: 1.4em;'>%s</h3>", jd_to_string(exact_jd).c_str());
                printf("<p style='margin: 0 0 15px 0; color: #ccc; font-size: 14px;'>%s</p>", telugu_mode ? "<b>ప్రాముఖ్యత:</b> అత్యంత ముఖ్యం - వార్షిక కర్మ చక్రం ఇక్కడే రీసెట్ అవుతుంది." : "<b>Status:</b> HIGH IMPORTANCE - Annual Karmic Cycle Reset Point");
                
                double s_pos[6], m_pos[6]; char serr[256];
                swe_calc_ut(exact_jd, SE_SUN, iflag, s_pos, serr);
                swe_calc_ut(exact_jd, SE_MOON, iflag, m_pos, serr);
                
                printf("<table class='data-table' style='margin:0;'><tr><th>%s</th><th>%s</th></tr>", telugu_mode ? "గ్రహం" : "Graha", telugu_mode ? "రీసెట్ సమయంలో స్థానం" : "Position at Reset");
                printf("<tr><td><b>%s</b></td><td>%s</td></tr>", telugu_mode ? "సూర్యుడు (Surya)" : "Transit Surya", format_dms(s_pos[0]).c_str());
                printf("<tr><td><b>%s</b></td><td>%s</td></tr>", telugu_mode ? "చంద్రుడు (Chandra)" : "Transit Chandra", format_dms(m_pos[0]).c_str());
                printf("</table></div>\n");
            } else {
                printf("Exact Tithi Return Time : %s (Local Time)\n", jd_to_string(exact_jd).c_str());
                printf("Status                  : HIGH IMPORTANCE - Annual Cycle Reset Point\n");
                
                double s_pos[6], m_pos[6]; char serr[256];
                swe_calc_ut(exact_jd, SE_SUN, iflag, s_pos, serr);
                swe_calc_ut(exact_jd, SE_MOON, iflag, m_pos, serr);
                printf("\n[Planetary Posture at Reset]\n");
                printf("Transit Surya   : %s\n", format_dms(s_pos[0]).c_str());
                printf("Transit Chandra : %s\n", format_dms(m_pos[0]).c_str());
                printf("-----------------------------------------------------------------\n");
            }
            return exact_jd; 
        } else {
            if (html_mode) {
                printf("<p style='color: #e74c3c;'>Error: Could not calculate Tithi Return for this year.</p>");
            } else {
                printf("Error: Could not calculate Tithi Return for this year.\n");
                printf("-----------------------------------------------------------------\n");
            }
            return 0.0;
        }
    }

// ==========================================
    // NAKSHATRA (TARA BALA) BOUNDARY SCANNER
    // ==========================================
    void get_nakshatra_transit_range(int p_idx, double target_jd, long flags, std::string& start_date, std::string& end_date) {
        double xx[6];
        char serr[256];
        
        // FIX: Correct Swiss Ephemeris Mapping
        int planets_se[] = {SE_SUN, SE_MOON, SE_MARS, SE_MERCURY, SE_JUPITER, SE_VENUS, SE_SATURN, node_calc_type, node_calc_type};
        int se_p = (p_idx > 0 && p_idx <= 9) ? planets_se[p_idx - 1] : 0;

        // Helper lambda to instantly fetch longitude and auto-correct for Ketu
        auto get_lon = [&](double jd) {
            swe_calc_ut(jd, se_p, flags, xx, serr);
            double lon = xx[0];
            if (p_idx == 9) lon = fmod(lon + 180.0, 360.0); // Ketu is exactly 180° from Rahu
            return lon;
        };

        double current_lon = get_lon(target_jd);
        int current_nak = (int)(current_lon / (360.0 / 27.0));

        // Set adaptive step size based on planet speed to optimize execution loops
        double step = 1.0; 
        if (p_idx == 2) step = 0.05; // Moon moves fast (~13° per day)
        else if (p_idx == 7 || p_idx == 8 || p_idx == 9) step = 4.0; // Saturn and Nodes move slow

        // 1. Scan backward for Nakshatra entry date
        double jd_start = target_jd;
        while (true) {
            double lon = get_lon(jd_start);
            int nak = (int)(lon / (360.0 / 27.0));
            if (nak != current_nak) {
                double low = jd_start, high = jd_start + step;
                for (int iter = 0; iter < 12; iter++) {
                    double mid = (low + high) / 2.0;
                    if ((int)(get_lon(mid) / (360.0 / 27.0)) == current_nak) high = mid;
                    else low = mid;
                }
                jd_start = high;
                break;
            }
            jd_start -= step;
            if (target_jd - jd_start > 1100) { jd_start = target_jd; break; } // Safety escape
        }

        // 2. Scan forward for Nakshatra exit date
        double jd_end = target_jd;
        while (true) {
            double lon = get_lon(jd_end);
            int nak = (int)(lon / (360.0 / 27.0));
            if (nak != current_nak) {
                double low = jd_end - step, high = jd_end;
                for (int iter = 0; iter < 12; iter++) {
                    double mid = (low + high) / 2.0;
                    if ((int)(get_lon(mid) / (360.0 / 27.0)) == current_nak) low = mid;
                    else high = mid;
                }
                jd_end = low;
                break;
            }
            jd_end += step;
            if (jd_end - target_jd > 1100) { jd_end = target_jd; break; } // Safety escape
        }

        start_date = jd_to_string(jd_start).substr(0, 10);
        end_date = jd_to_string(jd_end).substr(0, 10);
    }

void calculate_transits(int t_year, int t_month, int t_day, int t_hour, int t_min, int t_sec, bool use_current_date, bool is_web_mode = false) {
        double trans_jd; int p_y = t_year, p_m = t_month, p_d = t_day, p_h = t_hour, p_min = t_min, p_s = t_sec;
        if (use_current_date) {
            time_t t = time(nullptr); tm* now_utc = gmtime(&t);
            double ut_dec = now_utc->tm_hour + (now_utc->tm_min / 60.0) + (now_utc->tm_sec / 3600.0);
            trans_jd = swe_julday(now_utc->tm_year + 1900, now_utc->tm_mon + 1, now_utc->tm_mday, ut_dec, SE_GREG_CAL);
            int y, m, d; double jut; swe_revjul(trans_jd + (location.tz_offset / 24.0), SE_GREG_CAL, &y, &m, &d, &jut);
            p_y = y; p_m = m; p_d = d; p_h = (int)jut; p_min = (int)((jut - p_h) * 60.0); p_s = (int)round((((jut - p_h) * 60.0) - p_min) * 60.0);
        } else {
            double ut_dec = t_hour + (t_min / 60.0) + (t_sec / 3600.0) - location.tz_offset;
            trans_jd = swe_julday(t_year, t_month, t_day, ut_dec, SE_GREG_CAL);
        }

        if (!av_calculated) calculate_ashtakavarga(true); 
        
        int md_lord = -1, ad_lord = -1;
        get_active_dasha_lords(trans_jd, md_lord, ad_lord);

        // --- TRANSIT TABLE HEADER ---
        if (telugu_mode) {
            if (html_mode) {
                printf("<h2 style='margin-top: 20px; margin-bottom: 10px; color: var(--accent);'>గోచారం (గ్రహ సంచారం) తేదీ: %02d/%02d/%04d సమయం: %02d:%02d:%02d</h2>", p_d, p_m, p_y, p_h, p_min, p_s);
                printf("<p style='color: #888; margin-top: 0; margin-bottom: 15px;'>ప్రస్తుత దశ: <b>%s మహా దశ / %s అంతర్ దశ</b></p>", get_dasha_lord(md_lord).c_str(), get_dasha_lord(ad_lord).c_str());
                printf("<table class='data-table' style='margin-top: 0;'><tr><th>గ్రహం</th><th>సంచార రాశి</th><th>నక్షత్రం (పాదం)</th><th>తార (నవతార)</th><th>జన్మ రాశి</th><th>చంద్రుని నుండి</th><th>లగ్నం నుండి</th><th>చూసే రాశులు (దృష్టి)</th></tr>");
            } else {
                printf("\n=== గోచారం (గ్రహ సంచారం) తేదీ: %02d/%02d/%04d సమయం: %02d:%02d:%02d ===\n", p_d, p_m, p_y, p_h, p_min, p_s);
                printf("ప్రస్తుత దశ: %s మహా దశ / %s అంతర్ దశ\n", get_dasha_lord(md_lord).c_str(), get_dasha_lord(ad_lord).c_str());
                printf("------------------------------------------------------------------------------------------------------------------------------------------------------------------------\n");
                printf("%-14s | %-15s | %-20s | %-20s | %-12s | %-14s | %-12s | %-25s\n", "గ్రహం", "సంచార రాశి", "నక్షత్రం (పాదం)", "తార (నవతార)", "జన్మ రాశి", "చంద్రుని నుండి", "లగ్నం నుండి", "చూసే రాశులు (దృష్టి)");
                printf("------------------------------------------------------------------------------------------------------------------------------------------------------------------------\n");
            }
        } else {
            if (html_mode) {
                printf("<h2 style='margin-top: 20px; margin-bottom: 10px; color: var(--accent);'>PLANETARY TRANSITS (GOCHAR) FOR %02d/%02d/%04d %02d:%02d:%02d</h2>", p_d, p_m, p_y, p_h, p_min, p_s);
                printf("<p style='color: #888; margin-top: 0; margin-bottom: 15px;'>Current Operating Dasha: <b>%s Mahadasha / %s Antardasha</b></p>", dasha_lords[md_lord], dasha_lords[ad_lord]);
                printf("<table class='data-table' style='margin-top: 0;'><tr><th>Graha</th><th>Transit Sign</th><th>Nakshatra (Pada)</th><th>Tara (Navatara)</th><th>Natal Sign</th><th>From Natal Mo</th><th>From Natal Asc</th><th>Aspected Signs</th></tr>");
            } else {
                printf("\n=== PLANETARY TRANSITS (GOCHAR) FOR %02d/%02d/%04d %02d:%02d:%02d ===\n", p_d, p_m, p_y, p_h, p_min, p_s);
                printf("Current Operating Dasha: %s Mahadasha / %s Antardasha\n", dasha_lords[md_lord], dasha_lords[ad_lord]);
                printf("------------------------------------------------------------------------------------------------------------------------------------------------------------------------\n");
                printf("%-14s | %-15s | %-20s | %-20s | %-12s | %-13s | %-13s | %-25s\n", "Graha", "Transit Sign", "Nakshatra (Pada)", "Tara (Navatara)", "Natal Sign", "From Natal Mo", "From Natal Asc", "Aspected Signs");
                printf("------------------------------------------------------------------------------------------------------------------------------------------------------------------------\n");
            }
        }

        double t_cusps[13], t_ascmc[10];
        swe_houses_ex(trans_jd, iflag, location.lat, location.lon, 'P', t_cusps, t_ascmc);
        double t_lagna = t_ascmc[0];
        
        int planets[] = {SE_SUN, SE_MOON, SE_MARS, SE_MERCURY, SE_JUPITER, SE_VENUS, SE_SATURN, node_calc_type};
        double xx[6]; char serr[256];
        int natal_mo_rashi = planet_rashis[2]; int natal_asc_rashi = planet_rashis[0]; 
        int natal_mo_nak = (int)(moon_lon / (360.0 / 27.0));

        map<int, vector<TransitHit>> transit_triggers; 
        int t_rashis[10];

        for (int i = 0; i <= 9; i++) {
            double trans_lon;
            if (i == 0) { 
                trans_lon = t_lagna; 
            } else if (i < 9) { 
                swe_calc_ut(trans_jd, planets[i-1], iflag, xx, serr); 
                trans_lon = xx[0]; 
            } else { 
                swe_calc_ut(trans_jd, node_calc_type, iflag, xx, serr); 
                trans_lon = fmod(xx[0] + 180.0, 360.0); 
            }
            
            int trans_rashi = (int)(trans_lon / 30.0); t_rashis[i] = trans_rashi;

            // --- RETROGRADE DETECTION INDICATOR FOR TRANSIT TABLE ---
            double lon_prev = get_planet_lon_on_jd(i, trans_jd - 0.01);
            double d_mv = fmod(trans_lon - lon_prev + 360.0, 360.0);
            if (d_mv > 180.0) d_mv -= 360.0;
            bool is_retro_flag = (d_mv < 0.0);

            string p_print_name = (i == 0) ? (telugu_mode ? "లగ్నం" : "Lagna") : (telugu_mode ? get_planet_name(i) : p_names_full[i]);
            if (is_retro_flag && i >= 3 && i <= 7) p_print_name += " (R)";
            
            int trans_nak = (int)(trans_lon / (360.0 / 27.0));
            int pada = (int)((trans_lon - (trans_nak * (360.0 / 27.0))) / ((360.0 / 27.0) / 4.0)) + 1;
            string nak_pada = get_nak_name(trans_nak) + " " + to_string(pada);
            
            int tara_idx = (trans_nak - natal_mo_nak + 27) % 9;

            int nat_rashi = planet_rashis[i];
            int from_mo = (trans_rashi - natal_mo_rashi + 12) % 12 + 1;
            int from_asc = (trans_rashi - natal_asc_rashi + 12) % 12 + 1;

            string t_sign = format_dms(trans_lon);
            string t_name = get_tara(tara_idx);
            string short_tara = t_name.substr(0, t_name.find(" ("));

            vector<int> a_rashis; int r = trans_rashi;
            a_rashis.push_back((r + 6) % 12); 
            if (i == 3) { a_rashis.push_back((r + 3) % 12); a_rashis.push_back((r + 7) % 12); } 
            else if (i == 5 || i == 8 || i == 9) { a_rashis.push_back((r + 4) % 12); a_rashis.push_back((r + 8) % 12); } 
            else if (i == 7) { a_rashis.push_back((r + 2) % 12); a_rashis.push_back((r + 9) % 12); } 

            string asp_str = "";
            for (size_t a = 0; a < a_rashis.size(); a++) {
                asp_str += get_rashi_name(a_rashis[a]);
                if (a < a_rashis.size() - 1) asp_str += ", ";
            }

            if (html_mode) {
                printf("<tr><td>%s</td><td>%s</td><td>%s</td><td>%s</td><td>%s</td><td>%d</td><td>%d</td><td>%s</td></tr>", 
                    p_print_name.c_str(), t_sign.c_str(), nak_pada.c_str(), short_tara.c_str(), 
                    telugu_mode ? get_rashi_name(nat_rashi).c_str() : rashi_names[nat_rashi], from_mo, from_asc, asp_str.c_str());
            } else {
                if (telugu_mode) {
                    printf("%-14s | %-15s | %-20s | %-20s | %-12s | %s %-3d | %s %-3d | %-25s\n", 
                        p_print_name.c_str(), t_sign.c_str(), nak_pada.c_str(), short_tara.c_str(), get_rashi_name(nat_rashi).c_str(), "భావం", from_mo, "భావం", from_asc, asp_str.c_str());
                } else {
                    printf("%-14s | %-15s | %-20s | %-20s | %-12s | %-13d | %-13d | %-25s\n", 
                        p_print_name.c_str(), t_sign.c_str(), nak_pada.c_str(), short_tara.c_str(), rashi_names[nat_rashi], from_mo, from_asc, asp_str.c_str());
                }       
            }
            
            for (int np = 0; np <= 9; np++) {
                if (planet_rashis[np] == trans_rashi) {
                    transit_triggers[i].push_back({np == 0 ? (telugu_mode ? "లగ్నం" : "Lagna") : get_planet_name(np), telugu_mode ? "కలయిక (1వ భావం)" : "Conjuncts (1st House hit)"});
                }
            }
            
            for (int asp_rashi : a_rashis) {
                for (int np = 0; np <= 9; np++) {
                    if (planet_rashis[np] == asp_rashi) {
                        int asp_num = (asp_rashi - r + 12) % 12 + 1;
                        transit_triggers[i].push_back({np == 0 ? (telugu_mode ? "లగ్నం" : "Lagna") : get_planet_name(np), telugu_mode ? "దృష్టి (" + to_string(asp_num) + "వ భావం)" : "Aspects (" + to_string(asp_num) + "th House hit)"});
                    }
                }
            }
            
            // ==========================================
            // GOCHARA TIMELINE SWEEPER & TEXT INJECTION
            // ==========================================
            if (i == 1 || i == 3 || i == 5 || i == 7 || i == 8 || i == 9) {
                double step = (i == 1 || i == 3) ? 1.0 : 5.0;
                
                double jd_in = trans_jd;
                while ((int)(get_planet_lon_on_jd(i, jd_in) / 30.0) == trans_rashi) jd_in -= step;
                while ((int)(get_planet_lon_on_jd(i, jd_in) / 30.0) != trans_rashi) jd_in += 1.0;

                double jd_out = trans_jd;
                while ((int)(get_planet_lon_on_jd(i, jd_out) / 30.0) == trans_rashi) jd_out += step;
                while ((int)(get_planet_lon_on_jd(i, jd_out) / 30.0) != trans_rashi) jd_out -= 1.0;
                
                string date_range = "[ " + jd_to_string(jd_in).substr(0,10) + "  >>  " + jd_to_string(jd_out).substr(0,10) + " ]";
                
                int r_sav = sav_scores[trans_rashi];

                string nak_start_dt, nak_end_dt;
                get_nakshatra_transit_range(i, trans_jd, iflag, nak_start_dt, nak_end_dt);

                string date_injection = html_mode ? " <span style='color: var(--accent); font-weight: bold;'>[ " + nak_start_dt + " &rarr; " + nak_end_dt + " ]</span>"
                                                  : " [ " + nak_start_dt + " -> " + nak_end_dt + " ]";

                string gochar_text_en_mo = get_gochar_text(i, from_mo, r_sav, tara_idx);
                string gochar_text_te_mo = te_get_gochar_text(i, from_mo, r_sav, tara_idx);
                
                string gochar_text_en_asc = get_gochar_text(i, from_asc, r_sav, tara_idx);
                string gochar_text_te_asc = te_get_gochar_text(i, from_asc, r_sav, tara_idx);

                size_t pos_en = gochar_text_en_mo.find(" star");
                if (pos_en != string::npos) gochar_text_en_mo.insert(pos_en + 5, date_injection); 
                
                string target_te_phrase = " నక్షత్రం";
                size_t pos_te = gochar_text_te_mo.find(target_te_phrase);
                if (pos_te != string::npos) gochar_text_te_mo.insert(pos_te + target_te_phrase.length(), date_injection); 
                
                string gochar_payload = "";

                if (html_mode) {
                    gochar_payload = string(telugu_mode ? "<b>కాల వ్యవధి:</b> " : "<b>Timeline:</b> ") + date_range + "<br><br>";
                    gochar_payload += "<div style='margin-bottom: 10px; padding: 10px; background: rgba(52, 152, 219, 0.1); border-left: 3px solid #3498db;'>";
                    gochar_payload += string("<b style='color:#3498db;'>") + (telugu_mode ? "చంద్రుని నుండి (మానసిక & సామాజిక ప్రభావం):" : "From Moon (Mental & Social Impact):") + "</b><br>";
                    gochar_payload += (telugu_mode ? gochar_text_te_mo : gochar_text_en_mo);
                    gochar_payload += "</div>";
                    
                    gochar_payload += "<div style='padding: 10px; background: rgba(46, 204, 113, 0.1); border-left: 3px solid #2ecc71;'>";
                    gochar_payload += string("<b style='color:#2ecc71;'>") + (telugu_mode ? "లగ్నం నుండి (భౌతిక & వాస్తవిక ప్రభావం):" : "From Lagna (Physical & Material Impact):") + "</b><br>";
                    gochar_payload += (telugu_mode ? gochar_text_te_asc : gochar_text_en_asc);
                    gochar_payload += "</div>";
                } else {
                    gochar_payload = string(telugu_mode ? "కాల వ్యవధి: " : "Timeline: ") + date_range + "\n";
                    gochar_payload += string("        ") + (telugu_mode ? "▶ చంద్రుని నుండి (మానసిక & సామాజిక ప్రభావం): " : "▶ From Moon (Mental & Social Impact): ") + "\n        " + (telugu_mode ? gochar_text_te_mo : gochar_text_en_mo) + "\n";
                    gochar_payload += string("        ") + (telugu_mode ? "▶ లగ్నం నుండి (భౌతిక & వాస్తవిక ప్రభావం): " : "▶ From Lagna (Physical & Material Impact): ") + "\n        " + (telugu_mode ? gochar_text_te_asc : gochar_text_en_asc);
                }
                
                transit_triggers[i].push_back({"GOCHAR_RESULT", gochar_payload});                
            }
        }
        
        if (html_mode) {
            printf("</table>\n");
        } else {
            printf("------------------------------------------------------------------------------------------------------------------------------------------------------------------------\n");
        }

        // =========================================================================
        // VISUAL TRANSIT RASHI CHART GENERATION (ANSI 17-CHAR WRAPPER)
        // =========================================================================
        if (html_mode) {
            auto get_t_planets = [&](int rashi) -> string {
                string res = "";
                const char* p_colors[] = {
                    "#f1c40f", "#ff6b81", "#ffffff", "#e84118", "#2ed573", 
                    "#f1c40f", "#ff9ff3", "#1e90ff", "#a29bfe", "#ced6e0"
                };

                if (t_rashis[0] == rashi) {
                    res += "<span style='color:" + string(p_colors[0]) + ";'>" + (telugu_mode ? "లగ్న" : "Asc") + "</span> ";
                }
                for (int i = 1; i <= 9; i++) {
                    if (t_rashis[i] == rashi) {
                        res += "<span style='color:" + string(p_colors[i]) + ";'>" + get_short_planet(i) + "</span> ";
                    }
                }
                if (!res.empty() && res.back() == ' ') res.pop_back(); 
                return res;
            };

            printf("<h3 style='color: var(--accent); margin-top: 25px; margin-bottom: 10px;'>%s</h3>", telugu_mode ? "గోచార రాశి చక్రం (Transit Chart)" : "Transit Rasi Chart (Gochar)");
            printf("<table class='rasi-table'>");
            printf("<tr><td><div style='font-weight:bold; font-size:1.05em; letter-spacing:0.5px;'>%s</div></td><td><div style='font-weight:bold; font-size:1.05em; letter-spacing:0.5px;'>%s</div></td><td><div style='font-weight:bold; font-size:1.05em; letter-spacing:0.5px;'>%s</div></td><td><div style='font-weight:bold; font-size:1.05em; letter-spacing:0.5px;'>%s</div></td></tr>", 
                get_t_planets(11).c_str(), get_t_planets(0).c_str(), get_t_planets(1).c_str(), get_t_planets(2).c_str());
            printf("<tr><td><div style='font-weight:bold; font-size:1.05em; letter-spacing:0.5px;'>%s</div></td><td colspan='2' rowspan='2' class='rasi-center'><b>%s</b></td><td><div style='font-weight:bold; font-size:1.05em; letter-spacing:0.5px;'>%s</div></td></tr>", 
                get_t_planets(10).c_str(), telugu_mode ? "గోచార చక్రం<br>(Transit)" : "TRANSIT CHART<br>(Gochar)", get_t_planets(3).c_str());
            printf("<tr><td><div style='font-weight:bold; font-size:1.05em; letter-spacing:0.5px;'>%s</div></td><td><div style='font-weight:bold; font-size:1.05em; letter-spacing:0.5px;'>%s</div></td></tr>", 
                get_t_planets(9).c_str(), get_t_planets(4).c_str());
            printf("<tr><td><div style='font-weight:bold; font-size:1.05em; letter-spacing:0.5px;'>%s</div></td><td><div style='font-weight:bold; font-size:1.05em; letter-spacing:0.5px;'>%s</div></td><td><div style='font-weight:bold; font-size:1.05em; letter-spacing:0.5px;'>%s</div></td><td><div style='font-weight:bold; font-size:1.05em; letter-spacing:0.5px;'>%s</div></td></tr>", 
                get_t_planets(8).c_str(), get_t_planets(7).c_str(), get_t_planets(6).c_str(), get_t_planets(5).c_str());
            printf("</table>\n");
        } else {
            string p_abbr[10] = {"As", "Su", "Mo", "Ma", "Me", "Ju", "Ve", "Sa", "Ra", "Ke"};
            string ansi_colors[10] = {
                "\033[1;36m", "\033[1;31m", "\033[1;37m", "\033[1;31m", "\033[1;32m", 
                "\033[1;33m", "\033[1;37m", "\033[1;34m", "\033[1;35m", "\033[1;35m"
            };

            int p_counts[12] = {0};
            string r_line1[12], r_line2[12];
            int vis1[12] = {0}, vis2[12] = {0};
            for(int r=0; r<12; r++) { r_line1[r] = ""; r_line2[r] = ""; }

            for(int p=0; p<=9; p++) { 
                int r = t_rashis[p];
                string en_abbr = telugu_mode ? te_short_p_names[p] : p_abbr[p];
                if(p==0) en_abbr = telugu_mode ? "లగ్న" : "As";
                
                string color_abbr = ansi_colors[p] + en_abbr + "\033[0m";
                int vis_len = 0; for(char c : en_abbr) if((c & 0xC0) != 0x80) vis_len++;
                
                if (p_counts[r] < 3) {
                    if (p_counts[r] > 0) { r_line1[r] += " "; vis1[r]++; }
                    r_line1[r] += color_abbr; vis1[r] += vis_len;
                } else {
                    if (p_counts[r] > 3) { r_line2[r] += " "; vis2[r]++; }
                    r_line2[r] += color_abbr; vis2[r] += vis_len;
                }
                p_counts[r]++;
            }

            auto pad_cell = [](string raw, int vis_len) {
                string res = " " + raw; 
                int spaces = 16 - vis_len; 
                if (spaces > 0) res.append(spaces, ' ');
                return res;
            };

            for(int r=0; r<12; r++) {
                r_line1[r] = pad_cell(r_line1[r], vis1[r]);
                r_line2[r] = pad_cell(r_line2[r], vis2[r]);
            }

            auto center_text = [](string s, int width) {
                int vis_len = 0;
                for(char c : s) if((c & 0xC0) != 0x80) vis_len++;
                int pad_l = (width - vis_len) / 2;
                int pad_r = width - vis_len - pad_l;
                if(pad_l < 0) pad_l = 0; if(pad_r < 0) pad_r = 0;
                return string(pad_l, ' ') + s + string(pad_r, ' ');
            };

            string sep = "+-----------------+-----------------+-----------------+-----------------+";
            string b = "                 ";
            string center_gap = "                                   ";

            printf("\n[%s]\n", telugu_mode ? "గోచార రాశి చక్రం" : "TRANSIT CHART (GOCHAR)");
            printf("%s\n", sep.c_str());
            printf("|%s|%s|%s|%s|\n", b.c_str(), b.c_str(), b.c_str(), b.c_str());
            printf("|%s|%s|%s|%s|\n", r_line1[11].c_str(), r_line1[0].c_str(), r_line1[1].c_str(), r_line1[2].c_str());
            printf("|%s|%s|%s|%s|\n", r_line2[11].c_str(), r_line2[0].c_str(), r_line2[1].c_str(), r_line2[2].c_str());
            printf("%s\n", sep.c_str());
            printf("|%s|%s|%s|\n", b.c_str(), center_gap.c_str(), b.c_str());
            
            string title1 = telugu_mode ? "గోచార చక్రం" : "TRANSIT CHART";
            string title2 = "(Gochar)";
            printf("|%s|%s|%s|\n", r_line1[10].c_str(), center_text(title1, 35).c_str(), r_line1[3].c_str());
            printf("|%s|%s|%s|\n", r_line2[10].c_str(), center_text(title2, 35).c_str(), r_line2[3].c_str());
            
            printf("+-----------------+                                   +-----------------+\n");
            printf("|%s|                                   |%s|\n", b.c_str(), b.c_str());
            printf("|%s|                                   |%s|\n", r_line1[9].c_str(), r_line1[4].c_str());
            printf("|%s|                                   |%s|\n", r_line2[9].c_str(), r_line2[4].c_str());
            printf("%s\n", sep.c_str());
            printf("|%s|%s|%s|%s|\n", b.c_str(), b.c_str(), b.c_str(), b.c_str());
            printf("|%s|%s|%s|%s|\n", r_line1[8].c_str(), r_line1[7].c_str(), r_line1[6].c_str(), r_line1[5].c_str());
            printf("|%s|%s|%s|%s|\n", r_line2[8].c_str(), r_line2[7].c_str(), r_line2[6].c_str(), r_line2[5].c_str());
            printf("%s\n", sep.c_str());
        }

        // =========================================================================
        // PART A: THE NARRATIVE TIMELINE (For the User)
        // =========================================================================
        if (html_mode) {
            printf("<h2 style='margin-top: 30px; margin-bottom: 15px; color: var(--accent);'>%s</h2>", telugu_mode ? "గోచార ఫలితాలు (DYNAMIC TRANSIT PREDICTIONS)" : "DYNAMIC TRANSIT PREDICTIONS (GOCHARA PHALA)");
        } else {
            printf("\n[PHASE 3: TRANSIT SYNTHESIS (Dasha, AV Filtering & Gochara Phala)]\n");
            if (telugu_mode) {
                printf("=========================================================================================\n");
                printf("=== గోచార ఫలితాలు (DYNAMIC TRANSIT PREDICTIONS) ===\n");
                printf("=========================================================================================\n");
            } else {
                printf("=========================================================================================\n");
                printf("=== DYNAMIC TRANSIT PREDICTIONS (GOCHARA PHALA) ===\n");
                printf("=========================================================================================\n");
            }
        }

        int major_planets[] = {1, 3, 5, 7, 8, 9};
        
        for (int i = 0; i < 6; i++) {
            int mp = major_planets[i];
            if (transit_triggers.find(mp) != transit_triggers.end() && !transit_triggers[mp].empty()) {
                
                string gochar_text = "";
                for (auto hit : transit_triggers[mp]) {
                    if (hit.p_name == "GOCHAR_RESULT") {
                        gochar_text = hit.hit_type;
                        break; 
                    }
                }
                
                if (gochar_text != "") {
                    int d_map[] = {-1, 2, 3, 4, 8, 6, 1, 7, 5, 0}; 
                    bool is_dasha_lord = (d_map[mp] == md_lord || d_map[mp] == ad_lord);
                    string dasha_alert = is_dasha_lord ? (telugu_mode ? " [ప్రస్తుత దశా నాథుడు]" : " [ACTIVE DASHA LORD]") : "";

                    string av_alert = "";
                    if (mp < 8) {
                        int r = t_rashis[mp];
                        int r_sav = sav_scores[r];
                        if (r_sav >= 28) av_alert = telugu_mode ? " | శుభ బలం (SAV: " + to_string(r_sav) + ")" : " | High Support (SAV: " + to_string(r_sav) + ")";
                        else if (r_sav <= 24) av_alert = telugu_mode ? " | ప్రతికూలం (SAV: " + to_string(r_sav) + ")" : " | Low Support (SAV: " + to_string(r_sav) + ")";
                        else av_alert = telugu_mode ? " | మధ్యస్థం (SAV: " + to_string(r_sav) + ")" : " | Average (SAV: " + to_string(r_sav) + ")";
                    }

                    if (html_mode) {
                        printf("<div style='margin-bottom:15px; padding:15px; background:#2a2a35; border-left:4px solid var(--accent); border-radius:4px;'>");
                        printf("<h4 style='margin-top:0; color:#e0e0e0;'>%s %s <span style='color:#888; font-size:12px;'>(%s %d%s)</span> <span style='color:var(--term-text); font-size:12px;'>%s%s</span></h4>", 
                               telugu_mode ? get_planet_name(mp).c_str() : p_names_full[mp],
                               telugu_mode ? "గమనము" : "TRANSIT",
                               telugu_mode ? "ప్రస్తుతం" : "Currently in",
                               (t_rashis[mp] - natal_asc_rashi + 12) % 12 + 1,
                               telugu_mode ? "వ భావంలో" : "th House",
                               dasha_alert.c_str(), av_alert.c_str());
                        printf("<div style='margin:5px 0; font-size:14px; line-height:1.6;'>%s</div>", gochar_text.c_str());
                        printf("</div>\n");
                    } else {
                        if (telugu_mode) {
                            printf("\n⭐ %s గమనము (ప్రస్తుతం %dవ భావంలో)%s%s\n", get_planet_name(mp).c_str(), (t_rashis[mp] - natal_asc_rashi + 12) % 12 + 1, dasha_alert.c_str(), av_alert.c_str());
                            printf("   %s\n", gochar_text.c_str());
                        } else {
                            printf("\n⭐ %s TRANSIT (Currently in %dth House)%s%s\n", p_names_full[mp], (t_rashis[mp] - natal_asc_rashi + 12) % 12 + 1, dasha_alert.c_str(), av_alert.c_str());
                            printf("   %s\n", gochar_text.c_str());
                        }
                    }
                }
            }
        }
        
        // =========================================================================
        // MULTI-PEAK LOCAL MINIMA FINDER (COMPOUND BUBBLE FIX)
        // =========================================================================
        auto find_all_peaks = [&](int p_idx, double target_lon, double e_in, double e_out) {
            vector<double> peaks;
            double step = 1.0 / 24.0;
            
            auto get_lon = [&](double jd) {
                double xx[6]; char serr[256];
                if (p_idx < 9) { swe_calc_ut(jd, planets[p_idx-1], iflag, xx, serr); return xx[0]; }
                else { swe_calc_ut(jd, node_calc_type, iflag, xx, serr); return fmod(xx[0] + 180.0, 360.0); }
            };
            
            auto get_dist = [](double p1, double p2) {
                double d = std::abs(p1 - p2);
                if (d > 180.0) d = 360.0 - d;
                return d;
            };
            
            double prev_d = get_dist(get_lon(e_in - step), target_lon);
            double curr_d = get_dist(get_lon(e_in), target_lon);
            
            for (double d = e_in + step; d <= e_out + step; d += step) {
                double next_d = get_dist(get_lon(d), target_lon);
                
                if (curr_d < prev_d && curr_d < next_d) {
                    double exact_peak = d - step;
                    double min_exact = curr_d;
                    for (double t = d - step * 2.0; t <= d; t += (1.0 / 1440.0)) {
                        double tmp_d = get_dist(get_lon(t), target_lon);
                        if (tmp_d < min_exact) { min_exact = tmp_d; exact_peak = t; }
                    }
                    if (min_exact <= 0.1) {
                        peaks.push_back(exact_peak);
                    }
                }
                prev_d = curr_d;
                curr_d = next_d;
            }
            
            if (peaks.empty()) {
                double exact_peak = e_in;
                double min_exact = 999.0;
                for (double t = e_in; t <= e_out; t += (1.0 / 1440.0)) {
                    double tmp_d = get_dist(get_lon(t), target_lon);
                    if (tmp_d < min_exact) { min_exact = tmp_d; exact_peak = t; }
                }
                peaks.push_back(exact_peak);
            }
            return peaks;
        };

        // =========================================================================
        // PART B: TECHNICAL TELEMETRY (Hidden in Web UI to prevent clutter)
        // =========================================================================
        if (!html_mode) {
            if (telugu_mode) {
                printf("\n------------------------------------------------------------------------------------------------------------------------------------------\n");
                printf("[సాంకేతిక గోచార దృష్టి (TECHNICAL TRANSIT HITS ON NATAL CHART)]\n");
            } else {
                printf("\n------------------------------------------------------------------------------------------------------------------------------------------\n");
                printf("[TECHNICAL TRANSIT HITS ON NATAL CHART]\n");
            }

            for (int i = 0; i < 6; i++) {
                int mp = major_planets[i];
                if (transit_triggers.find(mp) != transit_triggers.end() && !transit_triggers[mp].empty()) {
                    
                    bool has_hits = false;
                    for (auto hit : transit_triggers[mp]) {
                        if (hit.p_name != "GOCHAR_RESULT") { has_hits = true; break; }
                    }

                    if (has_hits) {
                        int d_map[] = {-1, 2, 3, 4, 8, 6, 1, 7, 5, 0}; 
                        bool is_dasha_lord = (d_map[mp] == md_lord || d_map[mp] == ad_lord);
                        string dasha_alert = is_dasha_lord ? (telugu_mode ? " [ప్రస్తుత దశా నాథుడు]" : " [ACTIVE DASHA LORD]") : "";

                        string av_alert = "";
                        if (mp < 8) {
                            int r = t_rashis[mp];
                            int r_sav = sav_scores[r];
                            int r_bav = bav_scores[mp-1][r]; 
                            if (r_sav >= 28 && r_bav >= 4) av_alert = telugu_mode ? " -> శుభ బలం (SAV: " + to_string(r_sav) + ", BAV: " + to_string(r_bav) + ")" : " -> High Support (SAV: " + to_string(r_sav) + ", BAV: " + to_string(r_bav) + ")";
                            else if (r_sav <= 24 || r_bav <= 2) av_alert = telugu_mode ? " -> తీవ్ర ప్రతికూలం (Weak AV! SAV: " + to_string(r_sav) + ", BAV: " + to_string(r_bav) + ")" : " -> HIGH FRICTION (Weak AV! SAV: " + to_string(r_sav) + ", BAV: " + to_string(r_bav) + ")";
                            else av_alert = telugu_mode ? " -> మధ్యస్థం (SAV: " + to_string(r_sav) + ")" : " -> Average Environment (SAV: " + to_string(r_sav) + ")";
                        }

                        if (telugu_mode) printf("  => గోచార %s%s%s కింది గ్రహాలను (జన్మ కుండలిలో) తాకుతోంది:\n", get_planet_name(mp).c_str(), dasha_alert.c_str(), av_alert.c_str());
                        else printf("  => Transit %s%s%s is hitting:\n", p_names_full[mp], dasha_alert.c_str(), av_alert.c_str());
                        
                        for (auto hit : transit_triggers[mp]) {
                            if (hit.p_name != "GOCHAR_RESULT") {
                                if (telugu_mode) printf("     * %-25s -> జన్మ %s\n", hit.hit_type.c_str(), hit.p_name.c_str());
                                else printf("     * %-30s -> Natal %s\n", hit.hit_type.c_str(), hit.p_name.c_str());
                            }
                        }
                    }
                }
            }
            printf("------------------------------------------------------------------------------------------------------------------------------------------\n");
        }
        
        fflush(stdout); 

        // ==============================================================================
        // [PHASE 4: VULNERABILITY & DESTRUCTION MATRIX]
        // ==============================================================================
        if (!is_web_mode) {
                
            printf("\n[PHASE 4: VULNERABILITY & DESTRUCTION MATRIX]\n");

            double nav_64_lon = fmod(moon_lon + 210.0, 360.0);
            double drek_22_lon = fmod(lagna_lon + 210.0, 360.0);
            // Wrap-safe forward midpoint from Rahu to Moon (prevents 180° flip across 0° Mesha)
            double bhrigu_bindu = norm_lon_360(planet_lons[8] + norm_lon_360(moon_lon - planet_lons[8]) / 2.0);

            int d9_lagna_rashi = (int)(fmod(lagna_lon * 9.0, 360.0) / 30.0);
            double d9_proj_lon = (d9_lagna_rashi * 30.0) + fmod(lagna_lon, 30.0);

            double geopos[3] = {location.lon, location.lat, 0.0};
            double trise, tset, next_rise; char serr_g[256];
            swe_rise_trans(tjd_ut - 0.5, SE_SUN, NULL, iflag, SE_CALC_RISE, geopos, 0, 0, &trise, serr_g);
            swe_rise_trans(tjd_ut - 0.5, SE_SUN, NULL, iflag, SE_CALC_SET, geopos, 0, 0, &tset, serr_g);
            swe_rise_trans(tjd_ut + 0.5, SE_SUN, NULL, iflag, SE_CALC_RISE, geopos, 0, 0, &next_rise, serr_g);

            int weekday = (int)(floor(tjd_ut + location.tz_offset / 24.0 + 1.5)) % 7; 
            bool is_day_birth = (tjd_ut >= trise && tjd_ut < tset);
            double duration = is_day_birth ? (tset - trise) : (next_rise - tset);
            int saturn_part = (6 - (is_day_birth ? weekday : (weekday + 4) % 7) + 7) % 7;
            double gulika_ut = (is_day_birth ? trise : tset) + (saturn_part * (duration / 8.0));
            
            double g_cusps[13], g_ascmc[10];
            swe_houses_ex(gulika_ut, iflag, location.lat, location.lon, 'P', g_cusps, g_ascmc);
            double gulika_lon = g_ascmc[0];

            int l_rashi = planet_rashis[0];
            int maraka_2 = (l_rashi + 1) % 12;
            int maraka_7 = (l_rashi + 6) % 12;

            int badhaka_rashi;
            if (l_rashi % 3 == 0) badhaka_rashi = (l_rashi + 10) % 12;      
            else if (l_rashi % 3 == 1) badhaka_rashi = (l_rashi + 8) % 12; 
            else badhaka_rashi = (l_rashi + 6) % 12;                        

            // Exact rational Yogi / Avayogi (+93°20' = 280.0 / 3.0; +186°40' = 560.0 / 3.0)
            double yogi_point_calc = norm_lon_360(sun_lon + moon_lon + (280.0 / 3.0));
            double avayogi_point   = norm_lon_360(yogi_point_calc + (560.0 / 3.0));
            double avayogi_ni_point = norm_lon_360(yogi_point_calc + 80.0); 

            struct DangerPoint { string name; double lon; };
            vector<DangerPoint> danger_points = {
                {telugu_mode ? "64వ నవాంశ (కర్మ ప్రమాద బిందువు)" : "64th Navamsha (Karmic Danger Point)", nav_64_lon},
                {telugu_mode ? "22వ ద్రేక్కాణ (సంక్షోభ బిందువు)" : "22nd Drekkana (Crisis & Fatigue Point)", drek_22_lon},
                {telugu_mode ? "D9 లగ్న ప్రొజెక్షన్" : "D9 Lagna Physical Projection", d9_proj_lon},
                {telugu_mode ? "భృగు బిందు (విధి మలుపు)" : "Bhrigu Bindu (Destiny Midpoint)", bhrigu_bindu},
                {telugu_mode ? "గుళిక (విష బిందువు)" : "Gulika (Fatal Poison Node)", gulika_lon},
                {telugu_mode ? "బాధక కచ్చితమైన డిగ్రీ" : "Badhaka Exact Degree", (badhaka_rashi * 30.0) + fmod(lagna_lon, 30.0)},
                {telugu_mode ? "అవయోగి బిందువు (ఆర్థిక/శక్తి క్షీణత)" : "Avayogi Point (Wealth/Energy Drain)", avayogi_point},
                {telugu_mode ? "ఉత్తర భారత అవయోగి (నార్త్ ఇండియన్)" : "Avayogi Point (North Indian Variant)", avayogi_ni_point},
                {telugu_mode ? "8వ భావ ప్రారంభ బిందువు (రంధ్ర స్థానం)" : "8th House Cusp (Randhra / Fatality)", house_cusps[8]} 
            };

            double maandi_lon = fmod(gulika_lon - 15.0 + 360.0, 360.0);
            double yama_lon = fmod(gulika_lon + 45.0, 360.0);
            danger_points.push_back({telugu_mode ? "మాంది (ప్రాణ సంక్షోభం)" : "Maandi (Sudden Shock/Surgery)", maandi_lon});
            danger_points.push_back({telugu_mode ? "యమఘంటక (ప్రమాద బిందువు)" : "Yamaghantaka (Critical Care Trigger)", yama_lon});

            double mrityu_saham = fmod(lagna_lon + house_cusps[8] - moon_lon + 360.0, 360.0);
            double roga_saham = fmod(lagna_lon + house_cusps[6] - moon_lon + 360.0, 360.0);
            if (!is_day_birth) {
                mrityu_saham = fmod(lagna_lon + moon_lon - house_cusps[8] + 360.0, 360.0);
                roga_saham = fmod(lagna_lon + moon_lon - house_cusps[6] + 360.0, 360.0);
            }
            danger_points.push_back({telugu_mode ? "మృత్యు సహం (ప్రాణ గండం)" : "Mrityu Saham (Fatality Trigger)", mrityu_saham});
            danger_points.push_back({telugu_mode ? "రోగ సహం (వ్యాధి బిందువు)" : "Roga Saham (Disease Trigger)", roga_saham});

            int drek_22_rashi = ((int)(drek_22_lon / 30.0)) % 12;
            int nav_64_rashi = ((int)(nav_64_lon / 30.0)) % 12;
            
            for (int p = 1; p <= 7; p++) {
                string p_lord_name = p_names_full[p];
                double p_lon = planet_lons[p];
                
                if (p_lord_name == rashi_lords[maraka_2]) danger_points.push_back({telugu_mode ? "2వ భావాధిపతి (ప్రాథమిక మారక)" : "2nd Lord (Primary Maraka)", p_lon});
                if (p_lord_name == rashi_lords[maraka_7]) danger_points.push_back({telugu_mode ? "7వ భావాధిపతి (ద్వితీయ మారక)" : "7th Lord (Secondary Maraka)", p_lon});
                if (p_lord_name == rashi_lords[badhaka_rashi]) danger_points.push_back({telugu_mode ? "బాధకాధిపతి (అడ్డంకి)" : "Badhaka Lord (Obstruction)", p_lon});
                
                if (p_lord_name == rashi_lords[drek_22_rashi]) danger_points.push_back({telugu_mode ? "ఖరేశ (22వ ద్రేక్కాణాధిపతి)" : "Kharesha (Lord of 22nd Drekkana)", p_lon});
                if (p_lord_name == rashi_lords[nav_64_rashi]) danger_points.push_back({telugu_mode ? "64వ నవాంశాధిపతి" : "64th Navamsha Lord", p_lon});
                
                if (p_lord_name == rashi_lords[(l_rashi + 5)%12]) danger_points.push_back({telugu_mode ? "6వ భావాధిపతి (రోగ స్థానం)" : "6th Lord (Roga/Disease)", p_lon});
                if (p_lord_name == rashi_lords[(l_rashi + 11)%12]) danger_points.push_back({telugu_mode ? "12వ భావాధిపతి (వ్యయ స్థానం)" : "12th Lord (Loss/Hospital)", p_lon});
            }

            for (int p = 0; p <= 9; p++) {
                double lon = planet_lons[p];
                int rashi = planet_rashis[p];
                double deg = fmod(lon, 30.0);
                string p_name = (p == 0) ? (telugu_mode ? "లగ్న" : "Lagna") : get_planet_name(p);
                
                // Centralized 1-indexed Mrityu Bhaga midpoint (N - 0.5)°
                double mb_absolute_lon = get_mrityu_bhaga_midpoint_lon(p, rashi);
                danger_points.push_back({p_name + (telugu_mode ? " మృత్యు భాగ" : "'s Mrityu Bhaga"), mb_absolute_lon});

                bool is_gandanta = false;
                if ((rashi == 3 || rashi == 7 || rashi == 11) && deg >= 29.0) is_gandanta = true; 
                if ((rashi == 0 || rashi == 4 || rashi == 8) && deg <= 1.0) is_gandanta = true; 
                if (is_gandanta) danger_points.push_back({(telugu_mode ? "గండాంత గ్రహం: " : "Gandanta Planet: ") + p_name, lon});

                int drek = (int)(deg / 10.0) + 1;
                if ((rashi == 3 && (drek == 2 || drek == 3)) || (rashi == 7 && (drek == 1 || drek == 2)) || (rashi == 11 && drek == 3)) {
                    danger_points.push_back({(telugu_mode ? "సర్ప ద్రేక్కాణ గ్రహం: " : "Sarpa Drekkana Planet: ") + p_name, lon});
                }

                if (p > 0) { 
                    int p_nak = (int)(lon / (360.0 / 27.0));
                    int tara = (p_nak - natal_mo_nak + 27) % 9;
                    if (tara == 2 || tara == 4 || tara == 6) { 
                        string t_name = (tara == 2) ? "Vipat" : (tara == 4) ? "Pratyak" : "Vadha";
                        string te_name = (tara == 2) ? "విపత్" : (tara == 4) ? "ప్రత్యక్" : "వధ";
                        danger_points.push_back({(telugu_mode ? "ప్రతికూల తార ("+te_name+"): " : "Vedha Tara ("+t_name+"): ") + p_name, lon});
                    }
                }

                bool is_visha = false;
                if (rashi % 3 == 0 && std::abs(deg - 10.0) <= 1.0) is_visha = true; 
                if (rashi % 3 == 1 && std::abs(deg - 14.0) <= 1.0) is_visha = true; 
                if (rashi % 3 == 2 && std::abs(deg - 18.0) <= 1.0) is_visha = true; 
                if (is_visha) danger_points.push_back({(telugu_mode ? "విష నవాంశ బిందువు: " : "Visha Navamsha Point: ") + p_name, lon});
            }

            for (int p1 = 3; p1 <= 7; p1++) { 
                for (int p2 = p1 + 1; p2 <= 7; p2++) {
                    double dist = std::abs(planet_lons[p1] - planet_lons[p2]);
                    if (dist > 180.0) dist = 360.0 - dist;
                    if (dist <= 1.0) {
                        double midpoint = fmod((planet_lons[p1] + planet_lons[p2]) / 2.0, 360.0);
                        string yuddha_name = get_planet_name(p1) + " vs " + get_planet_name(p2);
                        danger_points.push_back({(telugu_mode ? "గ్రహ యుద్ధం (వార్ జోన్): " : "Graha Yuddha (War Zone): ") + yuddha_name, midpoint});
                    }
                }
            }
            if (telugu_mode) printf("--- జన్మ కుండలి ప్రమాద బిందువులు (క్రాస్-చెకింగ్ కోసం) ---\n");
            else printf("--- NATAL VULNERABILITY TARGETS (For Cross-Checking) ---\n");
            
            for (const auto& dp : danger_points) {
                int rashi = ((int)(fmod(dp.lon, 360.0) / 30.0)) % 12;
                double rem = fmod(dp.lon, 30.0);
                int d = (int)rem;
                int m = (int)((rem - d) * 60.0);
                int s = (int)round((((rem - d) * 60.0) - m) * 60.0);
                if (s >= 60) { s -= 60; m += 1; }
                if (m >= 60) { m -= 60; d += 1; }
                if (d >= 30) { d -= 30; rashi = (rashi + 1) % 12; }
                
                printf(" * %-45s : %02d° %-7s %02d'%02d\"\n", dp.name.c_str(), d, get_rashi_name(rashi).c_str(), m, s);
            }
            printf("------------------------------------------------------------------------------------------------------------------------------------------\n");
            
            int t_planets[] = {1, 2, 3, 4, 5, 6, 7, 8, 9};
            bool destruction_triggered = false;
            double master_orb = 2.0; 

            for (int m_idx : t_planets) {
                double t_lon;
                if (m_idx < 9) { swe_calc_ut(trans_jd, planets[m_idx-1], iflag, xx, serr); t_lon = xx[0]; } 
                else { swe_calc_ut(trans_jd, node_calc_type, iflag, xx, serr); t_lon = fmod(xx[0] + 180.0, 360.0); }

                // Centralized 1-indexed Mrityu Bhaga check
                bool is_toxic = is_mrityu_bhaga(m_idx, t_lon);
                string toxic_flag = is_toxic ? " [TOXIC: IN MRITYU BHAGA]" : "";

                for (const auto& dp : danger_points) {
                    auto get_dist = [](double p1, double p2) {
                        double d = std::abs(p1 - p2);
                        if (d > 180.0) d = 360.0 - d;
                        return d;
                    };
                    
                    double dist = get_dist(t_lon, dp.lon);

                    if (dist <= master_orb) { 
                        destruction_triggered = true;
                        string severity;
                        if (m_idx == 3 || m_idx == 7 || m_idx == 8 || m_idx == 9) severity = "[!!! CRITICAL DESTROYER !!!]";
                        else if (m_idx == 5) severity = "[MAJOR KARMIC TRIGGER]";
                        else severity = "[EXACT DAY/TIME TRIGGER]";
                        
                        string warning_type = "GENERAL TRIGGER";
                        if (m_idx == 3) warning_type = "SUDDEN FIRE/TRAUMA";
                        else if (m_idx == 7) warning_type = "CRUSHING DELAY/LOSS";
                        else if (m_idx == 8 || m_idx == 9) warning_type = "ILLUSION/EXPLOSION";
                        else if (m_idx == 2 || m_idx == 4) warning_type = "DAILY EVENT TRIGGER"; 

                        double e_in, e_peak, e_out;
                        refine_bubble(m_idx, dp.lon, trans_jd, master_orb, e_in, e_peak, e_out);
                        
                        vector<double> peaks = find_all_peaks(m_idx, dp.lon, e_in, e_out);

                        for (double peak : peaks) {
                            if (telugu_mode) {
                                printf("  %s [%s] గోచార %s%s మీ %s ను తాకుతోంది\n", 
                                       severity.c_str(), warning_type.c_str(), get_planet_name(m_idx).c_str(), toxic_flag.c_str(), dp.name.c_str());
                                printf("      -> [కాలక్రమం] ప్రవేశం: %s | గరిష్ఠం: %s | నిష్క్రమణ: %s (వ్యత్యాసం: %.2f°)\n", 
                                       jd_to_string(e_in).c_str(), jd_to_string(peak).c_str(), jd_to_string(e_out).c_str(), dist);
                            } else {
                                printf("  %s [%s] Transit %s%s is hitting your %s\n", 
                                       severity.c_str(), warning_type.c_str(), p_names_full[m_idx], toxic_flag.c_str(), dp.name.c_str());
                                printf("      -> [TIMELINE] Enter: %s | PEAK: %s | Exit: %s (Orb: %.2f°)\n", 
                                       jd_to_string(e_in).c_str(), jd_to_string(peak).c_str(), jd_to_string(e_out).c_str(), dist);
                            }
                        }
                    }
                }
            }

            if (!destruction_triggered) printf("  [System Clear] No active Maraka, Khara, Gulika, or Trika degree collisions detected for this date.\n");
            printf("------------------------------------------------------------------------------------------------------------------------------------------\n");
            
            // ==============================================================================
            // [PHASE 5: AUSPICIOUS & OPPORTUNITY MATRIX (Blessings, Yogi & Pushkara)]
            // ==============================================================================
            printf("\n[PHASE 5: AUSPICIOUS & OPPORTUNITY MATRIX]\n");

            int h1_rashi_ausp = planet_rashis[0];
            int h5_rashi_ausp = (h1_rashi_ausp + 4) % 12;
            int h9_rashi_ausp = (h1_rashi_ausp + 8) % 12;

            int l1_idx_ausp = 1, l5_idx_ausp = 1, l9_idx_ausp = 1;
            for (int p = 1; p <= 7; p++) {
                if (string(rashi_lords[h1_rashi_ausp]) == p_names_full[p]) l1_idx_ausp = p;
                if (string(rashi_lords[h5_rashi_ausp]) == p_names_full[p]) l5_idx_ausp = p;
                if (string(rashi_lords[h9_rashi_ausp]) == p_names_full[p]) l9_idx_ausp = p;
            }

            // Exact rational Yogi Point (+93°20' = 280.0 / 3.0)
            double yogi_point_ausp = norm_lon_360(sun_lon + moon_lon + (280.0 / 3.0));
            int y_nak_idx_ausp = static_cast<int>(yogi_point_ausp / (40.0 / 3.0)) % 27;
            static const int lord_map_yogi_ausp[9] = {9, 6, 1, 2, 3, 8, 5, 7, 4}; 
            int yogi_planet_idx_ausp = lord_map_yogi_ausp[y_nak_idx_ausp % 9];

            int h12_rashi = (planet_rashis[0] + 11) % 12;
            int l12_idx = 1; 
            for(int x = 1; x <= 7; x++) { if(string(rashi_lords[h12_rashi]) == p_names_full[x]) l12_idx = x; }
            int distance = (planet_rashis[l12_idx] - h12_rashi + 12) % 12;
            int ul_rashi = (planet_rashis[l12_idx] + distance) % 12;
            if (ul_rashi == h12_rashi || ul_rashi == (h12_rashi + 6) % 12) ul_rashi = (ul_rashi + 9) % 12; 
            double ul_lon = (ul_rashi * 30.0) + fmod(planet_lons[0], 30.0); 

            struct BlessingPoint { string name; double lon; };
            vector<BlessingPoint> blessing_points = {
                {telugu_mode ? "లగ్నాధిపతి (ఆరోగ్యం & వ్యక్తిత్వం)" : "Lagna Lord (Self & Vitality)", planet_lons[l1_idx_ausp]},
                {telugu_mode ? "5వ భావాధిపతి (పూర్వ పుణ్యం & అదృష్టం)" : "5th Lord (Poorva Punya & Merit)", planet_lons[l5_idx_ausp]},
                {telugu_mode ? "9వ భావాధిపతి (భాగ్యం & అదృష్టం)" : "9th Lord (Bhagya & Fortune)", planet_lons[l9_idx_ausp]},
                {telugu_mode ? "యోగి బిందువు (ఆర్థిక వృద్ధి కేంద్రం)" : "Yogi Point (Core Prosperity Axis)", yogi_point_ausp},
                {telugu_mode ? "భృగు బిందు (విధి మలుపు)" : "Bhrigu Bindu (Destiny Catalyst)", bhrigu_bindu},
                {telugu_mode ? "దారకారక (జీవిత భాగస్వామి)" : "Darakaraka (Spouse / Partnership)", planet_lons[darakaraka_idx]},
                {telugu_mode ? "ఉపపద లగ్నం (వివాహ స్థానం)" : "Upapada Lagna (Marriage Axis)", ul_lon}
            };

            // Centralized Pushkara Bhaga midpoint targets (N - 0.5)° for all 12 signs
            for (int r = 0; r < 12; r++) {
                string p_name = telugu_mode ? (get_rashi_name(r) + " పుష్కర భాగ (అదృష్ట బిందువు)")
                                            : ("Pushkara Luck Point of " + string(rashi_names[r]));
                blessing_points.push_back({p_name, get_pushkara_bhaga_midpoint_lon(r)});
            }

            // Centralized Natal Pushkara Bhaga / Pushkara Navamsha targets
            for (int p = 0; p <= 9; p++) {
                string p_name = (p == 0) ? (telugu_mode ? "లగ్నం" : "Lagna") : get_planet_name(p);
                if (is_pushkara_bhaga(planet_lons[p])) {
                    string bless_text = telugu_mode ? ("జన్మ " + p_name + " పుష్కర భాగలో ఉంది (జీవితకాల అదృష్టం)")
                                                    : ("Natal " + p_name + " in PUSHKARA BHAGA (Lifelong Blessing)");
                    blessing_points.push_back({bless_text, planet_lons[p]});
                } else if (is_pushkara_navamsha(planet_lons[p])) {
                    string bless_text = telugu_mode ? ("జన్మ " + p_name + " పుష్కర నవాంశలో ఉంది (శుభ బలం)")
                                                    : ("Natal " + p_name + " in PUSHKARA NAVAMSHA (Nourished Point)");
                    blessing_points.push_back({bless_text, planet_lons[p]});
                }
            }
            if (telugu_mode) printf("--- జన్మ కుండలి శుభ బిందువులు (క్రాస్-చెకింగ్ కోసం) ---\n");
            else printf("--- NATAL AUSPICIOUS TARGETS (For Cross-Checking) ---\n");
            
            for (const auto& bp : blessing_points) {
                int rashi = ((int)(fmod(bp.lon, 360.0) / 30.0)) % 12;
                double rem = fmod(bp.lon, 30.0);
                int d = (int)rem;
                int m = (int)((rem - d) * 60.0);
                int s = (int)round((((rem - d) * 60.0) - m) * 60.0);
                if (s >= 60) { s -= 60; m += 1; }
                if (m >= 60) { m -= 60; d += 1; }
                if (d >= 30) { d -= 30; rashi = (rashi + 1) % 12; }
                
                printf(" * %-45s : %02d° %-7s %02d'%02d\"\n", bp.name.c_str(), d, get_rashi_name(rashi).c_str(), m, s);
            }
            printf("------------------------------------------------------------------------------------------------------------------------------------------\n");
            
            int t_benefics[] = {2, 4, 5, 6, yogi_planet_idx_ausp};
            bool blessing_triggered = false;
            
            vector<int> unique_benefics;
            for (int idx : t_benefics) {
                if (find(unique_benefics.begin(), unique_benefics.end(), idx) == unique_benefics.end()) {
                    unique_benefics.push_back(idx);
                }
            }

            for (int m_idx : unique_benefics) {
                double t_lon;
                if (m_idx < 9) { swe_calc_ut(trans_jd, planets[m_idx-1], iflag, xx, serr); t_lon = xx[0]; } 
                else { swe_calc_ut(trans_jd, node_calc_type, iflag, xx, serr); t_lon = fmod(xx[0] + 180.0, 360.0); }

                string pushkara_flag = "";
                if (is_pushkara_bhaga(t_lon)) {
                    pushkara_flag = " [PUSHKARA BHAGA: EXTREME LUCK DEGREE]";
                } else if (is_pushkara_navamsha(t_lon)) {
                    pushkara_flag = " [PUSHKARA NAVAMSHA]";
                }

                for (const auto& bp : blessing_points) {
                    auto get_dist = [](double p1, double p2) {
                        double d = std::abs(p1 - p2);
                        if (d > 180.0) d = 360.0 - d;
                        return d;
                    };
                    
                    double dist = get_dist(t_lon, bp.lon);

                    if (dist <= master_orb) { 
                        blessing_triggered = true;
                        
                        string severity;
                        if (m_idx == 5) severity = "[!!! DIVINE BLESSING / EXPANSION !!!]";
                        else if (m_idx == 6) severity = "[!!! WEALTH / HARMONY TRIGGER !!!]";
                        else if (m_idx == yogi_planet_idx_ausp) severity = "[!!! YOGI PROSPERITY TRIGGER !!!]";
                        else severity = "[EXACT DAY/TIME OPPORTUNITY]";
                        
                        string warning_type = "OPPORTUNITY";

                        double e_in, e_peak, e_out;
                        refine_bubble(m_idx, bp.lon, trans_jd, master_orb, e_in, e_peak, e_out);

                        vector<double> peaks = find_all_peaks(m_idx, bp.lon, e_in, e_out);

                        for (double peak : peaks) {
                            if (telugu_mode) {
                                printf("  %s [%s] గోచార %s%s మీ %s ను తాకుతోంది\n", 
                                       severity.c_str(), warning_type.c_str(), get_planet_name(m_idx).c_str(), pushkara_flag.c_str(), bp.name.c_str());
                                printf("      -> [కాలక్రమం] ప్రవేశం: %s | గరిష్ఠం: %s | నిష్క్రమణ: %s (వ్యత్యాసం: %.2f°)\n", 
                                       jd_to_string(e_in).c_str(), jd_to_string(peak).c_str(), jd_to_string(e_out).c_str(), dist);
                            } else {
                                printf("  %s [%s] Transit %s%s is hitting your %s\n", 
                                       severity.c_str(), warning_type.c_str(), p_names_full[m_idx], pushkara_flag.c_str(), bp.name.c_str());
                                printf("      -> [TIMELINE] Enter: %s | PEAK: %s | Exit: %s (Orb: %.2f°)\n", 
                                       jd_to_string(e_in).c_str(), jd_to_string(peak).c_str(), jd_to_string(e_out).c_str(), dist);
                            }
                        }
                    }
                }
            }

            if (!blessing_triggered) printf("  [System Clear] No major benefic exact degree collisions detected for this date.\n");
            printf("------------------------------------------------------------------------------------------------------------------------------------------\n");
        }  
        
        fflush(stdout); 
    }

struct DayScore{string date; int score; string reason; double jd;};

void decode_exact_date(int target_year, int asc_rashi, int h7_rashi, int h8_rashi, int dk_rashi, int l7_rashi_val, int l8_rashi_val, int target_natal_rashi, int planet_rashis[]){
    printf("\n=== DECODING EXACT DATE IN %d [8TH HOUSE LOCK - SHUDDHI + PANCHANG] ===\n", target_year);
    double jd_start = swe_julday(target_year,1,1,12.0-location.tz_offset,SE_GREG_CAL);
    double jd_end = swe_julday(target_year,12,31,12.0-location.tz_offset,SE_GREG_CAL);

    auto dist=[](int f,int t){return (t-f+12)%12;};
    auto p_jup=[&](int t,int n){int d=dist(t,n); return d==0||d==4||d==6||d==8;};
    auto p_sat=[&](int t,int n){int d=dist(t,n); return d==0||d==2||d==6||d==9;};
    auto bnn=[&](int t,int n){int d=dist(t,n); return d==0||d==1||d==4||d==6||d==8||d==11;};

    vector<DayScore> days;
    bool panchang_mode = true; // your area - poojari uses panchang list, ignores 8th

    for(double jd=jd_start; jd<=jd_end; jd+=1.0){
        double xx_ju[6],xx_sa[6],xx_ma[6],xx_ve[6],xx_su[6],xx_mo[6],xx_ra[6]; char serr[256];
        swe_calc_ut(jd,SE_JUPITER,iflag,xx_ju,serr);
        swe_calc_ut(jd,SE_SATURN,iflag,xx_sa,serr);
        swe_calc_ut(jd,SE_MARS,iflag,xx_ma,serr);
        swe_calc_ut(jd,SE_VENUS,iflag,xx_ve,serr);
        swe_calc_ut(jd,SE_SUN,iflag,xx_su,serr);
        swe_calc_ut(jd,SE_MOON,iflag,xx_mo,serr);
        swe_calc_ut(jd,SE_MEAN_NODE,iflag,xx_ra,serr);

        int t_ju=(int)(xx_ju[0]/30),t_sa=(int)(xx_sa[0]/30),t_ma=(int)(xx_ma[0]/30);
        int t_ve=(int)(xx_ve[0]/30),t_su=(int)(xx_su[0]/30),t_mo=(int)(xx_mo[0]/30);
        int t_ra=(int)(xx_ra[0]/30),t_ke=(t_ra+6)%12;

        int y,m,d; double jut;
        swe_revjul(jd+(location.tz_offset/24.0),SE_GREG_CAL,&y,&m,&d,&jut);
        string dstr=(d<10?"0":"")+to_string(d)+"/"+(m<10?"0":"")+to_string(m)+"/"+to_string(y);

        int score=0; string reason;
        bool j_p = p_jup(t_ju,asc_rashi)||p_jup(t_ju,h7_rashi)||p_jup(t_ju,l7_rashi_val)||p_jup(t_ju,dk_rashi);
        bool s_p = p_sat(t_sa,asc_rashi)||p_sat(t_sa,h7_rashi)||p_sat(t_sa,l7_rashi_val)||p_sat(t_sa,dk_rashi);
        bool hasVe7 = bnn(t_ve,h7_rashi)||bnn(t_ve,asc_rashi)||bnn(t_ve,dk_rashi);
        if(!j_p &&!s_p &&!hasVe7) continue;
		
        if(j_p){score+=500; reason+="[Ju-7] ";}
        if(s_p){score+=400; reason+="[Sa-7] ";}
        if(j_p&&s_p){score+=300; reason+="[DOUBLE] ";}
        if(hasVe7){score+=300; reason+="[Ve->7] ";}
        if(bnn(t_su,h7_rashi)){score+=200; reason+="[Sun->7] ";}

        // --- 8TH SHUDDHI ---
        int malefic_in_8th=0;
        if(t_sa==h8_rashi){malefic_in_8th++; reason+="[Sa IN 8TH] ";}
        if(!panchang_mode){
            if(t_su==h8_rashi){malefic_in_8th++; reason+="[Su IN 8TH] ";}
            if(t_ra==h8_rashi||t_ke==h8_rashi){malefic_in_8th++; reason+="[Ra/Ke IN 8TH] ";}
        }
        // Allow list for your area
        if(t_ma==h8_rashi){reason+="[Ma IN 8TH-ALLOWED] ";}
        if(t_mo==h8_rashi){reason+="[Moon IN 8TH-ALLOWED] ";}
        if(t_ve==h8_rashi){score+=400; reason+="[Ve IN 8TH-BENEFIC] ";}
        if(t_ju==h8_rashi){score+=400; reason+="[Ju IN 8TH-BENEFIC] ";}

        if(!panchang_mode){
            if(malefic_in_8th>0) score -= 1000*malefic_in_8th;
            else {score+=800; reason+="[8TH-SHUDDHI] ";}
        } else {
            score+=400; reason+="[PANCHANG-MUHURTA] "; // ignore 8th
        }

        if(bnn(t_ve,h8_rashi)){score+=300; reason+="[Ve->8TH] ";}
        if(bnn(t_mo,h8_rashi)){score+=200; reason+="[Moon->8TH] ";}
        if(t_ve==l8_rashi_val||t_mo==l8_rashi_val){score+=400; reason+="[Ve/Mo with Natal L8] ";}
        if(t_su==t_ve){score+=500; reason+="[SUN-VENUS YUTI] ";}
        if(dist(t_su,t_ve)==1||dist(t_su,t_ve)==11){score+=250; reason+="[Sun-Ve Adj] ";}

        string h8_lord = rashi_lords[h8_rashi];
        transform(h8_lord.begin(), h8_lord.end(), h8_lord.begin(), ::tolower);
        bool is_shani_mangal = (h8_lord=="shani" || h8_lord=="mangal");
        int minScore = is_shani_mangal? 1200 : 1800;
        if(panchang_mode) minScore = 1000; // relaxed for panchang
        if(score < minScore) continue;
		
        days.push_back({dstr,score,reason,jd});
    }
    sort(days.begin(),days.end(),[](auto &a,auto &b){return a.score>b.score;});
    printf("Isolated night muhurta in %d:\n",target_year);
    for(int i=0;i<min(10,(int)days.size());i++){
        printf("%-12s Score %-4d %s\n",days[i].date.c_str(),days[i].score,days[i].reason.c_str());
    }
    /*printf("--- November %d check ---\n",target_year);
    for(auto &d: days){
        if(d.date.find("/11/")!=string::npos){
            printf("%-12s Score %-4d %s\n",d.date.c_str(),d.score,d.reason.c_str());
        }
    }*/
}

void predict_marriage_general(int start_year, int end_year, string gender_input) {
    int b_y, b_m, b_d; double b_jut;
    swe_revjul(tjd_ut + (location.tz_offset/24.0), SE_GREG_CAL, &b_y, &b_m, &b_d, &b_jut);

    string g = gender_input; for(auto &c:g) c=tolower(c);
    bool is_female = (g=="female"||g=="f");
    bool is_male = (g=="male"||g=="m");
    if(!is_female &&!is_male){ printf("ERROR: gender_input required [male/female]\n"); return; }

    if(!av_calculated) calculate_ashtakavarga(true);

    printf("\n=================================================================\n");
    printf("=== FINAL KALA-CHAKRA NADI ENGINE (TARA+SAV GENERIC - NO RAHU 7TH) ===\n");
    printf("=================================================================\n");
    printf("Native: %s | BYear %d | Scan %d to %d\n", is_female?"FEMALE":"MALE", b_y, start_year, end_year);

    int asc_rashi = planet_rashis[0];
    int h7_rashi = (asc_rashi + 6) % 12;
    int h8_rashi = (asc_rashi + 7) % 12;

    auto lower = [](string s){ for(auto &c:s) c=tolower(c); return s; };
    int l7_idx=1,l8_idx=1;
    for(int p=1;p<=7;p++){
        if(lower(p_names_full[p])==lower(rashi_lords[h7_rashi])) l7_idx=p;
        if(lower(p_names_full[p])==lower(rashi_lords[h8_rashi])) l8_idx=p;
    }
    int l7_rashi_val = planet_rashis[l7_idx];
    int l8_rashi_val = planet_rashis[l8_idx];

    vector<pair<int,double>> k_list;
    for(int i=1;i<=7;i++){ double deg = planet_lons[i]-fmod(planet_lons[i],30.0); k_list.push_back({i,deg}); }
    sort(k_list.begin(),k_list.end(),[](auto &a,auto &b){return a.second>b.second;});
    int dk_rashi = planet_rashis[k_list[6].first];
    int target_natal_rashi = is_female? planet_rashis[4] : planet_rashis[3];

    if(start_year < b_y+12) start_year = b_y+12;
    double start_jd = swe_julday(start_year,1,1,12.0-location.tz_offset,SE_GREG_CAL);
    double end_jd = swe_julday(end_year,12,31,12.0-location.tz_offset,SE_GREG_CAL);

    struct Season{double s,e; int peak; string reason; int days; int pyear; string tdate;};
    vector<Season> active_seasons;
    Season cur={0,0,0,"",0,0,""};
    map<int,int> year_days, year_max, year_true_power;
    map<int,string> year_reason;

    double natal_moon_lon = planet_lons[2];
    int natal_mo_nak = (int)(natal_moon_lon / (360.0/27.0));
    if(natal_mo_nak<0) natal_mo_nak+=27; natal_mo_nak%=27;

    auto get_tara_idx = [](int transit_nak, int natal_nak){ return (transit_nak - natal_nak + 27) % 9; };
    auto is_good_tara_idx = [](int idx){ return idx==1||idx==3||idx==5||idx==7||idx==8; };

    for(double jd=start_jd; jd<=end_jd; jd+=1.0){
        double xx_ju[6],xx_sa[6],xx_ma[6],xx_ve[6],xx_su[6],xx_ra[6]; char serr[256];
        swe_calc_ut(jd,SE_JUPITER,iflag,xx_ju,serr);
        swe_calc_ut(jd,SE_SATURN,iflag,xx_sa,serr);
        swe_calc_ut(jd,SE_MARS,iflag,xx_ma,serr);
        swe_calc_ut(jd,SE_VENUS,iflag,xx_ve,serr);
        swe_calc_ut(jd,SE_SUN,iflag,xx_su,serr);
        swe_calc_ut(jd,node_calc_type,iflag,xx_ra,serr);

        int t_ju=(int)(xx_ju[0]/30),t_sa=(int)(xx_sa[0]/30),t_ma=(int)(xx_ma[0]/30),t_ve=(int)(xx_ve[0]/30),t_su=(int)(xx_su[0]/30),t_ra=(int)(xx_ra[0]/30);
        bool jup_retro=xx_ju[3]<0;
        int t_ju_prev=(t_ju+11)%12;

        auto dist2=[](int f,int t){return (t-f+12)%12;};
        auto p_jup2=[&](int t,int n){int d=dist2(t,n); return d==0||d==4||d==6||d==8;};
        auto p_sat2=[&](int t,int n){int d=dist2(t,n); return d==0||d==2||d==6||d==9;};
        auto bnn2=[&](int t,int n){int d=dist2(t,n); return d==0||d==1||d==4||d==6||d==8||d==11;};

        int y,m,d; double jut;
        swe_revjul(jd+(location.tz_offset/24.0),SE_GREG_CAL,&y,&m,&d,&jut);

        bool j_p = p_jup2(t_ju,asc_rashi)||p_jup2(t_ju,h7_rashi)||p_jup2(t_ju,planet_rashis[l7_idx])||p_jup2(t_ju,dk_rashi);
        bool s_p = p_sat2(t_sa,asc_rashi)||p_sat2(t_sa,h7_rashi)||p_sat2(t_sa,planet_rashis[l7_idx])||p_sat2(t_sa,dk_rashi);
        bool int_active = p_jup2(t_ju,h8_rashi)||p_sat2(t_sa,h8_rashi)||p_jup2(t_ju,planet_rashis[l8_idx])||p_sat2(t_sa,planet_rashis[l8_idx]);

        int moon_rashi = planet_rashis[2];
        // Rahu 7th from Moon REMOVED - not a marriage yoga, only karmic debt
        bool jup_in_11th_from_moon = (t_ju == (moon_rashi+10)%12);
        bool jup_in_7th_from_moon = (t_ju == (moon_rashi+6)%12);
        bool jup_in_2nd_5th_9th_from_moon = (t_ju==(moon_rashi+1)%12 || t_ju==(moon_rashi+4)%12 || t_ju==(moon_rashi+8)%12);

        int t_ju_nak = (int)(xx_ju[0] / (360.0/27.0)) %27;
        int t_sa_nak = (int)(xx_sa[0] / (360.0/27.0)) %27;
        int t_ra_nak = (int)(xx_ra[0] / (360.0/27.0)) %27;
        if(t_ju_nak<0) t_ju_nak+=27; if(t_sa_nak<0) t_sa_nak+=27; if(t_ra_nak<0) t_ra_nak+=27;

        int tara_ju_idx = get_tara_idx(t_ju_nak, natal_mo_nak);
        int tara_sa_idx = get_tara_idx(t_sa_nak, natal_mo_nak);
        int tara_ra_idx = get_tara_idx(t_ra_nak, natal_mo_nak);

        int sav_ju = sav_scores[t_ju];
        int sav_sa = sav_scores[t_sa];
        int sav_ra = sav_scores[t_ra];

        int p_score=0; string reason_add="";

        if(jup_in_11th_from_moon){ p_score+=1200; reason_add+="[Ju 11th from Moon] "; }
        if(jup_in_7th_from_moon){ p_score+=600; reason_add+="[Ju 7th from Moon] "; }
        if(jup_in_2nd_5th_9th_from_moon){ p_score+=400; reason_add+="[Ju 2/5/9 from Moon] "; }

        if(sav_ju>=30 && is_good_tara_idx(tara_ju_idx)){
            p_score+=600;
            reason_add+="[Ju SAV"+to_string(sav_ju)+" Tara"+to_string(tara_ju_idx+1)+"] ";
        }
        if(sav_sa>=32 && is_good_tara_idx(tara_sa_idx)){
            p_score+=700;
            reason_add+="[Sa SAV"+to_string(sav_sa)+" Tara"+to_string(tara_sa_idx+1)+"] ";
        }
        // Rahu only as Tara permission, reduced score
        if(sav_ra>=30 && is_good_tara_idx(tara_ra_idx)){
            p_score+=300;
            reason_add+="[Rahu Tara"+to_string(tara_ra_idx+1)+" SAV"+to_string(sav_ra)+"] ";
        }

        if(j_p && s_p){ p_score+=600; if(int_active) p_score+=400; }
        else if(j_p || s_p){ p_score+=300; if(int_active) p_score+=200; }

        auto bnn_ju=[&](int n){return bnn2(t_ju,n)||(jup_retro&&bnn2(t_ju_prev,n));};
        bool j_b=bnn_ju(target_natal_rashi);
        bool su_b=bnn2(t_su,target_natal_rashi)||bnn2(t_su,t_ju);
        bool ve_b=bnn2(t_ve,target_natal_rashi)||bnn2(t_ve,t_ju);

        int b_score=0;
        if(j_b&&su_b&&ve_b) b_score=700;
        else if(j_b&&(su_b||ve_b)) b_score=400;
        else if(j_b||ve_b) b_score=200;

        int base_score=p_score+b_score;
        string reason; reason+=reason_add;
        if(p_score) reason+="[P-"+to_string(p_score)+"] ";
        if(b_score) reason+="[B-"+to_string(b_score)+"] ";
        auto is_core=[&](int p){return p==asc_rashi||p==h7_rashi||p==h8_rashi||p==dk_rashi||p==planet_rashis[l7_idx]||p==target_natal_rashi;};
        if(t_ju==h7_rashi) {base_score+=600; reason+="[Ju in H7] ";}
        if(t_sa==h7_rashi) {base_score+=700; reason+="[Sa in H7] ";}
        if(is_core(t_su)) {base_score+=150; reason+="[Sun] ";}
        if(is_core(t_ve)) {base_score+=250; reason+="[Venus] ";}
        if(is_core(t_ma)) {base_score+=100; reason+="[Mars] ";}

        if(base_score < 400) continue;
        year_days[y]++;
        if(base_score>year_max[y]){year_max[y]=base_score; year_reason[y]=reason; year_true_power[y]=p_score*10+b_score;}

        string dstr=(d<10?"0":"")+to_string(d)+"/"+(m<10?"0":"")+to_string(m)+"/"+to_string(y);
        if(cur.s==0) cur={jd,jd,base_score,reason,1,y,dstr};
        else if(jd<=cur.e+8.0){ if(jd>cur.e) cur.days++; cur.e=jd; if(base_score>cur.peak){cur.peak=base_score; cur.reason=reason; cur.pyear=y; cur.tdate=dstr+" (Peak)";}}
        else{active_seasons.push_back(cur); cur={jd,jd,base_score,reason,1,y,dstr};}
    }
    if(cur.s!=0) active_seasons.push_back(cur);

    int MIN_AGE = is_female? 15 : 21;
    int ABSOLUTE_MIN = is_female? 14 : 21;

    int primary_year=0;
    int best_score = -999999;
    for(int y=start_year; y<=end_year; y++){
        if(year_days.find(y)==year_days.end()) continue;
        int age=y-b_y; if(age<ABSOLUTE_MIN) continue;

        int peak=year_max[y]; string rsn=year_reason[y];
        bool hasSun = rsn.find("[Sun]")!=string::npos;
        bool hasVenus = rsn.find("[Venus]")!=string::npos;
        bool hasSaH7 = rsn.find("Sa in H7")!=string::npos;
        bool hasJuH7 = rsn.find("Ju in H7")!=string::npos;
        bool hasJu7Moon = rsn.find("Ju 7th from Moon")!=string::npos;

        bool hasDoubleSAV = rsn.find("Ju SAV")!=string::npos && rsn.find("Sa SAV")!=string::npos;
        bool hasSAV33 = rsn.find("SAV33")!=string::npos || rsn.find("SAV34")!=string::npos || rsn.find("SAV35")!=string::npos || rsn.find("SAV36")!=string::npos || rsn.find("SAV37")!=string::npos || rsn.find("SAV38")!=string::npos || rsn.find("SAV39")!=string::npos || rsn.find("SAV41")!=string::npos;

        bool hasStability = hasSaH7 || hasJuH7 || hasJu7Moon || hasDoubleSAV;
        bool hasShubha = is_female? (hasSun || hasVenus) : (hasSun && hasVenus);

        if(!hasShubha) continue;
        if(!hasStability && peak<3000) continue;
        if(peak < 2600) continue;

        int score = peak;
        if(hasDoubleSAV) score += 1200;
        if(hasSAV33) score += 600;
        if(hasJuH7 && hasSaH7) score += 500;
        if(is_female && age<18) score -= 300;
        score -= (y - start_year) * (is_female? 80 : 200);

        if(score > best_score){
            best_score = score;
            primary_year = y;
        }
    }

    struct YearProb{int year; double prob; int days; int power; int peak; string status; int age;};
    vector<YearProb> yearly;
    for(auto &kv:year_days){
        int y=kv.first, peak=year_max[y], age=y-b_y, power=year_true_power[y];
        double prob = (peak>=1600)?99.9 : (peak/1600.0)*85.0;
        string st = (y==primary_year)?"[EPOCH 1] VIVAHA (PRIMARY MARRIAGE)": (y<primary_year?"[PRECURSOR]":"[POST]");
        if(age<MIN_AGE) st="[PRECURSOR - UNDERAGE]";
        yearly.push_back({y,min(99.9,prob),kv.second,power,peak,st,age});
    }
    sort(yearly.begin(),yearly.end(),[](auto &a,auto &b){return a.year < b.year;});

    if(yearly.empty()){ printf("No marriage yogas found\n"); return; }

    printf(">> ULTIMATE PREDICTION: MAJOR EPOCH IN %d (Age: %d) Peak %d <<\n",primary_year,primary_year-b_y,year_max[primary_year]);
    printf("--------------------------------------------------------------------------------------------------------------------------------\n");
    for(auto &yp:yearly){
        printf(" %-4d | Age %-2d | %5.1f%% | Peak %-4d | Days %-3d | %s | %s\n", yp.year,yp.age,yp.prob,yp.peak,yp.days,yp.status.c_str(),year_reason[yp.year].c_str());
    }
    if(primary_year > 0){
        decode_exact_date(primary_year, asc_rashi, h7_rashi, h8_rashi, dk_rashi, l7_rashi_val, l8_rashi_val, target_natal_rashi, planet_rashis);
        if(year_days.find(primary_year-1)!=year_days.end())
            decode_exact_date(primary_year-1, asc_rashi, h7_rashi, h8_rashi, dk_rashi, l7_rashi_val, l8_rashi_val, target_natal_rashi, planet_rashis);
    }
}

void predict_marriage(int start_year, int end_year, string gender_input) {
    int b_y, b_m, b_d; double b_jut;
    swe_revjul(tjd_ut + (location.tz_offset/24.0), SE_GREG_CAL, &b_y, &b_m, &b_d, &b_jut);
    string g = gender_input; for(auto &c:g) c=tolower(c);
    bool is_female = (g=="female"||g=="f");
    if(g!="female" && g!="f" && g!="male" && g!="m"){ printf("ERROR gender\n"); return; }
    bool isTelugu = false;
    auto T = [&](const char* en, const char* te)->const char* { return isTelugu?te:en; };

    double xx_ra_nat[6]; char serr_nat[256];
    swe_calc_ut(tjd_ut, node_calc_type, iflag, xx_ra_nat, serr_nat);
    planet_lons[8]=xx_ra_nat[0]; planet_rashis[8]=(int)(xx_ra_nat[0]/30);
    planet_lons[9]=fmod(xx_ra_nat[0]+180,360); planet_rashis[9]=(planet_rashis[8]+6)%12;

    int asc_rashi = planet_rashis[0];
    int h7_rashi = (asc_rashi + 6) % 12;
    int h8_rashi = (asc_rashi + 7) % 12;
    auto lower = [](string s){ for(auto &c:s) c=tolower(c); return s; };
    int l7_idx=1,l8_idx=1;
    for(int p=1;p<=7;p++){ if(lower(p_names_full[p])==lower(rashi_lords[h7_rashi])) l7_idx=p; if(lower(p_names_full[p])==lower(rashi_lords[h8_rashi])) l8_idx=p; }
    int l7_rashi_val = planet_rashis[l7_idx];
    int l8_rashi_val = planet_rashis[l8_idx];
    double l7_lon_val = planet_lons[l7_idx];
    double l8_lon_val = planet_lons[l8_idx];

    vector<pair<int,double>> k_list;
    for(int i=1;i<=7;i++){ double deg=fmod(planet_lons[i],30.0); if(deg<0) deg+=30; k_list.push_back({i,deg}); }
    sort(k_list.begin(), k_list.end(), [](auto &a, auto &b){return a.second>b.second;});
    int dk_rashi = planet_rashis[k_list[6].first];
    int target_natal_rashi = is_female? planet_rashis[3] : planet_rashis[6];
    double target_natal_lon = is_female? planet_lons[3] : planet_lons[6];

    double start_jd = swe_julday(start_year,1,1,12.0-location.tz_offset,SE_GREG_CAL);
    double end_jd = swe_julday(end_year,12,31,12.0-location.tz_offset,SE_GREG_CAL);

    map<int,int> year_days, year_p, year_base, year_daily_max;
    map<int,int> year_ju8, year_sa8, year_ju7, year_sa7, year_ra, year_ve8, year_dk;
    map<int,int> year_ra_l7, year_ra_l8;
    map<int,string> year_reason, year_first, year_last;
    struct DailyRec{int y,m,d; int p; int daily; string date;};
    vector<DailyRec> all_daily;
    auto within_orb = [](double t_lon, double n_lon, double orb){ double diff=fabs(t_lon-n_lon); if(diff>180) diff=360-diff; return diff<=orb; };

    for(double jd=start_jd; jd<=end_jd; jd+=1.0){
        double xx_ju[6],xx_sa[6],xx_ve[6],xx_su[6],xx_ma[6],xx_mo[6],xx_me[6],xx_ra[6]; char serr[256];
        swe_calc_ut(jd,SE_JUPITER,iflag,xx_ju,serr); swe_calc_ut(jd,SE_SATURN,iflag,xx_sa,serr);
        swe_calc_ut(jd,SE_VENUS,iflag,xx_ve,serr); swe_calc_ut(jd,SE_SUN,iflag,xx_su,serr);
        swe_calc_ut(jd,SE_MARS,iflag,xx_ma,serr); swe_calc_ut(jd,SE_MOON,iflag,xx_mo,serr);
        swe_calc_ut(jd,SE_MERCURY,iflag,xx_me,serr); swe_calc_ut(jd,node_calc_type,iflag,xx_ra,serr);
        int t_ju=(int)(xx_ju[0]/30),t_sa=(int)(xx_sa[0]/30),t_ve=(int)(xx_ve[0]/30),t_su=(int)(xx_su[0]/30),t_ma=(int)(xx_ma[0]/30),t_mo=(int)(xx_mo[0]/30),t_me=(int)(xx_me[0]/30);
        int t_ra=(int)(xx_ra[0]/30); int t_ke=(t_ra+6)%12;
        auto dist2=[](int f,int t){return (t-f+12)%12;};
        auto p_jup2=[&](int t,int n){int d=dist2(t,n); return d==0||d==4||d==6||d==8;};
        auto p_sat2=[&](int t,int n){int d=dist2(t,n); return d==0||d==2||d==6||d==9;};
        auto bnn2=[&](int t,int n){int d=dist2(t,n); return d==0||d==1||d==4||d==6||d==8||d==11;};
        int y,m,d; double jut; swe_revjul(jd+(location.tz_offset/24.0),SE_GREG_CAL,&y,&m,&d,&jut);
        char date_str[16]; sprintf(date_str,"%02d/%02d/%04d",d,m,y);
        bool j_p = p_jup2(t_ju,asc_rashi)||p_jup2(t_ju,h7_rashi)||p_jup2(t_ju,planet_rashis[l7_idx])||p_jup2(t_ju,dk_rashi);
        bool s_p = p_sat2(t_sa,asc_rashi)||p_sat2(t_sa,h7_rashi)||p_sat2(t_sa,planet_rashis[l7_idx])||p_sat2(t_sa,dk_rashi);
        bool ju_h8_lock = p_jup2(t_ju,h8_rashi)||p_jup2(t_ju,planet_rashis[l8_idx]);
        bool sa_h8_lock = p_sat2(t_sa,h8_rashi)||p_sat2(t_sa,planet_rashis[l8_idx]);
        if(!j_p &&!s_p) continue; if(!(ju_h8_lock||sa_h8_lock)) continue;
        bool ju_h8_all = p_jup2(t_ju,h8_rashi)||p_jup2(t_ju,planet_rashis[l8_idx]);
        bool sa_h8_all = p_sat2(t_sa,h8_rashi)||p_sat2(t_sa,planet_rashis[l8_idx]);
        bool ju_h7_all = p_jup2(t_ju,h7_rashi)||p_jup2(t_ju,planet_rashis[l7_idx]);
        bool sa_h7_all = p_sat2(t_sa,h7_rashi)||p_sat2(t_sa,planet_rashis[l7_idx]);
        if(ju_h8_all) year_ju8[y]++; if(sa_h8_all) year_sa8[y]++;
        if(ju_h7_all) year_ju7[y]++; if(sa_h7_all) year_sa7[y]++;
        bool ra_over=(t_ra==l7_rashi_val||t_ra==l8_rashi_val||t_ke==l7_rashi_val||t_ke==l8_rashi_val);
        bool ra_h7=(t_ra==h7_rashi||t_ke==h7_rashi);
        bool ra_l7 = (t_ra==l7_rashi_val||t_ke==l7_rashi_val||t_ra==h7_rashi||t_ke==h7_rashi);
        bool ra_l8 = (t_ra==l8_rashi_val||t_ke==l8_rashi_val);
        if(ra_over||ra_h7) year_ra[y]++; if(ra_l7) year_ra_l7[y]++; if(ra_l8) year_ra_l8[y]++;
        if(t_ve==h8_rashi) year_ve8[y]++; if(p_jup2(t_ju,dk_rashi)||p_sat2(t_sa,dk_rashi)) year_dk[y]++;
        int p_score=0; if(j_p&&s_p) p_score+=600; else p_score+=500;
        bool j_b = within_orb(xx_ju[0],target_natal_lon,5.0) || bnn2(t_ju,target_natal_rashi);
        bool su_b = within_orb(xx_su[0],target_natal_lon,2.0) || bnn2(t_su,target_natal_rashi);
        bool ve_b = within_orb(xx_ve[0],target_natal_lon,2.0) || bnn2(t_ve,target_natal_rashi);
        int b_score=0; if(j_b&&su_b&&ve_b) b_score=700; else if(j_b&&(su_b||ve_b)) b_score=400; else if(j_b||ve_b) b_score=200; else continue;
        int base_total = p_score + b_score; if(base_total<500) continue;
        int daily_score = p_score + b_score + (t_ve==h8_rashi?500:0);
        year_days[y]++; year_daily_max[y]=max(year_daily_max[y],daily_score);
        if(year_first[y].empty()) year_first[y]=string(date_str); year_last[y]=string(date_str);
        if(p_score>year_p[y]){ year_p[y]=p_score; year_base[y]=base_total; }
        all_daily.push_back({y,m,d,p_score,daily_score,string(date_str)});
    }

    struct PeakInfo{int year; int pScore; int baseTotal; int days; int ju8,sa8,ju7,sa7,ra_l7,ra_l8,ve8,dk; int dailyMax; string reason; int age; string first; string last;};
    vector<PeakInfo> byScore, allYears;
    for(auto &kv:year_days){
        int y=kv.first;
        allYears.push_back({y,year_p[y],year_base[y],kv.second,year_ju8[y],year_sa8[y],year_ju7[y],year_sa7[y],year_ra_l7[y],year_ra_l8[y],year_ve8[y],year_dk[y],year_daily_max[y],year_reason[y],y-b_y,year_first[y],year_last[y]});
        if((y-b_y)>=14) byScore.push_back({y,year_p[y],year_base[y],kv.second,year_ju8[y],year_sa8[y],year_ju7[y],year_sa7[y],year_ra_l7[y],year_ra_l8[y],year_ve8[y],year_dk[y],year_daily_max[y],year_reason[y],y-b_y,year_first[y],year_last[y]});
    }

    // RESTORED ORIGINAL LOGIC - 100% same as your first file
    auto lower2=lower;
    bool l7_eq_l8 = (l7_rashi_val==l8_rashi_val);
    bool h8_lord_shukra = (lower2(rashi_lords[h8_rashi])=="shukra");
    bool h8_lord_budha = (lower2(rashi_lords[h8_rashi])=="budha");
    bool h8_lord_mangal = (lower2(rashi_lords[h8_rashi])=="mangal");
    bool h8_lord_shani = (lower2(rashi_lords[h8_rashi])=="shani");
    bool h8_lord_chandra = (lower2(rashi_lords[h8_rashi])=="chandra");
    bool h8_lord_surya = (lower2(rashi_lords[h8_rashi])=="surya");
    auto balanceScore = [](PeakInfo &p){ double a[8]={(double)p.ju8,(double)p.sa8,(double)p.ju7,(double)p.sa7,(double)p.ra_l7,(double)p.ra_l8,(double)p.ve8,(double)p.dk}; double m=0; for(int i=0;i<8;i++) m+=a[i]; m/=8; double v=0; for(int i=0;i<8;i++) v+=(a[i]-m)*(a[i]-m); v/=8; return 1000.0 - sqrt(v); };

    sort(byScore.begin(), byScore.end(), [&](auto &a, auto &b){
        auto finalScore = [&](PeakInfo &p){
            int min5 = min({p.ju8,p.sa8,p.ju7,p.sa7,p.ve8});
            double bal = balanceScore(p);
            int ideal = is_female?20:30;
            int ve8_w = 3, sa7_w = 1;
            if(l7_eq_l8){ ve8_w=3; sa7_w=1; }
            else if(h8_lord_mangal){ ve8_w=50; sa7_w=1; }
            else if(h8_lord_budha){ ve8_w=20; sa7_w=0; }
            else if(h8_lord_shani){ ve8_w=10; sa7_w=1; }
            else if(h8_lord_chandra||h8_lord_surya){ ve8_w=15; sa7_w=h8_lord_surya?0:1; }
            double s = bal + min5 + p.ve8*ve8_w + p.ra_l7 + p.sa7*sa7_w - p.ra_l8*2 - abs(p.age-ideal)*40;
            if(l7_eq_l8) s += p.sa7*4;
            if(!h8_lord_shukra && p.sa8==0) s -= 500;
            return s;
        };
        return finalScore(a) > finalScore(b);
    });
    sort(allYears.begin(), allYears.end(), [](auto &a, auto &b){return a.year<b.year;});
    int topN = min((int)byScore.size(),3);

    if(html_mode){
        printf("<div style='font-family:Inter,Arial;padding:10px;background:#0f1419;border-radius:10px'>");
        printf("<div style='color:#f39c12;font-weight:bold;margin:8px 0'>💍 %s - %s: <b style='color:#fff'>%s</b> | %s %d | %s %d %s %d</div>",
            T("Marriage Prediction Engine","వివాహ అంచనా"), T("Native","జాతకుడు"), is_female?T("FEMALE","స్త్రీ"):T("MALE","పురుషుడు"),
            T("Birth Year","పుట్టిన సంవత్సరం"), b_y, T("Scanning from","స్కాన్"), start_year, T("to","నుండి"), end_year);
        if(topN>0){
            printf("<div style='background:#1e2a3a;border-left:5px solid #2ecc71;padding:10px;margin:10px 0;border-radius:6px'>");
            printf("<div style='color:#2ecc71;font-weight:bold'>⭐ %s: %d</div>", T("ULTIMATE","అత్యుత్తమం"), byScore[0].year);
            printf("<div style='color:#95a5a6;font-size:12px'>TOP 3: "); for(int i=0;i<topN;i++) printf("%d ",byScore[i].year); printf("</div></div>");
        }
        printf("<table style='width:100%%;border-collapse:collapse;font-size:13px;background:#111'><tr style='background:#2c3e50;color:#f1c40f'><th style='padding:8px'>%s</th><th style='padding:8px'>%s</th><th style='padding:8px'>%s</th></tr>",
            T("Window [Start - End]","కాలం"), T("Marriage Phase","వివాహ దశ"), T("Astrological Triggers","జ్యోతిష కారణాలు"));
        for(auto &pk: allYears){
            string phase=T("Favorable & Stable","అనుకూలం"); string color="#bdc3c7"; string trig="";
            if(pk.ju7>100) trig+= string(T("Jupiter blesses 7th ","గురుడు 7వ "))+"["+to_string(pk.ju7)+"d] ";
            if(pk.sa7>100) trig+= string(T("Saturn blesses 7th ","శని 7వ "))+"["+to_string(pk.sa7)+"d] ";
            if(pk.ju8>200 && pk.sa8>200) trig+= T("DOUBLE 8TH LOCK ","డబుల్ 8వ లాక్ ");
            if(trig.empty()) trig = T("Mild support","స్వల్ప అనుకూలం");
            for(int i=0;i<topN;i++) if(pk.year==byScore[i].year){
                if(i==0){ phase=T("BEST MARRIAGE WINDOW ⭐ HIGHEST","అత్యుత్తమ వివాహం ⭐"); color="#2ecc71"; }
                else if(i==1){ phase=T("Favorable Alliance","అనుకూల సంబంధం"); color="#f1c40f"; }
                else { phase=T("Good Proposal","మంచి ప్రతిపాదన"); color="#3498db"; }
            }
            char win[64]; sprintf(win,"%s → %s (Age %d)",pk.first.c_str(),pk.last.c_str(),pk.age);
            printf("<tr style='border-bottom:1px solid #333'><td style='padding:8px;color:#2ecc71'>%s</td><td style='padding:8px'><b style='color:%s'>%s</b></td><td style='padding:8px;color:#95a5a6'>%s</td></tr>", win, color.c_str(), phase.c_str(), trig.c_str());
        }
        printf("</table></div>");
    } else {
        printf("\n========================================================================================================================\n");
        printf("Marriage Prediction Engine - Native: %s | Birth Year %d | Scanning from %d to %d\n", is_female?"FEMALE":"MALE", b_y, start_year, end_year);
        printf("========================================================================================================================\n");
        if(topN>0){ printf("ULTIMATE: %d | TOP 3: ", byScore[0].year); for(int i=0;i<topN;i++) printf("%d ",byScore[i].year); printf("\n------------------------------------------------------------------------------------------------------------------------\n"); }
        printf("%-35s | %-30s | %s\n", "Window [Start - End]", "Marriage Phase", "Astrological Triggers");
        printf("------------------------------------------------------------------------------------------------------------------------\n");
        for(auto &pk: allYears){
			string phase="Favorable & Stable";
			string phase_color="\033[0;37m"; // grey - normal
			string trig="";
			if(pk.ju7>100) trig+= "Jupiter 7th ["+to_string(pk.ju7)+"d] ";
			if(pk.sa7>100) trig+= "Saturn 7th ["+to_string(pk.sa7)+"d] ";
			if(pk.ju8>200 && pk.sa8>200) trig+= "DOUBLE 8TH LOCK ";
			if(trig.empty()) trig="Mild support";
			for(int i=0;i<topN;i++) if(pk.year==byScore[i].year){
				if(i==0){ phase="BEST MARRIAGE WINDOW HIGHEST"; phase_color="\033[1;32m"; } // green
				else if(i==1){ phase="Favorable Alliance"; phase_color="\033[1;33m"; } // yellow
				else { phase="Good Proposal"; phase_color="\033[1;34m"; } // blue
			}
			char win[64]; sprintf(win,"%s -> %s (Age %d)",pk.first.c_str(),pk.last.c_str(),pk.age);
			printf("%-35s | %s%-30s\033[0m | %s\n", win, phase_color.c_str(), phase.c_str(), trig.c_str());
		}
        printf("------------------------------------------------------------------------------------------------------------------------\n");
    }
    for(int i=0;i<topN;i++) decode_exact_date(byScore[i].year, asc_rashi, h7_rashi, h8_rashi, dk_rashi, l7_rashi_val, l8_rashi_val, target_natal_rashi, planet_rashis);
}

void predict_job(int start_year, int end_year) {
        int b_y, b_m, b_d; double b_jut;
        swe_revjul(tjd_ut + (location.tz_offset/24.0), SE_GREG_CAL, &b_y, &b_m, &b_d, &b_jut);

        printf("\n=================================================================================================================================\n");
        printf("=== CAREER & JOB PREDICTION ENGINE (NADI & PARASHARI) ===\n");
        printf("=================================================================================================================================\n");
        printf("Scanning %d to %d for New Jobs, Promotions, Career Breaks, and Transitions...\n", start_year, end_year);
        printf("---------------------------------------------------------------------------------------------------------------------------------\n");

        int asc_rashi = planet_rashis[0];
        int mo_rashi = planet_rashis[2];
        int h10_rashi = (asc_rashi + 9) % 12;
        int l10_idx = 1; for(int p=1; p<=7; p++) if(string(rashi_lords[h10_rashi]) == p_names_full[p]) l10_idx = p;
        int l10_rashi = planet_rashis[l10_idx];
        int nat_sa_rashi = planet_rashis[7];
        int nat_ke_rashi = planet_rashis[9];
        int nat_su_rashi = planet_rashis[1];

        double start_jd = swe_julday(start_year, 1, 1, 0.0 - location.tz_offset, SE_GREG_CAL);
        double end_jd = swe_julday(end_year, 12, 31, 0.0 - location.tz_offset, SE_GREG_CAL);

        struct Phase { double start_jd; double end_jd; int peak_pos; int peak_neg; string status; string reason; };
        vector<Phase> phases;
        Phase cur = {0, 0, 0, 0, "", ""};

        auto dist = [](int from, int to) { return (to - from + 12) % 12; };
        auto is_conj = [&](int t, int n) { return t == n; };
        auto is_jup_asp = [&](int t, int n) { int d = dist(t, n); return d==0 || d==4 || d==6 || d==8; }; 
        auto is_sat_asp = [&](int t, int n) { int d = dist(t, n); return d==0 || d==2 || d==6 || d==9; };

        for (double jd = start_jd; jd <= end_jd; jd += 1.0) {
            double xx_ju[6], xx_sa[6], xx_su[6], xx_ra[6]; char serr[256];
            swe_calc_ut(jd, SE_JUPITER, iflag, xx_ju, serr);
            swe_calc_ut(jd, SE_SATURN, iflag, xx_sa, serr);
            swe_calc_ut(jd, SE_SUN, iflag, xx_su, serr);
            swe_calc_ut(jd, node_calc_type, iflag, xx_ra, serr);

            int t_ju = (int)(xx_ju[0] / 30.0), t_sa = (int)(xx_sa[0] / 30.0);
            int t_su = (int)(xx_su[0] / 30.0), t_ra = (int)(xx_ra[0] / 30.0);
            int t_ke = (t_ra + 6) % 12;

            int pos_score = 0; int neg_score = 0; string reason = ""; string status = "";

            // --- NEGATIVE TRIGGERS (Breaks / Friction / Resignations) ---
            if (t_ke == nat_sa_rashi) { neg_score -= 1000; reason += "[Ketu over Natal Saturn (Loss of Interest/Break)] "; }
            if (t_ke == h10_rashi) { neg_score -= 1000; reason += "[Ketu in 10th House (Detachment from Work)] "; }
            if (t_sa == nat_sa_rashi) { neg_score -= 800; reason += "[Saturn Return (Heavy Career Restructuring/Pressure)] "; }
            if (t_sa == nat_ke_rashi) { neg_score -= 800; reason += "[Saturn over Natal Ketu (Career Block/Resignation)] "; }
            if (t_ra == h10_rashi) { neg_score -= 600; reason += "[Rahu in 10th House (Office Politics/Instability)] "; }
            if (t_ra == nat_sa_rashi) { neg_score -= 600; reason += "[Rahu over Natal Saturn (Sudden Shift/Illusion)] "; }
            
            int sat_moon_dist = dist(mo_rashi, t_sa) + 1;
            if (sat_moon_dist == 8) { neg_score -= 600; reason += "[Ashtama Shani (Heavy Work Stress)] "; }
            else if (sat_moon_dist == 12 || sat_moon_dist == 1 || sat_moon_dist == 2) { 
                neg_score -= 300; reason += "[Sade Sati Phase (Structural Changes/Pressure)] "; 
            }

            // --- POSITIVE TRIGGERS (New Job / Promotion) ---
            if (is_jup_asp(t_ju, nat_sa_rashi)) { pos_score += 800; reason += "[Jup blesses Natal Sat (NEW JOB/Expansion)] "; }
            if (is_jup_asp(t_ju, h10_rashi)) { pos_score += 600; reason += "[Jup blesses 10th House (Status Elevation)] "; }
            if (is_jup_asp(t_ju, l10_rashi)) { pos_score += 500; reason += "[Jup blesses 10th Lord (Favorable Authority)] "; }
            if (is_sat_asp(t_sa, nat_su_rashi)) { pos_score += 400; reason += "[Sat activates Natal Sun (Govt/MNC Role/Promotion)] "; }
            if (t_ju == nat_su_rashi) { pos_score += 300; reason += "[Jup over Natal Sun (Recognition/Appreciation)] "; }
            
            if (is_jup_asp(t_ju, h10_rashi) && is_sat_asp(t_sa, h10_rashi)) { pos_score += 500; reason += "[DOUBLE TRANSIT on 10H (Major Career Milestone)] "; }

            if (pos_score >= 500 && (is_conj(t_su, h10_rashi) || is_conj(t_su, nat_sa_rashi))) { 
                pos_score += 200; reason += "[Sun Triggers Exact Timing] "; 
            }

            // --- DETERMINE BROAD PHASE (Bipolar check) ---
            if (neg_score <= -1000) {
                if (pos_score >= 800) status = "CAREER TRANSITION (Resignation + New Offer)";
                else status = "CRITICAL BREAK / RESIGNATION";
            }
            else if (neg_score <= -600) {
                if (pos_score >= 800) status = "HEAVY STRESS / NEW OPPORTUNITY EMERGES";
                else status = "HEAVY STRESS / POLITICS / INSTABILITY";
            }
            else if (pos_score >= 1000) status = "MAJOR PROMOTION / NEW JOB";
            else if (pos_score >= 600) status = "CAREER GROWTH / OFFERS";
            else if (pos_score >= 300 || neg_score <= -300) status = "FAVORABLE & STABLE";
            else status = "Neutral";

            bool is_active = (pos_score >= 300 || neg_score <= -300);

            if (cur.start_jd == 0 && is_active) {
                cur = {jd, jd, pos_score, neg_score, status, reason};
            } else if (is_active) {
                if (status == cur.status && reason == cur.reason) {
                    cur.end_jd = jd;
                    if (pos_score > cur.peak_pos) cur.peak_pos = pos_score;
                    if (neg_score < cur.peak_neg) cur.peak_neg = neg_score;
                } else {
                    if (cur.end_jd - cur.start_jd >= 15.0) phases.push_back(cur);
                    cur = {jd, jd, pos_score, neg_score, status, reason};
                }
            } else {
                if (cur.start_jd != 0) {
                    if (cur.end_jd - cur.start_jd >= 15.0) phases.push_back(cur);
                    cur = {0, 0, 0, 0, "", ""};
                }
            }
        }
        if (cur.start_jd != 0 && cur.end_jd - cur.start_jd >= 15.0) phases.push_back(cur);

        int max_positive_score = 0;
        for (const auto& p : phases) {
            if (p.peak_pos > max_positive_score && (p.status.find("PROMOTION") != string::npos || p.status.find("TRANSITION") != string::npos)) {
                max_positive_score = p.peak_pos;
            }
        }

        if (max_positive_score >= 1000) {
            printf(">> TOP PRIORITY WINDOW(S) FOR NEW JOB / MAJOR SHIFT (Peak Positive Power: %d pts) <<\n", max_positive_score);
            for (const auto& p : phases) {
                if (p.peak_pos == max_positive_score && (p.status.find("PROMOTION") != string::npos || p.status.find("TRANSITION") != string::npos)) {
                    int y1, m1, d1, y2, m2, d2; double jut;
                    swe_revjul(p.start_jd + (location.tz_offset/24.0), SE_GREG_CAL, &y1, &m1, &d1, &jut);
                    swe_revjul(p.end_jd + (location.tz_offset/24.0), SE_GREG_CAL, &y2, &m2, &d2, &jut);
                    printf(" ⭐ %02d/%02d/%04d to %02d/%02d/%04d -> %s\n", d1, m1, y1, d2, m2, y2, p.reason.c_str());
                }
            }
            printf("---------------------------------------------------------------------------------------------------------------------------------\n");
        }

        printf("%-25s | %-45s | %s\n", "Window [Start - End]", "Career Phase", "Astrological Triggers");
        printf("---------------------------------------------------------------------------------------------------------------------------------\n");

        for (const auto& p : phases) {
            int y1, m1, d1, y2, m2, d2; double jut;
            swe_revjul(p.start_jd + (location.tz_offset/24.0), SE_GREG_CAL, &y1, &m1, &d1, &jut);
            swe_revjul(p.end_jd + (location.tz_offset/24.0), SE_GREG_CAL, &y2, &m2, &d2, &jut);
            char s_buf[32], e_buf[32];
            snprintf(s_buf, sizeof(s_buf), "%02d/%02d/%04d", d1, m1, y1);
            snprintf(e_buf, sizeof(e_buf), "%02d/%02d/%04d", d2, m2, y2);
            string win_str = "[ " + string(s_buf) + " - " + string(e_buf) + " ]";
            
            string status_str = p.status;
            if (p.peak_pos == max_positive_score && max_positive_score >= 1000 && (p.status.find("PROMOTION") != string::npos || p.status.find("TRANSITION") != string::npos)) {
                status_str += " ⭐ HIGHEST CHANCE";
            }

            if (html_mode) {
                string color = "#bdc3c7";
                if (p.status.find("CRITICAL BREAK") != string::npos) color = "#e74c3c";
                else if (p.status.find("TRANSITION") != string::npos) color = "#f39c12"; 
                else if (p.status.find("PROMOTION") != string::npos) color = "#2ecc71";
                else if (p.status.find("GROWTH") != string::npos) color = "#27ae60";
                else if (p.status.find("STRESS") != string::npos) color = "#e67e22";
                
                printf("<tr><td>%s</td><td><b style='color:%s;'>%s</b></td><td>%s</td></tr>\n", win_str.c_str(), color.c_str(), status_str.c_str(), p.reason.c_str());
            } else {
                printf("%-25s | %-45s | %s\n", win_str.c_str(), status_str.c_str(), p.reason.c_str());
            }
        }

        if (phases.empty()) {
            printf(" No major career fluctuations or job breaks detected in this timeframe. Stable period.\n");
        }
        printf("---------------------------------------------------------------------------------------------------------------------------------\n");
    }

void predict_business(int start_year, int end_year) {
        int b_y, b_m, b_d; double b_jut;
        swe_revjul(tjd_ut + (location.tz_offset/24.0), SE_GREG_CAL, &b_y, &b_m, &b_d, &b_jut);

        printf("\n=================================================================================================================================\n");
        printf("=== BUSINESS & WEALTH PREDICTION ENGINE (NADI & PARASHARI) ===\n");
        printf("=================================================================================================================================\n");
        printf("Scanning %d to %d for New Business, Expansion, Partnerships, and Friction...\n", start_year, end_year);
        printf("---------------------------------------------------------------------------------------------------------------------------------\n");

        int asc_rashi = planet_rashis[0];
        int mo_rashi = planet_rashis[2];
        
        int h7_rashi = (asc_rashi + 6) % 12; // Business / Partnerships
        int l7_idx = 1; for(int p=1; p<=7; p++) if(string(rashi_lords[h7_rashi]) == p_names_full[p]) l7_idx = p;
        int l7_rashi = planet_rashis[l7_idx];
        
        int h11_rashi = (asc_rashi + 10) % 12; // Gains / Network
        
        int nat_me_rashi = planet_rashis[4]; // Mercury = Karaka for Business/Trade
        int nat_sa_rashi = planet_rashis[7]; // Saturn = Karaka for Karma/Work
        int nat_ke_rashi = planet_rashis[9];
        int nat_su_rashi = planet_rashis[1];

        double start_jd = swe_julday(start_year, 1, 1, 0.0 - location.tz_offset, SE_GREG_CAL);
        double end_jd = swe_julday(end_year, 12, 31, 0.0 - location.tz_offset, SE_GREG_CAL);

        struct Phase { double start_jd; double end_jd; int peak_pos; int peak_neg; string status; string reason; };
        vector<Phase> phases;
        Phase cur = {0, 0, 0, 0, "", ""};

        auto dist = [](int from, int to) { return (to - from + 12) % 12; };
        auto is_conj = [&](int t, int n) { return t == n; };
        auto is_jup_asp = [&](int t, int n) { int d = dist(t, n); return d==0 || d==4 || d==6 || d==8; }; 
        auto is_sat_asp = [&](int t, int n) { int d = dist(t, n); return d==0 || d==2 || d==6 || d==9; };

        for (double jd = start_jd; jd <= end_jd; jd += 1.0) {
            double xx_ju[6], xx_sa[6], xx_su[6], xx_ra[6]; char serr[256];
            swe_calc_ut(jd, SE_JUPITER, iflag, xx_ju, serr);
            swe_calc_ut(jd, SE_SATURN, iflag, xx_sa, serr);
            swe_calc_ut(jd, SE_SUN, iflag, xx_su, serr);
            swe_calc_ut(jd, node_calc_type, iflag, xx_ra, serr);

            int t_ju = (int)(xx_ju[0] / 30.0), t_sa = (int)(xx_sa[0] / 30.0);
            int t_su = (int)(xx_su[0] / 30.0), t_ra = (int)(xx_ra[0] / 30.0);
            int t_ke = (t_ra + 6) % 12;

            int pos_score = 0; int neg_score = 0; string reason = ""; string status = "";

            // --- NEGATIVE TRIGGERS (Breaks / Friction / Losses) ---
            if (t_ke == nat_me_rashi) { neg_score -= 1000; reason += "[Ketu over Natal Mercury (Business Break/Losses)] "; }
            if (t_ke == h7_rashi) { neg_score -= 1000; reason += "[Ketu in 7th House (Partnership Friction/Detachment)] "; }
            if (t_sa == nat_me_rashi) { neg_score -= 800; reason += "[Saturn over Natal Mercury (Heavy Business Pressure/Delays)] "; }
            if (t_sa == h7_rashi) { neg_score -= 800; reason += "[Saturn in 7th House (Strict Tests on Partnerships)] "; }
            if (t_ra == h7_rashi) { neg_score -= 600; reason += "[Rahu in 7th House (Deception/Unstable Partners)] "; }
            if (t_ra == nat_me_rashi) { neg_score -= 600; reason += "[Rahu over Natal Mercury (Risky Investments/Instability)] "; }
            
            int sat_moon_dist = dist(mo_rashi, t_sa) + 1;
            if (sat_moon_dist == 8) { neg_score -= 500; reason += "[Ashtama Shani (Heavy Business Stress)] "; }
            else if (sat_moon_dist == 12 || sat_moon_dist == 1 || sat_moon_dist == 2) { 
                neg_score -= 300; reason += "[Sade Sati Phase (Financial Pressure)] "; 
            }

            // --- POSITIVE TRIGGERS (New Business / Expansion) ---
            if (is_jup_asp(t_ju, nat_me_rashi)) { pos_score += 800; reason += "[Jup blesses Natal Merc (NEW BUSINESS/Expansion)] "; }
            if (is_jup_asp(t_ju, h7_rashi)) { pos_score += 600; reason += "[Jup blesses 7th House (Partnership/Trade Growth)] "; }
            if (is_jup_asp(t_ju, h11_rashi)) { pos_score += 500; reason += "[Jup blesses 11th House (Major Financial Gains)] "; }
            if (is_sat_asp(t_sa, nat_me_rashi)) { pos_score += 400; reason += "[Sat activates Natal Merc (Structured Business Growth)] "; }
            
            if (is_jup_asp(t_ju, h7_rashi) && is_sat_asp(t_sa, h7_rashi)) { pos_score += 500; reason += "[DOUBLE TRANSIT on 7H (Major Business Milestone)] "; }

            if (pos_score >= 500 && (is_conj(t_su, h7_rashi) || is_conj(t_su, nat_me_rashi))) { 
                pos_score += 200; reason += "[Sun Triggers Exact Timing] "; 
            }

            // --- DETERMINE BROAD PHASE (Bipolar check) ---
            if (neg_score <= -1000) {
                if (pos_score >= 800) status = "BUSINESS RESTRUCTURING (Losses + New Pivot)";
                else status = "CRITICAL BREAK / SEVERE LOSSES";
            }
            else if (neg_score <= -600) {
                if (pos_score >= 800) status = "HEAVY FRICTION / SAVED BY NEW DEAL";
                else status = "HEAVY FRICTION / INSTABILITY";
            }
            else if (pos_score >= 1000) status = "MAJOR EXPANSION / NEW BUSINESS";
            else if (pos_score >= 600) status = "BUSINESS GROWTH / PROFITS";
            else if (pos_score >= 300 || neg_score <= -300) status = "FAVORABLE & STABLE";
            else status = "Neutral";

            bool is_active = (pos_score >= 300 || neg_score <= -300);

            if (cur.start_jd == 0 && is_active) {
                cur = {jd, jd, pos_score, neg_score, status, reason};
            } else if (is_active) {
                if (status == cur.status && reason == cur.reason) {
                    cur.end_jd = jd;
                    if (pos_score > cur.peak_pos) cur.peak_pos = pos_score;
                    if (neg_score < cur.peak_neg) cur.peak_neg = neg_score;
                } else {
                    if (cur.end_jd - cur.start_jd >= 15.0) phases.push_back(cur);
                    cur = {jd, jd, pos_score, neg_score, status, reason};
                }
            } else {
                if (cur.start_jd != 0) {
                    if (cur.end_jd - cur.start_jd >= 15.0) phases.push_back(cur);
                    cur = {0, 0, 0, 0, "", ""};
                }
            }
        }
        if (cur.start_jd != 0 && cur.end_jd - cur.start_jd >= 15.0) phases.push_back(cur);

        // --- FIND THE TOP PRIORITY HIGHEST PEAK SCORE ---
        int max_positive_score = 0;
        for (const auto& p : phases) {
            if (p.peak_pos > max_positive_score && (p.status.find("EXPANSION") != string::npos || p.status.find("RESTRUCTURING") != string::npos)) {
                max_positive_score = p.peak_pos;
            }
        }

        if (max_positive_score >= 1000) {
            printf(">> TOP PRIORITY WINDOW(S) FOR NEW BUSINESS / EXPANSION (Peak Positive Power: %d pts) <<\n", max_positive_score);
            for (const auto& p : phases) {
                if (p.peak_pos == max_positive_score && (p.status.find("EXPANSION") != string::npos || p.status.find("RESTRUCTURING") != string::npos)) {
                    int y1, m1, d1, y2, m2, d2; double jut;
                    swe_revjul(p.start_jd + (location.tz_offset/24.0), SE_GREG_CAL, &y1, &m1, &d1, &jut);
                    swe_revjul(p.end_jd + (location.tz_offset/24.0), SE_GREG_CAL, &y2, &m2, &d2, &jut);
                    printf(" ⭐ %02d/%02d/%04d to %02d/%02d/%04d -> %s\n", d1, m1, y1, d2, m2, y2, p.reason.c_str());
                }
            }
            printf("---------------------------------------------------------------------------------------------------------------------------------\n");
        }

        printf("%-25s | %-45s | %s\n", "Window [Start - End]", "Business Phase", "Astrological Triggers");
        printf("---------------------------------------------------------------------------------------------------------------------------------\n");

        for (const auto& p : phases) {
            int y1, m1, d1, y2, m2, d2; double jut;
            swe_revjul(p.start_jd + (location.tz_offset/24.0), SE_GREG_CAL, &y1, &m1, &d1, &jut);
            swe_revjul(p.end_jd + (location.tz_offset/24.0), SE_GREG_CAL, &y2, &m2, &d2, &jut);
            char s_buf[32], e_buf[32];
            snprintf(s_buf, sizeof(s_buf), "%02d/%02d/%04d", d1, m1, y1);
            snprintf(e_buf, sizeof(e_buf), "%02d/%02d/%04d", d2, m2, y2);
            string win_str = "[ " + string(s_buf) + " - " + string(e_buf) + " ]";
            
            string status_str = p.status;
            if (p.peak_pos == max_positive_score && max_positive_score >= 1000 && (p.status.find("EXPANSION") != string::npos || p.status.find("RESTRUCTURING") != string::npos)) {
                status_str += " ⭐ HIGHEST CHANCE";
            }

            if (html_mode) {
                string color = "#bdc3c7";
                if (p.status.find("CRITICAL BREAK") != string::npos) color = "#e74c3c";
                else if (p.status.find("RESTRUCTURING") != string::npos) color = "#f39c12"; 
                else if (p.status.find("EXPANSION") != string::npos) color = "#2ecc71";
                else if (p.status.find("GROWTH") != string::npos) color = "#27ae60";
                else if (p.status.find("FRICTION") != string::npos) color = "#e67e22";
                
                printf("<tr><td>%s</td><td><b style='color:%s;'>%s</b></td><td>%s</td></tr>\n", win_str.c_str(), color.c_str(), status_str.c_str(), p.reason.c_str());
            } else {
                printf("%-25s | %-45s | %s\n", win_str.c_str(), status_str.c_str(), p.reason.c_str());
            }
        }

        if (phases.empty()) {
            printf(" No major business fluctuations detected in this timeframe. Stable period.\n");
        }
        printf("---------------------------------------------------------------------------------------------------------------------------------\n");
    }
	
void predict_study(int start_year, int end_year) {
        int b_y, b_m, b_d; double b_jut;
        swe_revjul(tjd_ut + (location.tz_offset/24.0), SE_GREG_CAL, &b_y, &b_m, &b_d, &b_jut);

        printf("\n=================================================================================================================================\n");
        printf("=== EDUCATION & STUDY PREDICTION ENGINE (NADI & PARASHARI) ===\n");
        printf("=================================================================================================================================\n");
        printf("Scanning %d to %d for Academic Success, Admissions, Focus, Distractions, and Study Breaks...\n", start_year, end_year);
        printf("---------------------------------------------------------------------------------------------------------------------------------\n");

        int asc_rashi = planet_rashis[0];
        int mo_rashi = planet_rashis[2];
        
        int h4_rashi = (asc_rashi + 3) % 12; // Primary Education
        int l4_idx = 1; for(int p=1; p<=7; p++) if(string(rashi_lords[h4_rashi]) == p_names_full[p]) l4_idx = p;
        int l4_rashi = planet_rashis[l4_idx];

        int h5_rashi = (asc_rashi + 4) % 12; // Undergraduate / Intellect
        int l5_idx = 1; for(int p=1; p<=7; p++) if(string(rashi_lords[h5_rashi]) == p_names_full[p]) l5_idx = p;
        int l5_rashi = planet_rashis[l5_idx];
        
        int h9_rashi = (asc_rashi + 8) % 12; // Masters / Higher Education
        int l9_idx = 1; for(int p=1; p<=7; p++) if(string(rashi_lords[h9_rashi]) == p_names_full[p]) l9_idx = p;
        int l9_rashi = planet_rashis[l9_idx];

        int nat_me_rashi = planet_rashis[4]; // Mercury = Karaka for Schooling/Intellect
        int nat_ju_rashi = planet_rashis[5]; // Jupiter = Karaka for Higher Education/Wisdom
        
        double start_jd = swe_julday(start_year, 1, 1, 0.0 - location.tz_offset, SE_GREG_CAL);
        double end_jd = swe_julday(end_year, 12, 31, 0.0 - location.tz_offset, SE_GREG_CAL);

        struct Phase { double start_jd; double end_jd; int peak_score; string status; string reason; };
        vector<Phase> phases;
        Phase cur = {0, 0, 0, "", ""};

        auto dist = [](int from, int to) { return (to - from + 12) % 12; };
        auto is_conj = [&](int t, int n) { return t == n; };
        auto is_jup_asp = [&](int t, int n) { int d = dist(t, n); return d==0 || d==4 || d==6 || d==8; }; 
        auto is_sat_asp = [&](int t, int n) { int d = dist(t, n); return d==0 || d==2 || d==6 || d==9; };

        for (double jd = start_jd; jd <= end_jd; jd += 1.0) {
            double xx_ju[6], xx_sa[6], xx_su[6], xx_ra[6]; char serr[256];
            swe_calc_ut(jd, SE_JUPITER, iflag, xx_ju, serr);
            swe_calc_ut(jd, SE_SATURN, iflag, xx_sa, serr);
            swe_calc_ut(jd, SE_SUN, iflag, xx_su, serr);
            swe_calc_ut(jd, node_calc_type, iflag, xx_ra, serr);

            int t_ju = (int)(xx_ju[0] / 30.0), t_sa = (int)(xx_sa[0] / 30.0);
            int t_su = (int)(xx_su[0] / 30.0), t_ra = (int)(xx_ra[0] / 30.0);
            int t_ke = (t_ra + 6) % 12;

            int pos_score = 0; int neg_score = 0; string reason = ""; string status = "";

            // --- NEGATIVE TRIGGERS (Breaks / Friction / Loss of Focus) ---
            if (t_ke == nat_me_rashi) { neg_score -= 1000; reason += "[Ketu over Natal Mercury (Loss of Focus/Study Break)] "; }
            if (t_ke == h4_rashi || t_ke == h5_rashi) { neg_score -= 1000; reason += "[Ketu hits 4H/5H (Academic Detachment/Failures)] "; }
            
            if (t_sa == nat_me_rashi) { neg_score -= 800; reason += "[Saturn over Natal Mercury (Heavy Academic Pressure/Delays)] "; }
            if (t_sa == h4_rashi || t_sa == h5_rashi) { neg_score -= 800; reason += "[Saturn hits 4H/5H (Strict Evaluation/Obstacles)] "; }
            
            if (t_ra == mo_rashi || t_ra == nat_me_rashi) { neg_score -= 600; reason += "[Rahu hits Mind/Mercury (Distractions/Overthinking)] "; }
            
            int sat_moon_dist = dist(mo_rashi, t_sa) + 1;
            if (sat_moon_dist == 8) { neg_score -= 500; reason += "[Ashtama Shani (Heavy Exam Pressure/Stress)] "; }
            
            if (is_sat_asp(t_sa, nat_me_rashi)) { neg_score -= 400; reason += "[Saturn restricts Natal Mercury (Hard Syllabus/Delays)] "; }
            if (is_sat_asp(t_sa, h4_rashi) || is_sat_asp(t_sa, h5_rashi)) { neg_score -= 400; reason += "[Saturn aspects 4H/5H (Slow Progress)] "; }

            // --- POSITIVE TRIGGERS (Academic Success / Admissions) ---
            if (is_jup_asp(t_ju, h4_rashi) || is_jup_asp(t_ju, nat_me_rashi)) { pos_score += 500; reason += "[Jup blesses 4H/Mercury (Excellent Basic Education Focus)] "; }
            if (is_jup_asp(t_ju, h5_rashi) || is_jup_asp(t_ju, l5_rashi)) { pos_score += 600; reason += "[Jup blesses 5H (Success in Exams/Undergrad Admission)] "; }
            if (is_jup_asp(t_ju, h9_rashi) || is_jup_asp(t_ju, nat_ju_rashi)) { pos_score += 600; reason += "[Jup blesses 9H/Jupiter (Masters/Higher Education)] "; }
            
            // Double transit on 5H/9H
            if (is_jup_asp(t_ju, h5_rashi) && is_sat_asp(t_sa, h5_rashi)) { pos_score += 400; reason += "[DOUBLE TRANSIT on 5H (Major Undergrad Milestone)] "; }
            if (is_jup_asp(t_ju, h9_rashi) && is_sat_asp(t_sa, h9_rashi)) { pos_score += 400; reason += "[DOUBLE TRANSIT on 9H (Major Masters Study Milestone)] "; }

            // Sun acts as a monthly timing detonator
            if (pos_score >= 500 && (is_conj(t_su, h5_rashi) || is_conj(t_su, h9_rashi) || is_conj(t_su, nat_me_rashi))) { 
                pos_score += 200; reason += "[Sun Triggers Exact Timing] "; 
            }

            int score = pos_score + neg_score;

            // --- DETERMINE BROAD PHASE ---
            if (neg_score <= -1000 && score < 0) status = "SEVERE STUDY BREAK / EXAM FAILURES";
            else if (score <= -600) status = "ACADEMIC STRUGGLE / LOSS OF INTEREST";
            else if (score <= -300) status = "DISTRACTIONS / EXAM STRESS";
            else if (score >= 1000 && neg_score >= -400) status = "MAJOR ACADEMIC SUCCESS / ADMISSION";
            else if (score >= 600 && neg_score >= -400) status = "EXCELLENT FOCUS / EXAM CLEARANCE";
            else if (score >= 300) status = "STABLE LEARNING & HARD WORK";
            else status = "MIXED RESULTS / AVERAGE FOCUS";

            int effective_score = (score >= 300 || score <= -300) ? score : 0;

            if (cur.start_jd == 0 && effective_score != 0) {
                cur = {jd, jd, effective_score, status, reason};
            } else if (effective_score != 0) {
                if (status == cur.status && reason == cur.reason) {
                    cur.end_jd = jd;
                    if (abs(effective_score) > abs(cur.peak_score)) { cur.peak_score = effective_score; }
                } else {
                    if (cur.end_jd - cur.start_jd >= 15.0) phases.push_back(cur); // Only keep periods > 15 days
                    cur = {jd, jd, effective_score, status, reason};
                }
            } else {
                if (cur.start_jd != 0) {
                    if (cur.end_jd - cur.start_jd >= 15.0) phases.push_back(cur);
                    cur = {0, 0, 0, "", ""};
                }
            }
        }
        if (cur.start_jd != 0 && cur.end_jd - cur.start_jd >= 15.0) phases.push_back(cur);

        // --- FIND THE TOP PRIORITY HIGHEST PEAK SCORE ---
        int max_positive_score = 0;
        for (const auto& p : phases) {
            if (p.peak_score > max_positive_score && p.status.find("MAJOR ACADEMIC SUCCESS") != string::npos) {
                max_positive_score = p.peak_score;
            }
        }

        // Print Top Priority Highlights at the top
        if (max_positive_score >= 1000) {
            printf(">> TOP PRIORITY WINDOW(S) FOR HIGHER EDUCATION / ADMISSION (Peak Power: %d pts) <<\n", max_positive_score);
            for (const auto& p : phases) {
                if (p.peak_score == max_positive_score && p.status.find("MAJOR ACADEMIC SUCCESS") != string::npos) {
                    int y1, m1, d1, y2, m2, d2; double jut;
                    swe_revjul(p.start_jd + (location.tz_offset/24.0), SE_GREG_CAL, &y1, &m1, &d1, &jut);
                    swe_revjul(p.end_jd + (location.tz_offset/24.0), SE_GREG_CAL, &y2, &m2, &d2, &jut);
                    printf(" ⭐ %02d/%02d/%04d to %02d/%02d/%04d -> %s\n", d1, m1, y1, d2, m2, y2, p.reason.c_str());
                }
            }
            printf("---------------------------------------------------------------------------------------------------------------------------------\n");
        }

        printf("%-25s | %-42s | %s\n", "Window [Start - End]", "Study Phase", "Astrological Triggers");
        printf("---------------------------------------------------------------------------------------------------------------------------------\n");

        // --- OUTPUT PRINTING ---
        for (const auto& p : phases) {
            int y1, m1, d1, y2, m2, d2; double jut;
            swe_revjul(p.start_jd + (location.tz_offset/24.0), SE_GREG_CAL, &y1, &m1, &d1, &jut);
            swe_revjul(p.end_jd + (location.tz_offset/24.0), SE_GREG_CAL, &y2, &m2, &d2, &jut);
            char s_buf[32], e_buf[32];
            snprintf(s_buf, sizeof(s_buf), "%02d/%02d/%04d", d1, m1, y1);
            snprintf(e_buf, sizeof(e_buf), "%02d/%02d/%04d", d2, m2, y2);
            string win_str = "[ " + string(s_buf) + " - " + string(e_buf) + " ]";
            
            string status_str = p.status;
            if (p.peak_score == max_positive_score && max_positive_score >= 1000 && p.status.find("MAJOR ACADEMIC SUCCESS") != string::npos) {
                status_str += " ⭐ HIGHEST CHANCE";
            }

            if (html_mode) {
                string color = (p.peak_score > 0) ? "#2ecc71" : "#e74c3c";
                printf("<tr><td>%s</td><td><b style='color:%s;'>%s</b></td><td>%s</td></tr>\n", win_str.c_str(), color.c_str(), status_str.c_str(), p.reason.c_str());
            } else {
                printf("%-25s | %-42s | %s\n", win_str.c_str(), status_str.c_str(), p.reason.c_str());
            }
        }

        if (phases.empty()) {
            printf(" No major academic fluctuations detected in this timeframe. Stable period.\n");
        }
        printf("---------------------------------------------------------------------------------------------------------------------------------\n");
    }
void finalize_json() { json_output += "}"; printf("%s\n", json_output.c_str()); }
// Helper to safely access array strings
string safe_str(const string* arr, int idx, int size) {
    if (idx < 0 || idx >= size) return "Unknown";
    return arr[idx];
}

void export_web_json(int t_year, int t_month, int t_day) {
    json root;

    // 1. Birth Chart (Renamed key to match JS: tab_birth)
    root["tab_birth"]["lagna"] = rashi_names[planet_rashis[0]];
    root["tab_birth"]["lagna_degree"] = fmod(planet_lons[0], 30.0);
    
    json planets = json::array();
    for (int i = 1; i <= 9; i++) {
        planets.push_back({
            {"name", p_names_full[i]},
            {"rashi", rashi_names[planet_rashis[i]]},
            {"degree", fmod(planet_lons[i], 30.0)},
            {"nakshatra", nak_names[(int)(planet_lons[i] / (360.0 / 27.0))]}
        });
    }
    root["tab_birth"]["planets"] = planets;

    // 2. Mangal Dosha (Renamed key to match JS: tab_dosha)
    int ma_h_lagna = (planet_rashis[3] - planet_rashis[0] + 12) % 12 + 1;
    root["tab_dosha"]["mangal_dosha"] = (ma_h_lagna==1 || ma_h_lagna==2 || ma_h_lagna==4 || ma_h_lagna==7 || ma_h_lagna==8 || ma_h_lagna==12);
    root["tab_dosha"]["analysis"] = "Mangal Dosha calculation complete.";

    // 3. Dasha (Renamed key to match JS: tab_dasha)
    int md, ad;
    double target_jd = swe_julday(t_year, t_month, t_day, 12.0 - location.tz_offset, SE_GREG_CAL);
    get_active_dasha_lords(target_jd, md, ad);
    root["tab_dasha"]["mahadasha"] = dasha_lords[md];
    root["tab_dasha"]["antardasha"] = dasha_lords[ad];

    cout << root.dump(4) << endl; 
}

void print_birth_details_html() {
        if (!html_mode) return;
        
        string print_name = user_name.empty() ? "Guest" : user_name;
        string print_gender = user_gender.empty() ? "Not Specified" : user_gender;

        const char* months[] = {"", "January", "February", "March", "April", "May", "June", "July", "August", "September", "October", "November", "December"};
        
        double ayanamsa_val = swe_get_ayanamsa_ut(tjd_ut);
        int ay_d = (int)ayanamsa_val; double ay_f = ayanamsa_val - ay_d;
        int ay_m = (int)(ay_f * 60.0); int ay_s = (int)round((ay_f * 60.0 - ay_m) * 60.0);
        
        double xx[6]; char serr[256];
        swe_calc_ut(tjd_ut, SE_MOON, iflag, xx, serr);
        double temp_moon_lon = xx[0];
        int mo_nak = (int)(temp_moon_lon / (360.0 / 27.0));
        int mo_rasi = (int)(temp_moon_lon / 30.0);

        int y, m, d; double jut;
        swe_revjul(tjd_ut + (location.tz_offset / 24.0), SE_GREG_CAL, &y, &m, &d, &jut);

        double noon_jd = swe_julday(y, m, d, 12.0, SE_GREG_CAL);
        int calc_weekday = (int)(floor(noon_jd + 1.5)) % 7; 

        int th = (int)local_hour_decimal;
        int tmin = (int)((local_hour_decimal - th) * 60.0);
        int tsec = (int)round((((local_hour_decimal - th) * 60.0) - tmin) * 60.0);
        
        // Safely cascade fractions so 59.99 rolls over to the next minute
        if (tsec >= 60) { tsec -= 60; tmin += 1; } 
        if (tmin >= 60) { tmin -= 60; th += 1; }
        if (th >= 24) { th -= 24; }

        int tz_h = (int)location.tz_offset;
        int tz_m = (int)(abs(location.tz_offset - tz_h) * 60);
        char tz_sign = (location.tz_offset >= 0) ? '+' : '-';

        char date_buf[64], time_buf[64], ay_buf[64];
        snprintf(date_buf, sizeof(date_buf), "%s %02d, %04d %s", months[m], d, y, weekdays[calc_weekday]);
        
        // Added :%02d to inject the exact seconds into the display
        snprintf(time_buf, sizeof(time_buf), "%d:%02d:%02d %s (%c%02d:%02d)", 
                 (th % 12 == 0 ? 12 : th % 12), tmin, tsec, (th >= 12 ? "PM" : "AM"), tz_sign, abs(tz_h), tz_m);
        snprintf(ay_buf, sizeof(ay_buf), "Lahiri (%02d° %02d' %02d\")", ay_d, ay_m, ay_s);

        // --- NEW BILINGUAL TRANSLATION FOR THE ENTIRE TABLE ---
        printf("<br><div style='max-width: 700px; margin-bottom: 20px;'>");
        printf("<p style='color: #888; font-size: 14px; margin-top: 0; margin-bottom: 10px;'>%s</p>", telugu_mode ? "జనన వివరాలు ఆధారంగా లెక్కించబడినవి:" : "All calculations & chart are based on the following input:");
        printf("<table class='data-table' style='margin-top: 0;'>");
        printf("<tr><th style='width: 35%%;'>%s</th><td>%s</td></tr>", telugu_mode ? "పేరు" : "Name", print_name.c_str());
        printf("<tr><th>%s</th><td>%s</td></tr>", telugu_mode ? "లింగం" : "Gender", print_gender.c_str());
        printf("<tr><th>%s</th><td>%s</td></tr>", telugu_mode ? "జనన తేదీ" : "Birth Date", date_buf);
        printf("<tr><th>%s</th><td>%s</td></tr>", telugu_mode ? "జనన సమయం" : "Birth Time", time_buf);
        printf("<tr><th>%s</th><td>%s</td></tr>", telugu_mode ? "జన్మస్థలం" : "Place of Birth", location.name.c_str());
        
        // Use get_nak_name and get_rashi_name for complete bilingual support!
        printf("<tr><th><span style='color: #3498db;'>%s</span></th><td><span style='color: #3498db;'>%s</span></td></tr>", telugu_mode ? "నక్షత్రం" : "Nakshatra", get_nak_name(mo_nak).c_str());
        printf("<tr><th>%s</th><td>%s</td></tr>", telugu_mode ? "రాశి" : "Rasi", get_rashi_name(mo_rasi).c_str());
        
        printf("<tr><th>%s</th><td>%s</td></tr>", telugu_mode ? "అయనాంశ" : "Ayanamsa", ay_buf);
        printf("</table>");
        printf("<h2 style='margin-top: 25px; margin-bottom: 5px; color: var(--accent);'>%s</h2>", telugu_mode ? "గ్రహ స్థానాలు (Planet Positions)" : "Planet Positions");
        printf("<p style='color: #888; font-size: 14px; margin-top: 0; margin-bottom: 10px;'>%s</p>", telugu_mode ? "జనన తేదీ, సమయం మరియు ప్రదేశం ఆధారంగా గ్రహాల స్థానాలు క్రింది పట్టికలో ఉన్నాయి." : "The table below shows the position of planets at the date, time and place of birth.");
        printf("</div>");
        fflush(stdout); // <--- FORCES DATA TO JAVASCRIPT IMMEDIATELY
    }

// NEW FUNCTION - Marriage Promise - No redeclaration with age_gap

int analyze_marriage_promise() // returns count
{
    if (json_mode) return 1;
    int asc_rashi = planet_rashis[0];
    auto get_lord = [](int rashi){ const int lords[]={3,6,4,2,1,4,6,3,5,7,7,5}; return lords[rashi%12]; };
    auto check_aspect = [&](int p,int tr){ int r=planet_rashis[p]; int d=(tr-r+12)%12+1; if(d==7)return true; if(p==3&&(d==4||d==8))return true; if(p==5&&(d==5||d==9))return true; if(p==7&&(d==3||d==10))return true; return false; };
    auto is_dual = [](int rashi){ return rashi==2||rashi==5||rashi==8||rashi==11; };
    auto is_afflicted = [&](int p){ for(int q=7;q<=9;q++) if(check_aspect(q, planet_rashis[p]) || planet_rashis[q]==planet_rashis[p]) return true; return false; };
    int h7_rashi=(asc_rashi+6)%12; int h9_rashi=(asc_rashi+8)%12; int h11_rashi=(asc_rashi+10)%12;
    int h_of_ve=(planet_rashis[6]-asc_rashi+12)%12+1;
    std::vector<std::vector<int>> av_table = {{},{1,2,4,7,8,9,10,11},{3,6,10,11,12},{1,2,4,7,8,10,11},{1,2,3,5,6,10,11,12},{1,2,3,4,7,8,10,11},{3,4,5,8,9,10,11},{3,5,6,10,11,12},{1,2,3,4,5,8,9,11},{1,2,4,6,8,9,10,11}};
    auto get_ashtak_bindu = [&](int target_rashi){ int total=0; for(int p=1;p<=7;p++){ int p_rashi=planet_rashis[p]; int offset = (target_rashi - p_rashi +12)%12+1; for(int h: av_table[p]) if(h==offset) total++; } return total; };
    int av7 = get_ashtak_bindu(h7_rashi); int av9 = get_ashtak_bindu(h9_rashi); int av11 = get_ashtak_bindu(h11_rashi);
    int l7 = get_lord(h7_rashi); int l9 = get_lord(h9_rashi);
    int l7_house = (planet_rashis[l7] - asc_rashi +12)%12+1; if(l7_house<=0) l7_house+=12;
    int l7_rashi_placement = planet_rashis[l7];
    bool ketu_in_7th = (planet_rashis[9]==h7_rashi); bool rahu_in_7th = (planet_rashis[8]==h7_rashi); bool sat_in_7th = (planet_rashis[7]==h7_rashi);
    bool l7_dual = is_dual(h7_rashi); bool l7_in_6_8_12 = (l7_house==6||l7_house==8||l7_house==12); bool l7_aff = is_afflicted(l7);
    bool venus_dual = is_dual(planet_rashis[6]); bool venus_aff = is_afflicted(6);
    int d9_asc=get_varga(9, planet_lons[0]); int d9_7th_r = (d9_asc+6)%12; bool d9_7th_aff=false; for(int p=7;p<=9;p++) if(get_varga(9, planet_lons[p])==d9_7th_r) d9_7th_aff=true;
    bool l7_in_9th = (l7_rashi_placement==h9_rashi); bool l9_in_7th = (planet_rashis[l9]==h7_rashi);
    bool l7_in_11th = (l7_rashi_placement==h11_rashi); bool l7_in_7th = (l7_rashi_placement==h7_rashi);

    int score2=0; std::string reasons="";
    if(ketu_in_7th){ score2+=2; reasons+="Ketu7 + "; }
    if(av7<=3){ score2+=2; reasons+="AV7<=3 + "; }
    // FIX: Your data Malli has Ve in 11th + AV7=6 => should count as 2nd marriage
    if(h_of_ve==11 && av7<=6){ score2+=2; reasons+="Ve11+AV7<=6(Bahu) + "; }
    if(h_of_ve==8 && av7<=5){ score2+=2; reasons+="Ve8+AV7<=5 + "; }
    // FIX: L7 in 9th is strong for 2nd marriage in your dataset (Malli, NTR)
    if(l7_in_9th && av9<=6){ score2+=2; reasons+="L7in9+AV9<=6 + "; }
    else if(l7_in_9th){ score2+=1; reasons+="L7in9(supp) + "; }
    if(l9_in_7th && av7<=6){ score2+=2; reasons+="L9in7+AV7<=6 + "; }
    if(l7_in_6_8_12 && l7_aff){ score2+=2; reasons+="L7 6/8/12+aff + "; }
    if(l7_dual && l7_aff){ score2+=1; reasons+="L7dual+aff + "; }
    if(venus_dual && venus_aff){ score2+=1; reasons+="Ve dual+aff + "; }
    if(d9_7th_aff && av7<=5){ score2+=1; reasons+="D9-7aff + "; }
    if(rahu_in_7th && av7<=5){ score2+=1; reasons+="Rahu7+AV<=5 + "; }
    if(l7_in_11th){ score2+=1; reasons+="L7in11 + "; }

    int marriage_count=1;
    if(score2>=2) marriage_count=2; // <-- Your Malli now: Ve11(2) + L7in9+AV9(2)=4 => 2 marriages
    if(marriage_count>=2 && (av9<=3 && av11<=3)) { marriage_count=3; reasons+="AV9&11<=3 =>3rd + "; }

    printf("\n=================================================================\n");
    printf("=== MARRIAGE COUNT PROMISE [V1.4 FOR MALLI 2 MARRI] ===\n");
    printf("7th:%s L7H%d L7in9:%d L9in7:%d L7in11:%d Ketu7:%d Rahu7:%d Sat7:%d L7Dual:%d L7Aff:%d VeH:%d AV7:%d AV9:%d AV11:%d Score2:%d\n", (l7_dual?"Dual":"Fixed"), l7_house, l7_in_9th, l9_in_7th, l7_in_11th, ketu_in_7th, rahu_in_7th, sat_in_7th, l7_dual, l7_aff, h_of_ve, av7, av9, av11, score2);
    printf("Reasons: %s\n", reasons.c_str());
    if(marriage_count==1) printf("=> Total 1 marriage (Eka) - Score %d\n", score2);
    else printf("=> Total %d marriages (Bahu) - Score %d\n", marriage_count, score2);
    printf("=================================================================\n");
    return marriage_count;
}

void analyze_spouse_age_gap(bool is_female = false, bool gender_provided = false)
{
    if (json_mode) return;
    //analyze_marriage_promise(); // Call separate function
    printf("\n=================================================================\n");
    printf("=== SPOUSE AGE GAP [V2.17 INDU 12 + MARRIAGE COUNT] ===\n");
    printf("=================================================================\n");
    int asc_rashi = planet_rashis[0];
    auto get_lord = [](int rashi){ const int lords[]={3,6,4,2,1,4,6,3,5,7,7,5}; return lords[rashi%12]; };
    auto check_aspect = [&](int p,int tr){ int r=planet_rashis[p]; int d=(tr-r+12)%12+1; if(d==7)return true; if(p==3&&(d==4||d==8))return true; if(p==5&&(d==5||d==9))return true; if(p==7&&(d==3||d==10))return true; return false; };
    double nak_size=360.0/27.0;
    auto get_star_lord_planet = [&](double lon){ int n=(int)(lon/nak_size); int d_map[]={9,6,1,2,3,8,5,7,4}; return d_map[n%9]; };
    auto get_sublord_planet = [&](double lon){ int d_map[]={9,6,1,2,3,8,5,7,4}; int n=(int)(lon/nak_size); int l=n%9; double pd=lon-(n*nak_size); double cp=0; for(int i=0;i<9;i++){ int sl=(l+i)%9; double ss=(dasha_years[sl]/120.0)*nak_size; cp+=ss; if(pd<cp) return d_map[sl]; } return d_map[l]; };
    auto get_sublord = [&](double lon){ int n=(int)(lon/nak_size); int l=n%9; double pd=lon-(n*nak_size); double cp=0; for(int i=0;i<9;i++){ int sl=(l+i)%9; double ss=(dasha_years[sl]/120.0)*nak_size; cp+=ss; if(pd<cp) return sl; } return l; };
    int d_map[]={9,6,1,2,3,8,5,7,4}; int dk_idx=darakaraka_idx; if(dk_idx<1||dk_idx>9) dk_idx=6;
    int d9_asc=get_varga(9, planet_lons[0]); int d60_asc=get_varga(60, planet_lons[0]); int d27_asc=get_varga(27, planet_lons[0]); int d30_asc=get_varga(30, planet_lons[0]); int d45_asc=get_varga(45, planet_lons[0]);
    int h7_rashi=(asc_rashi+6)%12; int h9_rashi=(asc_rashi+8)%12; int h11_rashi=(asc_rashi+10)%12;
    int h_of_ve=(planet_rashis[6]-asc_rashi+12)%12+1; int ketu_rashi=planet_rashis[9];
    auto get_arudha = [&](int house_rashi){ int lord=get_lord(house_rashi); int lord_pos=planet_rashis[lord]; int arudha=(lord_pos + (lord_pos - house_rashi) + 12)%12; if(arudha==house_rashi) arudha=(arudha+10)%12; return arudha; };
    int h12_rashi=(asc_rashi+11)%12; int UL=get_arudha(h12_rashi); int A7=get_arudha(h7_rashi); int UL_lord=get_lord(UL); int A7_lord=get_lord(A7);
    std::vector<std::vector<int>> av_table = {{},{1,2,4,7,8,9,10,11},{3,6,10,11,12},{1,2,4,7,8,10,11},{1,2,3,5,6,10,11,12},{1,2,3,4,7,8,10,11},{3,4,5,8,9,10,11},{3,5,6,10,11,12},{1,2,3,4,5,8,9,11},{1,2,4,6,8,9,10,11}};
    auto get_ashtak_bindu = [&](int target_rashi){ int total=0; for(int p=1;p<=7;p++){ int p_rashi=planet_rashis[p]; int offset = (target_rashi - p_rashi +12)%12+1; for(int h: av_table[p]) if(h==offset) total++; } return total; };
    auto get_trimsamsa_lord = [&](double lon, int rashi){ double deg=fmod(lon,30.0); if(deg<0) deg+=30.0; bool is_odd = (rashi%2==0); if(is_odd){ if(deg<5) return 3; if(deg<10) return 7; if(deg<18) return 5; if(deg<25) return 4; return 6; } else { if(deg<5) return 6; if(deg<10) return 4; if(deg<18) return 5; if(deg<25) return 7; return 3; } };
    auto get_atmakaraka = [&](){ double maxd=-1; int ak=1; for(int p=1;p<=7;p++){ double d=fmod(planet_lons[p],30.0); if(d<0) d+=30; if(d>maxd){ maxd=d; ak=p; } } return ak; };
    int ak_idx = get_atmakaraka(); int karakamsha_rashi = get_varga(9, planet_lons[ak_idx]); int k7_rashi = (karakamsha_rashi+6)%12; int k7_lord = get_lord(k7_rashi);
    struct PlanetFeatures{ double influence=0; double nature=0; double strength=0; double repeat=0; double total=0; double kp=0; double dignity=0; };
    double nature_mod[10]={0,3,-2,-4,0,4,-3,12,8,8};
    auto get_strength_full = [&](int p){ double st=10; int r=planet_rashis[p]; if(p==1&&r==4) st+=3; if(p==1&&r==0) st+=5; if(p==1&&r==6) st-=5; if(p==2&&r==3) st+=3; if(p==2&&r==1) st+=5; if(p==2&&r==7) st-=5; if(p==3&& (r==0||r==7)) st+=3; if(p==3&&r==9) st+=5; if(p==3&&r==3) st-=5; if(p==4&& (r==2||r==5)) st+=3; if(p==4&&r==5) st+=5; if(p==4&&r==11) st-=5; if(p==5&& (r==8||r==11)) st+=3; if(p==5&&r==3) st+=5; if(p==5&&r==9) st-=5; if(p==6&& (r==1||r==6)) st+=3; if(p==6&&r==11) st+=5; if(p==6&&r==5) st-=5; if(p==7&& (r==9||r==10)) st+=3; if(p==7&&r==6) st+=5; if(p==7&&r==0) st-=5; double sun_lon=planet_lons[1]; double diff=fabs(planet_lons[p]-sun_lon); if(diff>180) diff=360-diff; if(p!=1 && diff<8) st-=2; if(r==get_varga(9, planet_lons[p])) st+=5; if(is_pushkara_navamsha(planet_lons[p])) st+=3; return st; };
    auto calc_full = [&](int target_rashi, int cusp_idx){
        PlanetFeatures local[10]; for(int p=0;p<10;p++){ local[p].influence=0; local[p].nature=nature_mod[p]; local[p].strength=get_strength_full(p); local[p].repeat=0; local[p].total=0; local[p].kp=0; local[p].dignity=get_strength_full(p)-10; }
        int local_csl = d_map[get_sublord(house_cusps[cusp_idx])]; int d9_r = (d9_asc + cusp_idx -1)%12; if(d9_r<0) d9_r+=12; int d9_l=get_lord(d9_r); int d60_r = (d60_asc + cusp_idx -1)%12; if(d60_r<0) d60_r+=12; int d60_l=get_lord(d60_r); int d27_r = (d27_asc + cusp_idx -1)%12; if(d27_r<0) d27_r+=12; int d30_r = (d30_asc + cusp_idx -1)%12; if(d30_r<0) d30_r+=12; int d45_r = (d45_asc + cusp_idx -1)%12; if(d45_r<0) d45_r+=12;
        for(int p=1;p<=9;p++){ double sc=0; if(p==get_lord(target_rashi)) sc+=12; if(p==dk_idx && cusp_idx==7) sc+=10; if(planet_rashis[p]==target_rashi) sc+=15; if(planet_rashis[p]==target_rashi && (p==8||p==9)) sc+=10; if(check_aspect(p,target_rashi)) sc+=6; if(p==local_csl) sc+=12; if(p==d9_l) sc+=8; if(get_varga(9, planet_lons[p])==d9_r) sc+=8; if(p==d60_l) sc+=6; if(get_varga(60, planet_lons[p])==d60_r) sc+=6; if(get_varga(27, planet_lons[p])==d27_r) sc+=3; if(get_varga(30, planet_lons[p])==d30_r) sc+=2; if(get_varga(45, planet_lons[p])==d45_r) sc+=3; if(p==UL_lord && cusp_idx==7) sc+=8; if(planet_rashis[p]==UL) sc+=5; if(check_aspect(p,UL)) sc+=2; if(p==A7_lord && cusp_idx==7) sc+=8; if(planet_rashis[p]==A7) sc+=3; local[p].influence=sc; }
        double kp_b[10]={0}; for(int p=1;p<=9;p++){ if(local[p].influence==0) continue; int sl=get_star_lord_planet(planet_lons[p]); int subl=get_sublord_planet(planet_lons[p]); kp_b[sl]+=local[p].influence*0.5; kp_b[subl]+=local[p].influence*0.8; if(p==dk_idx){ kp_b[sl]+=3; kp_b[subl]+=5; } } for(int p=1;p<=9;p++){ local[p].kp=kp_b[p]; local[p].influence+=kp_b[p]; double rep=0; if(p==get_lord(target_rashi)) rep+=3; if(p==d9_l) rep+=4; if(get_varga(9, planet_lons[p])==d9_r) rep+=4; if(p==d60_l) rep+=6; if(get_varga(60, planet_lons[p])==d60_r) rep+=6; if(get_varga(27, planet_lons[p])==d27_r) rep+=2; if(get_varga(30, planet_lons[p])==d30_r) rep+=1; if(get_varga(45, planet_lons[p])==d45_r) rep+=2; local[p].repeat=rep; local[p].total=local[p].influence * local[p].strength * (1.0+rep/10.0); } return std::array<PlanetFeatures,10>{local[0],local[1],local[2],local[3],local[4],local[5],local[6],local[7],local[8],local[9]};
    };
    double shukra_deg=fmod(planet_lons[6],30.0); if(shukra_deg<0) shukra_deg+=30.0;
    std::string avastha; int add_fig; double maturity_corr=0; double pushkara_corr=0;
    if(shukra_deg<6){ avastha="Bala"; add_fig=18; maturity_corr=0.5; } else if(shukra_deg<12){ avastha="Kumara"; add_fig=18; maturity_corr=0.5; } else if(shukra_deg<18){ avastha="Yuva"; add_fig=(planet_rashis[6]==h11_rashi?17:18); maturity_corr=0.0; } else if(shukra_deg<24){ avastha="Vriddha"; add_fig=8; maturity_corr=-1.5; } else { avastha="Mrita"; add_fig=3; maturity_corr=-1.5; }
    if(is_pushkara_navamsha(planet_lons[6])) pushkara_corr=-1.0;
    if(is_female && (h_of_ve==8||h_of_ve==11) && ketu_rashi!=h7_rashi){ if(shukra_deg<1.0) add_fig=14; else if(shukra_deg<6.0) add_fig=12; else if(shukra_deg<12.0) add_fig=12; }
    double native_age_1st=shukra_deg+add_fig; double ketu_deg=fmod(planet_lons[9],30.0); if(ketu_deg<0) ketu_deg+=30.0;
    double native_age_2nd=(ketu_rashi==h7_rashi)? native_age_1st+11.0+(ketu_deg-20.0) : native_age_1st+11.0+(ketu_deg/2.0); double native_age_3rd=native_age_2nd+10.0;
    int av_bindu_7th = get_ashtak_bindu(h7_rashi); int av_bindu_9th = get_ashtak_bindu(h9_rashi); int av_bindu_11th = get_ashtak_bindu(h11_rashi);
    double av_corr_7th=0; if(av_bindu_7th>30) av_corr_7th=-1.0; else if(av_bindu_7th<25) av_corr_7th=1.5;
    int d9_7th_r = (d9_asc+6)%12; int d9_7th_l = get_lord(d9_7th_r); double d9_l_corr=0; if(d9_7th_l==6||d9_7th_l==5||d9_7th_l==2) d9_l_corr=-0.5; else if(d9_7th_l==7||d9_7th_l==8||d9_7th_l==9||d9_7th_l==3) d9_l_corr=0.5;
    double d9_occ_corr=0; int d9_7th_occ_count=0; for(int p=1;p<=9;p++){ if(get_varga(9, planet_lons[p])==d9_7th_r){ d9_7th_occ_count++; if(p==6||p==5||p==2) d9_occ_corr-=0.3; else if(p==7||p==8||p==9||p==3) d9_occ_corr+=0.3; } }
    int ul_house = (UL - asc_rashi +12)%12+1; double ul_corr=0; if(ul_house==1||ul_house==4||ul_house==7||ul_house==10) ul_corr=-0.5; if(ul_house==6||ul_house==8||ul_house==12) ul_corr=0.8;
    double d30_corr=0; int d30_7lord = get_trimsamsa_lord(planet_lons[get_lord(h7_rashi)], h7_rashi); int d30_ven = get_trimsamsa_lord(planet_lons[6], planet_rashis[6]); if(is_female){ if(d30_7lord==5||d30_7lord==6) d30_corr+=-0.5; else if(d30_7lord==3||d30_7lord==7) d30_corr+=0.5; if(d30_ven==5||d30_ven==6) d30_corr+=-0.5; else if(d30_ven==3||d30_ven==7) d30_corr+=0.5; }
    double kara_corr=0; if(k7_lord==7||k7_lord==8||k7_lord==9) kara_corr+=0.5; else if(k7_lord==6||k7_lord==5) kara_corr-=0.5;
    double sthana_corr=0; int l7_house = (h7_rashi - asc_rashi +12)%12+1; if(l7_house==1||l7_house==4||l7_house==7||l7_house==10||l7_house==5||l7_house==9) sthana_corr=-0.3; else if(l7_house==6||l7_house==8||l7_house==12) sthana_corr=0.3;
    double argala_corr=0; int h2 = (h7_rashi+1)%12; int h4 = (h7_rashi+3)%12; int h11 = (h7_rashi+10)%12; for(int p=1;p<=9;p++){ int pr=planet_rashis[p]; if(pr==h2||pr==h4||pr==h11){ if(p==6||p==5||p==2||p==4) argala_corr-=0.2; else if(p==7||p==8||p==9||p==3) argala_corr+=0.2; } }
    auto pf_7th = calc_full(h7_rashi,7); auto pf_9th = calc_full(h9_rashi,9);
    double max_rep_7=0, max_rep_9=0; for(int p=1;p<=9;p++){ if(pf_7th[p].repeat>max_rep_7) max_rep_7=pf_7th[p].repeat; if(pf_9th[p].repeat>max_rep_9) max_rep_9=pf_9th[p].repeat; }
    printf("\n--- NATIVE Shukra %.2f° %s H%d Age1 %.2f AV7 %d AV9 %d D9_7L %d Max7 %.0f Max9 %.0f\n", shukra_deg, avastha.c_str(), h_of_ve, native_age_1st, av_bindu_7th, av_bindu_9th, d9_7th_l, max_rep_7, max_rep_9);
    const char* names[]={"","Sun","Moon","Mars","Merc","Jup","Ven","Sat","Rahu","Ketu"};
    auto get_dir_pts=[](int p){ if(p==7)return 6; if(p==8||p==9)return 4; if(p==5)return 2; if(p==1)return 1; if(p==3)return-3; if(p==2)return-4; if(p==6)return-5; if(p==4)return-6; return 0; };
    auto get_p_years=[](int p)->double{ if(p==7)return 12.0; if(p==8||p==9)return 10.0; if(p==5)return 5.0; if(p==1)return 3.0; if(p==3)return 2.5; if(p==6)return 1.5; return 0.8; };
    auto calc_final = [&](int target_rashi, int cusp_idx, double av_corr, int av_bindu, std::string title, double marriage_age){
        int l_idx=get_lord(target_rashi); int csl_idx=d_map[get_sublord(house_cusps[cusp_idx])]; int d9_l_idx=get_lord((d9_asc+cusp_idx-1)%12);
        double val_l=get_p_years(l_idx), val_dk=(cusp_idx==7?get_p_years(dk_idx):0), val_csl=get_p_years(csl_idx), val_d9=get_p_years(d9_l_idx);
        double base_gap=((val_l*1.0)+(val_dk*1.5)+(val_csl*2.0)+(val_d9*1.0))/(cusp_idx==7?5.5:4.0);
        int heavy=0; if(l_idx==7||l_idx==8||l_idx==9)heavy++; if(cusp_idx==7 && (dk_idx==7||dk_idx==8||dk_idx==9))heavy++; if(csl_idx==7||csl_idx==8||csl_idx==9)heavy++; if(d9_l_idx==7||d9_l_idx==8||d9_l_idx==9)heavy++; if(planet_rashis[8]==target_rashi||planet_rashis[9]==target_rashi)heavy++;
        if(heavy==1)base_gap+=2.0; else if(heavy==2)base_gap+=5.0; else if(heavy==3)base_gap+=9.0; else if(heavy>=4)base_gap+=14.0;
        double vipareeta_corr=0; bool is_shukra_exalted = (planet_rashis[6]==11); bool is_shukra_vargottama = (get_varga(9, planet_lons[6])==11); bool is_shukra_mrita = (shukra_deg>24.0);
        if(is_shukra_exalted && is_shukra_vargottama && is_shukra_mrita && h_of_ve==8){ vipareeta_corr = (av_bindu<=3)? -6.0 : -4.0; } else if(is_shukra_exalted && is_shukra_vargottama && h_of_ve==8){ vipareeta_corr = -4.0; }
        base_gap += vipareeta_corr;
        int dir_score=0; dir_score+=get_dir_pts(l_idx)*2; if(cusp_idx==7) dir_score+=get_dir_pts(dk_idx)*2; dir_score+=get_dir_pts(csl_idx)*2; dir_score+=get_dir_pts(d9_l_idx);
        for(int p=1;p<=9;p++){ if(planet_rashis[p]==target_rashi) dir_score+=get_dir_pts(p)*2; else if(check_aspect(p,target_rashi)) dir_score+=get_dir_pts(p); }
        int l_house = (target_rashi - asc_rashi +12)%12+1; if(l_house==1||l_house==4||l_house==7||l_house==10) dir_score-=3; if(l_house==6||l_house==8||l_house==12) dir_score+=3;
        int dir_before = dir_score;
        if(dir_score<=-20)base_gap+=2.0; else if(dir_score<=-10)base_gap+=1.0;
        double ntr_first_corr=0;
        if(cusp_idx==7 && h_of_ve==7 && av_bindu<=5 && heavy<=1){
            auto local_pf_tmp = calc_full(target_rashi, cusp_idx);
            double maxR=0, domR=0, maxSc=-1; int domTmp=7;
            for(int p=1;p<=9;p++){ if(local_pf_tmp[p].repeat>maxR) maxR=local_pf_tmp[p].repeat; if(local_pf_tmp[p].total>maxSc){ maxSc=local_pf_tmp[p].total; domTmp=p; } }
            domR = local_pf_tmp[domTmp].repeat;
            if(maxR<=6 && domR==0 && dir_before<=-20){ ntr_first_corr = -7.0; } else if(maxR<=6 && domR<=3 && dir_before<=-20){ ntr_first_corr = -5.0; }
        }
        base_gap += ntr_first_corr;
        if(h_of_ve==8 && cusp_idx==7){ if(!is_shukra_exalted) base_gap+=4.0; dir_score = -20; }
        if(h_of_ve==11 && cusp_idx==7){ dir_score = -20; }
        auto local_pf = calc_full(target_rashi, cusp_idx);
        double total_w=0,total_inf=0,max_sc=-1; int dom=7; double local_max_rep=0;
        for(int p=1;p<=9;p++){ total_w+=local_pf[p].total*local_pf[p].nature; total_inf+=local_pf[p].total; if(local_pf[p].total>max_sc){ max_sc=local_pf[p].total; dom=p; } if(local_pf[p].repeat>local_max_rep) local_max_rep=local_pf[p].repeat; }
        double raw = total_inf>0? total_w/total_inf : 0;
        double feature_corr = (raw - 2.0) * 0.5; if(feature_corr>2.5) feature_corr=2.5; if(feature_corr<-2.5) feature_corr=-2.5;
        double local_extreme=0; bool is_ext=false;
        if((cusp_idx==7 || cusp_idx==9) && shukra_deg < 6.0 && av_bindu <=5 && heavy <=1 && local_max_rep >=7 && h_of_ve >=10){
            is_ext=true; local_extreme = 15.0 + (6.0 - shukra_deg)*2.0; if(av_bindu <=3) local_extreme+=5; if(local_max_rep >=9) local_extreme+=5; if(local_max_rep >=12) local_extreme+=5;
        }
        else if(cusp_idx==9 && shukra_deg < 18.0 && shukra_deg >=6.0 && av_bindu <=5 && heavy <=1 && local_max_rep >=6){
            is_ext=true; local_extreme = 10.0 + (18.0 - shukra_deg)*1.0; if(av_bindu <=3) local_extreme+=10; if(local_max_rep >=8) local_extreme+=5; if(h_of_ve==7) local_extreme+=5; if(is_female && dir_score>=0) dir_score=-20;
        }
        double indu_h10_corr=0;
        if(cusp_idx==7 && h_of_ve==10 && av_bindu<=5 && local_max_rep>=12 && dir_before<=-30 &&!is_ext){
            indu_h10_corr = 10.0;
        }
        double est_gap = base_gap + feature_corr + maturity_corr + pushkara_corr + av_corr + d9_l_corr + d9_occ_corr + ul_corr + d30_corr + kara_corr + sthana_corr + argala_corr + local_extreme + indu_h10_corr;
        if(local_pf[dom].dignity>=3 || local_pf[dom].dignity<=-5) est_gap*=0.85;
        if(est_gap<0.5) est_gap=0.5; if(est_gap>45) est_gap=45;
        int mn=(int)round(est_gap-1.5), mx=(int)round(est_gap+1.5); if(mn<0) mn=0;
        bool older = is_female? dir_score<0 : dir_score>=0; if(is_female && (h_of_ve==8||h_of_ve==11) && cusp_idx==7) older=true;
        if(!is_female && (h_of_ve==8||h_of_ve==11) && cusp_idx==7) older=false;
        if(is_ext && is_female) older=true;
        std::string gs; if(is_female){ gs = older? "+"+std::to_string(mn)+" to +"+std::to_string(mx)+" yrs (Older)" : "-"+std::to_string(abs(mx))+" to -"+std::to_string(abs(mn))+" yrs (Younger)"; } else { if(older) gs = "+"+std::to_string(mn)+" to +"+std::to_string(mx)+" yrs (Older)"; else gs = "-"+std::to_string(abs(mx))+" to -"+std::to_string(abs(mn))+" yrs (Younger)"; }
        printf("\n--- %s %s---\n Age %.2f Base %.2f Raw %.2f Ext %+.1f Vip %+.1f NTR %+.1f INDU %+.1f => %.2f Heavy %d Dir %d Dom %s Rep %.1f MaxRep %.0f HVe %d\n ==> %s\n", title.c_str(), is_ext?"[EXTREME]":"", marriage_age, base_gap-feature_corr-maturity_corr-pushkara_corr-av_corr-d9_l_corr-d9_occ_corr-ul_corr-d30_corr-kara_corr-sthana_corr-argala_corr-local_extreme-vipareeta_corr-ntr_first_corr-indu_h10_corr, raw, local_extreme, vipareeta_corr, ntr_first_corr, indu_h10_corr, est_gap, heavy, dir_score, names[dom], local_pf[dom].repeat, local_max_rep, h_of_ve, gs.c_str());
    };
    calc_final(h7_rashi,7,av_corr_7th,av_bindu_7th,"1st Marriage (7th)",native_age_1st);
    double av9_corr = (av_bindu_9th>30?-1.0:(av_bindu_9th<25?1.5:0)); calc_final(h9_rashi,9,av9_corr,av_bindu_9th,"2nd Marriage (9th)",native_age_2nd);
    double av11_corr = (av_bindu_11th>30?-1.0:(av_bindu_11th<25?1.5:0)); calc_final(h11_rashi,11,av11_corr,av_bindu_11th,"3rd Marriage (11th) NO-LOCK",native_age_3rd);
    printf("=================================================================\n");
}

};

void calculate_synastry_collisions(const JyotishaEngine& p1, const JyotishaEngine& p2,
                                   int s_year, int s_month, int s_day, int e_year,
                                   bool has_timeframe, int varga_num = 1, int dir_mode = 0) {
    bool html = p1.html_mode;
    bool te = p1.telugu_mode;
    const int IDX_VTX = 10;
    const bool is_d9 = (varga_num == 9);
    const bool run_p1_to_p2 = (dir_mode == 0 || dir_mode == 1);
    const bool run_p2_to_p1 = (dir_mode == 0 || dir_mode == 2);

    string v_tag_en = is_d9 ? "D9 NAVAMSHA" : "D1 RASI";
    string v_tag_te = is_d9 ? "D9 నవాంశ" : "D1 రాశి";
    string dir_tag_en = (dir_mode == 1) ? "P1 -> P2 ONLY" : ((dir_mode == 2) ? "P2 -> P1 ONLY" : "FULL RASHI MATCH ASPECTS");
    string dir_tag_te = (dir_mode == 1) ? "P1 -> P2 మాత్రమే" : ((dir_mode == 2) ? "P2 -> P1 మాత్రమే" : "పరస్పర దృష్టులు");
	
    auto get_varga_lon = [&](const JyotishaEngine& eng, int idx) -> double {
        double base = fmod(eng.planet_lons[idx], 360.0);
        if (base < 0.0) base += 360.0;
        if (is_d9) {
            double d9 = fmod(base * 9.0, 360.0);
            if (d9 < 0.0) d9 += 360.0;
            return d9;
        }
        return base;
    };

    auto get_varga_rashi = [&](const JyotishaEngine& eng, int idx) -> int {
        if (!is_d9) return eng.planet_rashis[idx];
        return static_cast<int>(get_varga_lon(eng, idx) / 30.0) % 12;
    };

    if (html) {
        printf("<h3 style='color: var(--accent); margin-top: 25px; margin-bottom: 10px;'>%s (%s — %s)</h3>",
               te ? "జాతకాల మధ్య గ్రహ కలయికలు (Synastry Overlays)" : "Synastry Overlays (Cross-Aspects & Conjunctions)",
               te ? v_tag_te.c_str() : v_tag_en.c_str(),
               te ? dir_tag_te.c_str() : dir_tag_en.c_str());
        printf("<table class='data-table'><tr><th>%s</th><th>%s</th><th>%s</th><th>%s</th><th>%s</th><th>%s</th><th>%s</th></tr>\n",
               te ? "వ్యక్తి 1 గ్రహం" : "Person 1 Planet",
               te ? "వ్యక్తి 2 గ్రహం" : "Person 2 Planet",
               te ? (is_d9 ? "P1 D9 స్థానం" : "P1 స్థానం") : (is_d9 ? "P1 D9 Position" : "P1 Position"),
               te ? (is_d9 ? "P2 D9 స్థానం" : "P2 స్థానం") : (is_d9 ? "P2 D9 Position" : "P2 Position"),
               te ? "దృష్టి/కలయిక" : "Aspect Type",
               te ? "వ్యత్యాసం (Orb)" : "Separation",
               te ? "మధ్య బిందువు" : "Target Midpoint");
    } else {
        printf("\n=================================================================================================================================================\n");
        if (te) {
            printf("=== జాతకాల మధ్య గ్రహ కలయికలు — %s (%s) ===\n", v_tag_te.c_str(), dir_tag_te.c_str());
        } else {
            printf("=== SYNASTRY %s OVERLAYS (%s) ===\n", v_tag_en.c_str(), dir_tag_en.c_str());
        }
        printf("=================================================================================================================================================\n");
        printf("%-15s | %-15s | %-16s | %-16s | %-22s | %-12s | %-18s\n",
               te ? "P1 గ్రహం" : "P1 Planet",
               te ? "P2 గ్రహం" : "P2 Planet",
               te ? (is_d9 ? "P1 D9 స్థానం" : "P1 స్థానం") : (is_d9 ? "P1 D9 Position" : "P1 Position"),
               te ? (is_d9 ? "P2 D9 స్థానం" : "P2 స్థానం") : (is_d9 ? "P2 D9 Position" : "P2 Position"),
               te ? "దృష్టి/కలయిక" : "Aspect Type",
               te ? "వ్యత్యాసం (Orb)" : "Separation",
               te ? "మధ్య బిందువు" : "Target Midpoint");
        printf("-------------------------------------------------------------------------------------------------------------------------------------------------\n");
    }

    auto format_deg = [&p1](double decimal_degrees) {
        double norm = fmod(decimal_degrees, 360.0);
        if (norm < 0.0) norm += 360.0;
        int d = static_cast<int>(norm); double f_deg = norm - d;
        int m = static_cast<int>(f_deg * 60.0); int s = static_cast<int>(round((f_deg * 60.0 - m) * 60.0));
        if (s >= 60) { s -= 60; m += 1; }
        if (m >= 60) { m -= 60; d += 1; }
        int rashi = (d / 30) % 12; d = d % 30;
        char buf[64];
        snprintf(buf, sizeof(buf), "%02d°%s %02d'%02d\"", d, p1.get_short_rashi(rashi).c_str(), m, s);
        return string(buf);
    };

    auto format_orb = [](double orb) {
        int d = static_cast<int>(orb); double f_deg = orb - d;
        int m = static_cast<int>(f_deg * 60.0); int s = static_cast<int>(round((f_deg * 60.0 - m) * 60.0));
        if (s >= 60) { s -= 60; m += 1; }
        if (m >= 60) { m -= 60; d += 1; }
        char buf[32]; snprintf(buf, sizeof(buf), "%02d° %02d'%02d\"", d, m, s);
        return string(buf);
    };

    auto get_midpoint = [](double l1, double l2) {
        double diff = std::abs(l1 - l2);
        if (diff > 180.0) {
            return fmod((l1 + l2 + 360.0) / 2.0, 360.0); // Short arc across 0°
        }
        return fmod((l1 + l2) / 2.0, 360.0);
    };

    struct Collision { int p1, p2; double d1, d2, sep, abs_d1, abs_d2, mid_pt; string asp_name; };
    vector<Collision> cols;

    auto get_aspects = [](int p_idx) {
        struct AspectDef { double angle; string name; int r_offset; };
        vector<AspectDef> aspects;
        aspects.push_back({0.0, "1st (Conjunction)", 0});
        aspects.push_back({180.0, "7th Aspect", 6});

        if (p_idx == 10) return aspects;

        if (p_idx == 3) {
            aspects.push_back({90.0, "4th Aspect", 3});
            aspects.push_back({210.0, "8th Aspect", 7});
        } else if (p_idx == 5 || p_idx == 8 || p_idx == 9) {
            aspects.push_back({120.0, "5th Aspect", 4});
            aspects.push_back({240.0, "9th Aspect", 8});
        } else if (p_idx == 7) {
            aspects.push_back({60.0, "3rd Aspect", 2});
            aspects.push_back({270.0, "10th Aspect", 9});
        }
        return aspects;
    };

    
	for (int i = 0; i <= IDX_VTX; i++) {
        double l1 = get_varga_lon(p1, i);
        int r1    = get_varga_rashi(p1, i);

        for (int j = 0; j <= IDX_VTX; j++) {
            double l2 = get_varga_lon(p2, j);
            int r2    = get_varga_rashi(p2, j);

            // Phase 1: P1 casting aspect (and 1st Conjunction) on P2
            if (run_p1_to_p2) {
                for (const auto& asp : get_aspects(i)) {
                    int expected_r2 = (r1 + asp.r_offset) % 12;
                    if (r2 != expected_r2) continue;

                    double target_l2 = fmod(l1 + asp.angle, 360.0);
                    double sep = std::abs(target_l2 - l2);
                    if (sep > 180.0) sep = 360.0 - sep;

                    if (sep <= 30.0) {
                        string a_name = asp.name;
                        if (a_name == "7th Aspect") a_name = "7th (Mutual) P1->P2";
                        else if (a_name != "1st (Conjunction)") a_name = "P1 " + a_name;

                        double collision_midpoint = get_midpoint(target_l2, l2);

                        bool duplicate = false;
                        for (const auto& existing : cols) {
                            if (existing.p1 == i && existing.p2 == j && existing.asp_name == a_name && std::abs(existing.mid_pt - collision_midpoint) < 0.1) {
                                duplicate = true;
                            }
                        }

                        if (!duplicate) {
                            cols.push_back({i, j, l1, l2, sep, l1, l2, collision_midpoint, a_name});
                        }
                    }
                }
            }

            // Phase 2: P2 casting aspect on P1 (includes 1st Conjunction when Phase 1 is skipped)
            if (run_p2_to_p1) {
                for (const auto& asp : get_aspects(j)) {
                    if (asp.angle == 0.0 && run_p1_to_p2) continue;

                    int expected_r1 = (r2 + asp.r_offset) % 12;
                    if (r1 != expected_r1) continue;

                    double target_l1 = fmod(l2 + asp.angle, 360.0);
                    double sep = std::abs(target_l1 - l1);
                    if (sep > 180.0) sep = 360.0 - sep;

                    if (sep <= 30.0) {
                        string a_name = asp.name;
                        if (a_name == "7th Aspect") a_name = "7th (Mutual) P2->P1";
                        else if (a_name != "1st (Conjunction)") a_name = "P2 " + a_name;

                        double collision_midpoint = get_midpoint(target_l1, l1);

                        bool duplicate = false;
                        for (const auto& existing : cols) {
                            if (existing.p1 == i && existing.p2 == j && existing.asp_name == a_name && std::abs(existing.mid_pt - collision_midpoint) < 0.1) {
                                duplicate = true;
                            }
                        }

                        if (!duplicate) {
                            cols.push_back({i, j, l1, l2, sep, l1, l2, collision_midpoint, a_name});
                        }
                    }
                }
            }
        }
    }
    sort(cols.begin(), cols.end(), [](const Collision& a, const Collision& b) {
        return a.sep < b.sep;
    });

    bool found = false;
    vector<Collision> tight_cols;

    auto get_p_name = [&](int idx, const JyotishaEngine& p) {
        if (idx == 10) return te ? string("వర్టెక్స్ (Vtx)") : string("Vertex");
        if (idx == 0)  return te ? string("లగ్నం") : string("Lagna");
        return te ? p.get_planet_name(idx) : string(p_names_full[idx]);
    };

    for (const auto& c : cols) {
        found = true;
        string name1 = get_p_name(c.p1, p1);
        string name2 = get_p_name(c.p2, p2);

        // Physical planets maintain 5° orb horizon, mathematical Vertex restricted to 3° orb
        if ((c.sep <= 5.0 && c.p1 != IDX_VTX && c.p2 != IDX_VTX) ||
            (c.sep <= 3.0 && (c.p1 == IDX_VTX || c.p2 == IDX_VTX))) {
            tight_cols.push_back(c);
        }

        if (html) {
            printf("<tr><td><b>%s</b></td><td><b>%s</b></td><td>%s</td><td>%s</td><td><b style='color:var(--accent);'>%s</b></td><td><b style='color:var(--term-text);'>%s</b></td><td><b style='color:#f1c40f;'>%s</b></td></tr>\n",
                   name1.c_str(), name2.c_str(), format_deg(c.abs_d1).c_str(), format_deg(c.abs_d2).c_str(), c.asp_name.c_str(), format_orb(c.sep).c_str(), format_deg(c.mid_pt).c_str());
        } else {
            printf("%-15s | %-15s | %-16s | %-16s | %-22s | %-12s | %-18s\n",
                   name1.c_str(), name2.c_str(), format_deg(c.abs_d1).c_str(), format_deg(c.abs_d2).c_str(), c.asp_name.c_str(), format_orb(c.sep).c_str(), format_deg(c.mid_pt).c_str());
        }
    }

    if (!found) {
        if (html) printf("<tr><td colspan='7' style='text-align:center; color:#888;'>%s</td></tr>\n", te ? "ఎటువంటి గ్రహ కలయికలు లేవు." : "No planetary overlays found.");
        else      printf("%s\n", te ? "ఎటువంటి గ్రహ కలయికలు లేవు." : "No planetary overlays found.");
    }
    if (html) printf("</table>\n");
    else      printf("-------------------------------------------------------------------------------------------------------------------------------------------------\n");

    // =========================================================================
    // STANDALONE TABLE: MULTI-PLANET RASHI MIDPOINTS (ALL P1 & P2 PLANETS)
    // =========================================================================
    struct RashiPlanet {
        string owner;
        string name;
        double in_rashi;
    };

    vector<RashiPlanet> rashi_buckets[12];

    auto add_chart_planets = [&](const JyotishaEngine& eng, const string& tag) {
        for (int idx = 0; idx <= 9; idx++) {
            double lon = get_varga_lon(eng, idx);
            int r      = get_varga_rashi(eng, idx);
            if (r < 0 || r >= 12) continue;
            double in_r = lon - (r * 30.0);
            if (in_r < 0.0 || in_r >= 30.0) in_r = fmod(lon + 360.0, 30.0);
            rashi_buckets[r].push_back({tag, get_p_name(idx, eng), in_r});
        }
    };

    add_chart_planets(p1, "P1");
    add_chart_planets(p2, "P2");

    static const char* r_names_en[12] = {
        "Mesha", "Vrishabha", "Mithuna", "Karka", "Simha", "Kanya",
        "Tula", "Vrishchika", "Dhanu", "Makara", "Kumbha", "Meena"
    };
    static const char* r_names_te[12] = {
        "మేషం", "వృషభం", "మిథునం", "కర్కాటకం", "సింహం", "కన్య",
        "తుల", "వృశ్చికం", "ధనుస్సు", "మకరం", "కుంభం", "మీనం"
    };

    if (html) {
        printf("<h3 style='color: var(--accent); margin-top: 25px; margin-bottom: 10px;'>%s (%s)</h3>",
               te ? "రాశివారీ బహుళ గ్రహ మధ్య బిందువులు (Rashi Multi-Planet Midpoints)"
                  : "Rashi Multi-Planet Midpoints (All P1 & P2 Planets per Rashi)",
               te ? v_tag_te.c_str() : v_tag_en.c_str());
        printf("<table class='data-table'><tr><th>%s</th><th>%s</th><th>%s</th><th>%s</th><th>%s</th><th>%s</th></tr>\n",
               te ? "రాశి" : "Rashi",
               te ? "సంఖ్య" : "Count",
               te ? "సగటు మధ్య బిందువు" : "Mean Midpoint",
               te ? "పరిధి కేంద్రం" : "Span Center",
               te ? "విస్తృతి" : "Spread",
               te ? "రాశిలోని గ్రహాలు" : "Planets in Rashi (Sorted by Degree)");
    } else {
        printf("\n=================================================================================================================================================\n");
        if (te) {
            printf("=== %s రాశివారీ బహుళ గ్రహ మధ్య బిందువులు (MULTI-PLANET MIDPOINTS) ===\n", v_tag_te.c_str());
        } else {
            printf("=== %s MULTI-PLANET MIDPOINTS (ALL P1 & P2 PLANETS PER RASHI) ===\n", v_tag_en.c_str());
        }
        printf("=================================================================================================================================================\n");
        printf("%-12s | %-3s | %-16s | %-16s | %-12s | %s\n",
               te ? "రాశి" : "Rashi",
               te ? "సం." : "Cnt",
               te ? "సగటు మధ్య బిందువు" : "Mean Midpoint",
               te ? "పరిధి కేంద్రం" : "Span Center",
               te ? "విస్తృతి" : "Spread",
               te ? "రాశిలోని గ్రహాలు" : "Planets in Rashi (Sorted by Degree)");
        printf("-------------------------------------------------------------------------------------------------------------------------------------------------\n");
    }

    bool any_rashi_mid = false;
    for (int r = 0; r < 12; r++) {
        auto& bucket = rashi_buckets[r];
        if (bucket.size() < 2) continue;
        any_rashi_mid = true;

        sort(bucket.begin(), bucket.end(), [](const RashiPlanet& a, const RashiPlanet& b) {
            return a.in_rashi < b.in_rashi;
        });

        double sum_deg = 0.0;
        for (const auto& e : bucket) sum_deg += e.in_rashi;

        double mean_in_rashi = sum_deg / static_cast<double>(bucket.size());
        double min_deg = bucket.front().in_rashi;
        double max_deg = bucket.back().in_rashi;
        double span_in_rashi = (min_deg + max_deg) / 2.0;
        double spread = max_deg - min_deg;

        double mean_abs = r * 30.0 + mean_in_rashi;
        double span_abs = r * 30.0 + span_in_rashi;

        string planet_list = "";
        for (size_t k = 0; k < bucket.size(); k++) {
            int pd = static_cast<int>(bucket[k].in_rashi);
            int pm = static_cast<int>(round((bucket[k].in_rashi - pd) * 60.0));
            if (pm >= 60) { pm -= 60; pd += 1; }
            char pbuf[128];
            snprintf(pbuf, sizeof(pbuf), "%s:%s(%02d°%02d')",
                     bucket[k].owner.c_str(), bucket[k].name.c_str(), pd, pm);
            planet_list += pbuf;
            if (k + 1 < bucket.size()) planet_list += ", ";
        }

        const char* r_label = te ? r_names_te[r] : r_names_en[r];

        if (html) {
            printf("<tr><td><b>%s</b></td><td>%zu</td><td><b style='color:#f1c40f;'>%s</b></td><td>%s</td><td>%s</td><td>%s</td></tr>\n",
                   r_label, bucket.size(),
                   format_deg(mean_abs).c_str(),
                   format_deg(span_abs).c_str(),
                   format_orb(spread).c_str(),
                   planet_list.c_str());
        } else {
            printf("%-12s | %-3zu | %-16s | %-16s | %-12s | %s\n",
                   r_label, bucket.size(),
                   format_deg(mean_abs).c_str(),
                   format_deg(span_abs).c_str(),
                   format_orb(spread).c_str(),
                   planet_list.c_str());
        }
    }

    if (!any_rashi_mid) {
        if (html) printf("<tr><td colspan='6' style='text-align:center; color:#888;'>%s</td></tr>\n",
                         te ? "ఏ రాశిలోనూ 2 లేదా అంతకంటే ఎక్కువ గ్రహాలు లేవు." : "No Rashi contains 2 or more planets.");
        else      printf("%s\n", te ? "ఏ రాశిలోనూ 2 లేదా అంతకంటే ఎక్కువ గ్రహాలు లేవు." : "No Rashi contains 2 or more planets.");
    }

    if (html) printf("</table>\n");
    else      printf("-------------------------------------------------------------------------------------------------------------------------------------------------\n");

    if (!has_timeframe) return;

    if (html) {
        printf("<h3 style='color: var(--accent); margin-top: 35px; margin-bottom: 5px;'>%s (%s)</h3>",
               te ? "ఉమ్మడి కర్మ ప్రేరేపణలు (Mutual Destiny Triggers)" : "MUTUAL DESTINY TRIGGERS (Composite Synastry Activation)",
               is_d9 ? (te ? "రాశి తుల్య నవాంశ" : "Rasi-Tulya-Navamsha: D1 Transits on D9 Points")
                     : (te ? "D1 రాశి" : "D1 Rasi"));
        printf("<p style='color: #888; font-size: 14px; margin-top: 0; margin-bottom: 15px;'>%s</p>",
               te ? "క్రింది తేదీలలో గోచార గ్రహాలు మీ ఇద్దరి ఉమ్మడి కర్మ బిందువులను కచ్చితంగా తాకుతాయి, ఇది ఇద్దరి జీవితాల్లో ఏకకాలంలో బలమైన సంఘటనలను ప్రేరేపిస్తుంది."
                  : "When heavy slow-moving D1 transits cross the exact focal points of your tightest overlays (< 5° orb), they trigger unavoidable fated events for BOTH individuals simultaneously.");
    } else {
        printf("\n============================================================================================================================\n");
        printf("=== %s (%s) ===\n",
               te ? "ఉమ్మడి కర్మ ప్రేరేపణలు (MUTUAL DESTINY TRIGGERS)" : "MUTUAL DESTINY TRIGGERS (COMPOSITE SYNASTRY ACTIVATION)",
               is_d9 ? "RASI-TULYA-NAVAMSHA: D1 TRANSITS ON D9 POINTS" : "D1 RASI");
        printf("============================================================================================================================\n");
        printf("When heavy slow-moving D1 transits cross the exact focal points of your tightest %s overlays (< 5° orb),\n", is_d9 ? "D9" : "D1");
        printf("they trigger unavoidable fated events for BOTH individuals simultaneously.\n");
        printf("----------------------------------------------------------------------------------------------------------------------------\n");
    }

    if (tight_cols.empty()) {
        if (html) printf("<div style='padding: 15px; background: #2a2a35; border-radius: 6px; color: #aaa;'>No profound karmic tethers (tight overlays) found to trigger.</div>\n");
        else      printf("No profound karmic tethers (tight overlays) found to trigger.\n");
        return;
    }

    double start_jd, end_jd;
    if (e_year > 0) {
        start_jd = swe_julday(s_year, (s_month > 0 ? s_month : 1), (s_day > 0 ? s_day : 1), 0.0 - p1.location.tz_offset, SE_GREG_CAL);
        end_jd   = swe_julday(e_year + 1, 1, 1, 0.0 - p1.location.tz_offset, SE_GREG_CAL);
    } else if (s_month > 0) {
        start_jd = swe_julday(s_year, s_month, (s_day > 0 ? s_day : 1), 0.0 - p1.location.tz_offset, SE_GREG_CAL);
        int next_m = (s_month == 12) ? 1 : s_month + 1;
        int next_y = (s_month == 12) ? s_year + 1 : s_year;
        end_jd   = swe_julday(next_y, next_m, 1, 0.0 - p1.location.tz_offset, SE_GREG_CAL);
    } else {
        start_jd = swe_julday(s_year, 1, 1, 0.0 - p1.location.tz_offset, SE_GREG_CAL);
        end_jd   = swe_julday(s_year + 1, 1, 1, 0.0 - p1.location.tz_offset, SE_GREG_CAL);
    }

    auto get_t_lon = [&](int p_idx, double jd) {
        double xx[6]; char serr[256];
        int planets[] = {SE_SUN, SE_MOON, SE_MARS, SE_MERCURY, SE_JUPITER, SE_VENUS, SE_SATURN, p1.node_calc_type, p1.node_calc_type};
        int se_p = planets[p_idx - 1];
        swe_calc_ut(jd, se_p, p1.iflag, xx, serr);
        if (p_idx == 9) return fmod(xx[0] + 180.0, 360.0);
        return xx[0];
    };

    auto get_dist = [](double l1, double l2) {
        double d = std::abs(l1 - l2);
        if (d > 180.0) d = 360.0 - d;
        return d;
    };

    struct MutualHit { double e_peak; int t_planet; Collision c; double target_lon; };
    vector<MutualHit> mutual_hits;

    int sweep_planets[] = {3, 5, 7, 8, 9}; // Mars, Jupiter, Saturn, Rahu, Ketu
    for (int t_p : sweep_planets) {
        double step = (t_p == 3) ? 0.5 : 1.0;
        for (const auto& c : tight_cols) {

            vector<double> trigger_points;
            if (c.asp_name == "1st (Conjunction)") {
                trigger_points.push_back(c.mid_pt);
            } else if (dir_mode == 1) {
                trigger_points.push_back(c.abs_d2); // P1 -> P2: activates receiving P2 point
            } else if (dir_mode == 2) {
                trigger_points.push_back(c.abs_d1); // P2 -> P1: activates receiving P1 point
            } else {
                trigger_points.push_back(c.abs_d1); // Bidirectional: activates P1 anchor
                trigger_points.push_back(c.abs_d2); // Bidirectional: activates P2 anchor
            }

            for (double target_lon : trigger_points) {
                for (double jd = start_jd; jd <= end_jd; jd += step) {
                    double t_lon = get_t_lon(t_p, jd);
                    if (get_dist(t_lon, target_lon) <= 2.0) {

                        double cur = jd;
                        double step_ref = 1.0 / 24.0;
                        while (get_dist(get_t_lon(t_p, cur), target_lon) <= 2.0 && jd - cur < 30.0) cur -= step_ref;
                        double e_in = cur + step_ref;

                        cur = jd;
                        while (get_dist(get_t_lon(t_p, cur), target_lon) <= 2.0 && cur - jd < 30.0) cur += step_ref;
                        double e_out = cur - step_ref;

                        double e_peak = e_in; double min_d = 999.0;
                        for (double d = e_in; d <= e_out; d += step_ref) {
                            double dist = get_dist(get_t_lon(t_p, d), target_lon);
                            if (dist < min_d) { min_d = dist; e_peak = d; }
                        }

                        if (e_peak >= start_jd && e_peak <= end_jd) {
                            mutual_hits.push_back({e_peak, t_p, c, target_lon});
                        }
                        jd = e_out + step;
                    }
                }
            }
        }
    }

    vector<MutualHit> filtered_hits;
    for (const auto& h : mutual_hits) {
        bool dup = false;
        for (const auto& fh : filtered_hits) {
            if (h.t_planet == fh.t_planet && h.c.p1 == fh.c.p1 && h.c.p2 == fh.c.p2 && std::abs(h.e_peak - fh.e_peak) < 5.0) {
                dup = true; break;
            }
        }
        if (!dup) filtered_hits.push_back(h);
    }

    sort(filtered_hits.begin(), filtered_hits.end(), [](const MutualHit& a, const MutualHit& b) { return a.e_peak < b.e_peak; });

    if (html) {
        printf("<table class='data-table'><tr><th>%s</th><th>%s</th><th>%s</th><th>%s</th><th>%s</th></tr>\n",
               te ? "ఖచ్చితమైన తేదీ" : "Peak Date", te ? "గోచార గ్రహం" : "Transit Planet",
               te ? "బంధం (Overlay)" : "Activates Overlay", te ? "మధ్య బిందువు" : "Target Midpoint",
               te ? "కర్మ ప్రభావం" : "Archetypal Effect");
    } else {
        printf("%-12s | %-12s | %-36s | %-15s | %-45s\n", "Peak Date", "Transit", "Activates Overlay", "Target Midpoint", "Archetypal Effect");
        printf("----------------------------------------------------------------------------------------------------------------------------\n");
    }

    for (const auto& hit : filtered_hits) {
        string t_name = p1.get_planet_name(hit.t_planet);

        string p1_n = get_p_name(hit.c.p1, p1);
        string p2_n = get_p_name(hit.c.p2, p2);

        string clean_asp = hit.c.asp_name;
        size_t pos = clean_asp.find(" (");
        if (pos != string::npos) clean_asp = clean_asp.substr(0, pos);

        string overlay = "P1 " + p1_n + " + P2 " + p2_n + " [" + clean_asp + "]";
        string mid_str = format_deg(hit.target_lon);

        string effect_en, effect_te, color;
        if (hit.t_planet == 5)      { effect_en = "Mutual Expansion, Blessing & Growth";    effect_te = "పరస్పర వృద్ధి, వివాహం లేదా శుభకార్యం";      color = "#2ecc71"; }
        else if (hit.t_planet == 7) { effect_en = "Heavy Reality Check & Deep Commitment";  effect_te = "కర్మ పరిపక్వత, వాస్తవికత & బలమైన స్థిరత్వం"; color = "#3498db"; }
        else if (hit.t_planet == 8) { effect_en = "Sudden Fated Shift & Mutual Obsession";  effect_te = "ఆకస్మిక విధి మలుపు & తీవ్రమైన ఆకర్షణ/మార్పు"; color = "#9b59b6"; }
        else if (hit.t_planet == 9) { effect_en = "Spiritual Detachment & Letting Go";      effect_te = "ఆధ్యాత్మిక విరక్తి, దూరమవ్వడం లేదా కర్మ విముక్తి"; color = "#95a5a6"; }
        else if (hit.t_planet == 3) { effect_en = "Intense Friction & Passion Trigger";     effect_te = "తీవ్రమైన ఘర్షణ, ఉద్వేగం & తక్షణ ప్రేరేపణ";    color = "#e74c3c"; }

        int y, m, d; double jut;
        swe_revjul(hit.e_peak + (p1.location.tz_offset / 24.0), SE_GREG_CAL, &y, &m, &d, &jut);
        char date_buf[32]; snprintf(date_buf, sizeof(date_buf), "%02d/%02d/%04d", d, m, y);
        string date_str = string(date_buf);

        if (html) {
            printf("<tr><td><b>%s</b></td><td><b style='color:%s;'>%s</b></td><td>%s</td><td>%s</td><td>%s</td></tr>\n",
                   date_str.c_str(), color.c_str(), t_name.c_str(), overlay.c_str(), mid_str.c_str(), te ? effect_te.c_str() : effect_en.c_str());
        } else {
            printf("%-12s | %-12s | %-36s | %-15s | %-45s\n",
                   date_str.c_str(), t_name.c_str(), overlay.c_str(), mid_str.c_str(), te ? effect_te.c_str() : effect_en.c_str());
        }
    }

    if (filtered_hits.empty()) {
        if (html) printf("<tr><td colspan='5' style='text-align:center; color:#888;'>%s</td></tr>\n", te ? "ఈ సమయంలో రెండు జాతకాలను సమకాలీకరించే (కలిపే) ఖచ్చితమైన కాస్మిక్ ఈవెంట్స్ ఏవీ లేవు." : "No major mutual destiny triggers found in this timeframe.");
        else      printf("%s\n", te ? "ఈ సమయంలో రెండు జాతకాలను సమకాలీకరించే (కలిపే) ఖచ్చితమైన కాస్మిక్ ఈవెంట్స్ ఏవీ లేవు." : "No major mutual destiny triggers found in this timeframe.");
    }

    if (html) printf("</table>\n");
    else      printf("----------------------------------------------------------------------------------------------------------------------------\n");
}

void calculate_synastry(const JyotishaEngine& p1, const JyotishaEngine& p2, string g1 = "", string g2 = "") {
    bool te = p1.telugu_mode; 
    bool html = p1.html_mode;
    if (!p1.av_calculated) const_cast<JyotishaEngine&>(p1).calculate_ashtakavarga(true);
    if (!p2.av_calculated) const_cast<JyotishaEngine&>(p2).calculate_ashtakavarga(true);

    if (html) {
        printf("<h2 style='margin-top: 20px; color: var(--accent); border-bottom: 1px solid var(--border); padding-bottom: 5px;'>%s</h2>", te ? "వధూవరుల జాతక పొంతన & దోష పరిహార నివేదిక" : "ULTIMATE SOULMATE & DOSHA RECTIFICATION AUDIT");
    } else {
        if (te) {
            printf("\n=================================================================\n");
            printf("=== V8.7 వధూవరుల జాతక పొంతన & దోష పరిహార నివేదిక ===\n");
            printf("=================================================================\n");
        } else {
            printf("\n=================================================================\n");
            printf("=== V8.7 ULTIMATE SOULMATE & DOSHA RECTIFICATION AUDIT ===\n");
            printf("=================================================================\n");
        }
    }

    auto get_house = [](int p_rashi, int asc_rashi) { return (p_rashi - asc_rashi + 12) % 12 + 1; };
    auto is_kd_house = [](int h) { return h==1||h==2||h==4||h==7||h==8||h==12; };
    auto get_nodal_dosha = [&](int ra_rashi, int asc_rashi) {
        int h_ra = get_house(ra_rashi, asc_rashi);
        int h_ke = get_house((ra_rashi + 6) % 12, asc_rashi);
        return (h_ra==1||h_ra==2||h_ra==7||h_ra==8 || h_ke==1||h_ke==2||h_ke==7||h_ke==8);
    };
    
    // --- Bulletproof C++ Orbital Normalization ---
    auto check_dist = [](double l1, double l2, double orb) { 
        double norm = fmod(fmod(l1 - l2, 360.0) + 360.0, 360.0);
        double short_d = (norm > 180.0) ? 360.0 - norm : norm;
        return (short_d <= orb) || (std::abs(180.0 - norm) <= orb);
    };

    auto get_midpoint = [](double l1, double l2) {
        double diff = std::abs(l1 - l2);
        if (diff > 180.0) {
            return fmod((l1 + l2 + 360.0) / 2.0, 360.0);
        }
        return fmod((l1 + l2) / 2.0, 360.0);
    };

    auto print_row = [&](int pts, string cat_en, string cat_te, string desc_en, string desc_te) {
        if (html) {
            string color = pts > 0 ? "#2ecc71" : (pts < 0 ? "#e74c3c" : "#888");
            if (pts >= 6) color = "#f1c40f"; 
            printf("<tr><td><b style='color:%s;'>%+d pts</b></td><td><b>%s</b></td><td>%s</td></tr>\n", color.c_str(), pts, te?cat_te.c_str():cat_en.c_str(), te?desc_te.c_str():desc_en.c_str());
        } else {
            printf("  %+d pts | %-15s : %s\n", pts, te?cat_te.c_str():cat_en.c_str(), te?desc_te.c_str():desc_en.c_str());
        }
    };

    auto print_cat_header = [&](string title_en, string title_te) {
        if (html) {
            printf("<h3 style='color: var(--accent); margin-top: 25px; margin-bottom: 10px;'>%s</h3>", te?title_te.c_str():title_en.c_str());
            printf("<table class='data-table'><tr><th style='width:90px;'>Points</th><th>Category</th><th>Synthesis</th></tr>\n");
        } else {
            printf("\n[%s]\n", te?title_te.c_str():title_en.c_str());
        }
    };
    auto print_cat_footer = [&]() { if (html) printf("</table>\n"); };

    int gana_arr[27] = {0,1,2,1,0,1,0,0,2,2,1,1,0,2,0,2,0,2,2,1,1,0,2,2,1,1,0}; 
    int yoni_arr[27] = {1,2,3,4,4,5,6,7,6,8,8,9,10,11,10,11,12,12,5,13,14,13,15,1,15,9,2}; 
    int nadi_arr[27] = {0,1,2,2,1,0,0,1,2,2,1,0,0,1,2,2,1,0,0,1,2,2,1,0,0,1,2};
    int varna_arr[12] = {1, 2, 3, 0, 1, 2, 3, 0, 1, 2, 3, 0}; 
    int vashya_arr[12] = {1, 1, 0, 2, 3, 0, 0, 4, 1, 2, 0, 2}; 
    int vedha_map[27] = {17, 16, 15, 14, 13, 21, 20, 19, 18, 26, 25, 24, 23, 4, 3, 2, 1, 0, 8, 7, 6, 5, -1, 12, 11, 10, 9};
    int rajju_arr[27] = {0,1,2,3,4, 3,2,1,0, 0,1,2,3,4, 3,2,1,0, 0,1,2,3,4, 3,2,1,0};

    int p1_asc = p1.planet_rashis[0], p1_su = p1.planet_rashis[1], p1_mo = p1.planet_rashis[2];
    int p1_ma = p1.planet_rashis[3], p1_ju = p1.planet_rashis[5], p1_ve = p1.planet_rashis[6];
    int p1_sa = p1.planet_rashis[7], p1_ra = p1.planet_rashis[8], p1_ke = p1.planet_rashis[9];
    int p1_7L = 1, p1_5L = 1, p1_9L = 1; 
    for(int p=1; p<=7; p++) {
        if(string(rashi_lords[(p1_asc+6)%12]) == p_names_full[p]) p1_7L = p;
        if(string(rashi_lords[(p1_asc+4)%12]) == p_names_full[p]) p1_5L = p;
        if(string(rashi_lords[(p1_asc+8)%12]) == p_names_full[p]) p1_9L = p;
    }
    int p1_ul = p1.get_arudha(12), p1_a7 = p1.get_arudha(7);
    int p1_d9_asc = p1.get_varga(9, p1.planet_lons[0]);
    int p1_d9_ve = p1.get_varga(9, p1.planet_lons[6]);
    int p1_d30_7L = p1.get_varga(30, p1.planet_lons[p1_7L]);
    int p1_d60_7L = p1.get_varga(60, p1.planet_lons[p1_7L]);
    double p1_bb = get_midpoint(p1.planet_lons[8], p1.planet_lons[2]);

    int p2_asc = p2.planet_rashis[0], p2_su = p2.planet_rashis[1], p2_mo = p2.planet_rashis[2];
    int p2_ma = p2.planet_rashis[3], p2_ju = p2.planet_rashis[5], p2_ve = p2.planet_rashis[6];
    int p2_sa = p2.planet_rashis[7], p2_ra = p2.planet_rashis[8], p2_ke = p2.planet_rashis[9];
    int p2_7L = 1, p2_5L = 1, p2_9L = 1; 
    for(int p=1; p<=7; p++) {
        if(string(rashi_lords[(p2_asc+6)%12]) == p_names_full[p]) p2_7L = p;
        if(string(rashi_lords[(p2_asc+4)%12]) == p_names_full[p]) p2_5L = p;
        if(string(rashi_lords[(p2_asc+8)%12]) == p_names_full[p]) p2_9L = p;
    }
    int p2_ul = p2.get_arudha(12), p2_a7 = p2.get_arudha(7);
    int p2_d9_asc = p2.get_varga(9, p2.planet_lons[0]);
    int p2_d9_ve = p2.get_varga(9, p2.planet_lons[6]);
    int p2_d30_7L = p2.get_varga(30, p2.planet_lons[p2_7L]);
    int p2_d60_7L = p2.get_varga(60, p2.planet_lons[p2_7L]);
    double p2_bb = get_midpoint(p2.planet_lons[8], p2.planet_lons[2]);

    int total_score = 0;

    int nak_1 = (int)(p1.moon_lon / (360.0 / 27.0)); 
    int nak_2 = (int)(p2.moon_lon / (360.0 / 27.0));

    // --- GENDER EVALUATION LOGIC FOR DIRECTIONAL KUTAS ---
    bool is_p1_male = (strcasecmp(g1.c_str(), "m") == 0 || strcasecmp(g1.c_str(), "male") == 0);
    bool is_p1_female = (strcasecmp(g1.c_str(), "f") == 0 || strcasecmp(g1.c_str(), "female") == 0);
    bool is_p2_male = (strcasecmp(g2.c_str(), "m") == 0 || strcasecmp(g2.c_str(), "male") == 0);
    bool is_p2_female = (strcasecmp(g2.c_str(), "f") == 0 || strcasecmp(g2.c_str(), "female") == 0);
    
    bool gender_known = ((is_p1_male || is_p1_female) && (is_p2_male || is_p2_female));
    int groom_mo = -1, bride_mo = -1;
    int groom_nak = -1, bride_nak = -1;
    
    if (gender_known) {
        if (is_p1_male && is_p2_female) { groom_mo = p1_mo; bride_mo = p2_mo; groom_nak = nak_1; bride_nak = nak_2; }
        else if (is_p1_female && is_p2_male) { groom_mo = p2_mo; bride_mo = p1_mo; groom_nak = nak_2; bride_nak = nak_1; }
    }

    if (html) {
        printf("<h3 style='color: var(--accent); margin-top: 25px; margin-bottom: 10px;'>%s</h3>", te?"జన్మ రాశి & నక్షత్ర వివరాలు":"Luminal Anchors");
        printf("<table class='data-table'><tr><th>%s</th><th>%s</th><th>%s</th></tr>\n", te?"వ్యక్తి":"Person", te?"చంద్రుని డిగ్రీ & రాశి":"Moon Degree & Sign", te?"నక్షత్రం (పాదం)":"Nakshatra (Pada)");
        
        string tag1 = "Person 1"; if (is_p1_male) tag1 += " (Male)"; else if (is_p1_female) tag1 += " (Female)";
        string tag2 = "Person 2"; if (is_p2_male) tag2 += " (Male)"; else if (is_p2_female) tag2 += " (Female)";

        printf("<tr><td><b>%s</b></td><td>%02d° %s</td><td>%s (%d)</td></tr>\n", tag1.c_str(), (int)fmod(p1.moon_lon, 30.0), te?te_rashi_names[p1_mo]:rashi_names[p1_mo], te?te_nak_names[nak_1]:nak_names[nak_1], nak_1 + 1);
        printf("<tr><td><b>%s</b></td><td>%02d° %s</td><td>%s (%d)</td></tr>\n", tag2.c_str(), (int)fmod(p2.moon_lon, 30.0), te?te_rashi_names[p2_mo]:rashi_names[p2_mo], te?te_nak_names[nak_2]:nak_names[nak_2], nak_2 + 1);
        printf("</table>\n");
    } else {
        string tag1 = "Person 1"; if (is_p1_male) tag1 += " (M)"; else if (is_p1_female) tag1 += " (F)";
        string tag2 = "Person 2"; if (is_p2_male) tag2 += " (M)"; else if (is_p2_female) tag2 += " (F)";

        if (te) {
            printf("[జన్మ రాశి & నక్షత్ర వివరాలు]\n");
            printf("%s చంద్రుడు: %02d° %s | నక్షత్రం: %s (%d)\n", tag1.c_str(), (int)fmod(p1.moon_lon, 30.0), te_rashi_names[p1_mo], te_nak_names[nak_1], nak_1 + 1);
            printf("%s చంద్రుడు: %02d° %s | నక్షత్రం: %s (%d)\n", tag2.c_str(), (int)fmod(p2.moon_lon, 30.0), te_rashi_names[p2_mo], te_nak_names[nak_2], nak_2 + 1);
        } else {
            printf("[LUMINAL ANCHORS]\n");
            printf("%s Moon: %02d° %s | Nakshatra: %s (%d)\n", tag1.c_str(), (int)fmod(p1.moon_lon, 30.0), rashi_names[p1_mo], nak_names[nak_1], nak_1 + 1);
            printf("%s Moon: %02d° %s | Nakshatra: %s (%d)\n", tag2.c_str(), (int)fmod(p2.moon_lon, 30.0), rashi_names[p2_mo], nak_names[nak_2], nak_2 + 1);
        }
    }

    // 1. ATTRACTION & CHEMISTRY
    print_cat_header("1. ATTRACTION & CHEMISTRY - Romance & Magnetism (29 pts)", "1. ఆకర్షణ & అనుబంధం - శృంగారం & ఆకర్షణ శక్తి (29 pts)");
    int s_vema = 0, s_sumo = 0, s_vemo = 0, s_yoni = 0, s_varna = 0, s_vashya = 0;

    bool v1_m2 = (get_house(p1_ve, p2_ma)==1 || get_house(p1_ve, p2_ma)==7);
    bool m1_v2 = (get_house(p1_ma, p2_ve)==1 || get_house(p1_ma, p2_ve)==7);
    if (v1_m2 && m1_v2) { s_vema = 8; print_row(8, "Venus-Mars", "శుక్ర-కుజ బంధం", "DOUBLE LOCK (Mutual cross-conjunction/opposition)", "డబుల్ లాక్ (పరస్పర ఆకర్షణ/దృష్టి)"); }
    else if (v1_m2 || m1_v2) { s_vema = 6; print_row(6, "Venus-Mars", "శుక్ర-కుజ బంధం", "MAGNETIC (Conjunction/Opposition creates undeniable spark)", "ఆకర్షణీయం (అయస్కాంత శక్తి)"); }
    else { s_vema = 2; print_row(2, "Venus-Mars", "శుక్ర-కుజ బంధం", "AVERAGE (Standard physical chemistry)", "సాధారణం (సాధారణ శారీరక ఆకర్షణ)"); }

    bool su1_mo2 = (get_house(p1_su, p2_mo)==1 || get_house(p1_su, p2_mo)==5 || get_house(p1_su, p2_mo)==9 || get_house(p1_su, p2_mo)==7);
    bool su2_mo1 = (get_house(p2_su, p1_mo)==1 || get_house(p2_su, p1_mo)==5 || get_house(p2_su, p1_mo)==9 || get_house(p2_su, p1_mo)==7);
    if (su1_mo2 && su2_mo1) { s_sumo = 8; print_row(8, "Sun-Moon", "సూర్య-చంద్ర బంధం", "DOUBLE LOCK (Mutual ego-emotion mirroring)", "డబుల్ లాక్ (పరస్పర అహం-భావోద్వేగాల అవగాహన)"); }
    else if (su1_mo2 || su2_mo1) { s_sumo = 6; print_row(6, "Sun-Moon", "సూర్య-చంద్ర బంధం", "HARMONY (Sun illuminates partner's Moon)", "సామరస్యం (సూర్యుడు భాగస్వామి చంద్రుడిని ప్రకాశవంతం చేస్తాడు)"); }
    else { s_sumo = 2; print_row(2, "Sun-Moon", "సూర్య-చంద్ర బంధం", "AVERAGE (Standard luminary interaction)", "సాధారణం"); }

    bool v1_mo2 = (get_house(p1_ve, p2_mo)==1 || get_house(p1_ve, p2_mo)==5 || get_house(p1_ve, p2_mo)==9);
    bool v2_mo1 = (get_house(p2_ve, p1_mo)==1 || get_house(p2_ve, p1_mo)==5 || get_house(p2_ve, p1_mo)==9);
    if (v1_mo2 || v2_mo1) { s_vemo = 5; print_row(5, "Venus-Moon", "శుక్ర-చంద్ర బంధం", "SWEETNESS (Deep affection and emotional bonding)", "మధురానుభూతి (లోతైన ఆప్యాయత, భావోద్వేగ బంధం)"); }
    else { s_vemo = 2; print_row(2, "Venus-Moon", "శుక్ర-చంద్ర బంధం", "NEUTRAL (Affection requires conscious effort)", "తటస్థం"); }

    if (yoni_arr[nak_1] == yoni_arr[nak_2]) { s_yoni = 4; print_row(4, "Yoni Kuta", "యోని కూటమి", "IDENTICAL (Perfect instinctual/sexual rhythm)", "ఏక యోని (పరిపూర్ణ శారీరక అనుకూలత)"); }
    else { s_yoni = 2; print_row(2, "Yoni Kuta", "యోని కూటమి", "ACCEPTABLE (Different animal symbols)", "ఆమోదయోగ్యం"); }

    if (gender_known && groom_mo != -1) {
        if (varna_arr[groom_mo] <= varna_arr[bride_mo]) { s_varna = 2; print_row(2, "Varna Kuta", "వర్ణ కూటమి", "COMPATIBLE (Groom's spiritual duty aligns/leads)", "అనుకూలం (వరుడి ఆధ్యాత్మిక స్థాయి సరిపోతుంది)"); }
        else { s_varna = 1; print_row(1, "Varna Kuta", "వర్ణ కూటమి", "FRICTION (Bride's spiritual Varna is higher)", "స్వల్ప ఘర్షణ (వధువు ఆధ్యాత్మిక స్థాయి ఎక్కువ)"); }
    } else {
        if (varna_arr[p1_mo] <= varna_arr[p2_mo]) { s_varna = 2; print_row(2, "Varna Kuta", "వర్ణ కూటమి", "COMPATIBLE (Spiritual ego aligns)", "అనుకూలం (ఆధ్యాత్మిక అహంకారం సమతుల్యం)"); }
        else { s_varna = 1; print_row(1, "Varna Kuta", "వర్ణ కూటమి", "FRICTION (Minor spiritual ego conflict)", "స్వల్ప ఘర్షణ (ఆధ్యాత్మిక అహంకార వివాదం)"); }
    }

    if (vashya_arr[p1_mo] == vashya_arr[p2_mo]) { s_vashya = 2; print_row(2, "Vashya Kuta", "వశ్య కూటమి", "EQUAL (Neither dominates the other)", "సమానం (ఎవరు ఎవరిపైనా ఆధిపత్యం చెలాయించరు)"); }
    else { s_vashya = 1; print_row(1, "Vashya Kuta", "వశ్య కూటమి", "UNBALANCED (One sign naturally controls the other)", "అసమతుల్యం (ఒకరు సహజంగా మరొకరిని నియంత్రిస్తారు)"); }
    
    total_score += (s_vema + s_sumo + s_vemo + s_yoni + s_varna + s_vashya);
    print_cat_footer();

    // 2. PSYCHOLOGICAL HARMONY & SAV RESONANCE
    print_cat_header("2. PSYCHOLOGICAL HARMONY - Mind & Comfort (33 pts)", "2. మానసిక సామరస్యం - మనస్సు & సౌఖ్యం (33 pts)");
    int s_bha = 0, s_nadi = 0, s_gana = 0, s_tara = 0, s_vedha = 0, s_maitri = 0, s_sav = 0;

    int mo_mo = get_house(p2_mo, p1_mo); 
    if (mo_mo==6||mo_mo==8||mo_mo==2||mo_mo==12) { s_bha = 0; print_row(0, "Bhakoot (Sign)", "భకూట దోషం", "DOSHA (6/8 or 2/12 creates deep friction)", "దోషం (6/8 లేదా 2/12 స్థానాలు తీవ్ర ఘర్షణను సృష్టిస్తాయి)"); }
    else { s_bha = 6; print_row(6, "Bhakoot (Sign)", "భకూట స్థానం", "AUSPICIOUS (Emotional safety and flow)", "శుభకరం (భావోద్వేగ రక్షణ మరియు ప్రశాంతత)"); }

    if (nadi_arr[nak_1] == nadi_arr[nak_2]) { s_nadi = 2; print_row(2, "Nadi (Pulse)", "నాడి కూటమి", "SAME NADI (Traditional Dosha, implies identical soul frequency)", "ఏక నాడి దోషం (ఒకే రకమైన నాడీ వ్యవస్థ)"); }
    else { s_nadi = 6; print_row(6, "Nadi (Pulse)", "నాడి కూటమి", "EXCELLENT (Complementary nervous systems)", "అత్యుత్తమం (పరస్పర అనుకూలమైన నాడీ వ్యవస్థలు)"); }

    if (gana_arr[nak_1] == gana_arr[nak_2]) { s_gana = 5; print_row(5, "Gana Kuta", "గణ కూటమి", "HARMONIOUS (Same temperament category)", "అనుకూలం (ఒకే రకమైన స్వభావం)"); }
    else { s_gana = 1; print_row(1, "Gana Kuta", "గణ కూటమి", "CLASH (Different temperaments)", "విభేదం (భిన్నమైన స్వభావాలు)"); }

    if (gender_known && groom_nak != -1) {
        int t_b2g = (groom_nak - bride_nak + 27) % 9;
        int t_g2b = (bride_nak - groom_nak + 27) % 9;
        bool b2g_ok = (t_b2g==1||t_b2g==3||t_b2g==5||t_b2g==7||t_b2g==8);
        bool g2b_ok = (t_g2b==1||t_g2b==3||t_g2b==5||t_g2b==7||t_g2b==8);
        
        if (b2g_ok && g2b_ok) { s_tara = 3; print_row(3, "Tara Kuta", "తారా బలం", "EXCELLENT (Mutual directional luck)", "అత్యుత్తమం (పరస్పర తారాబలం అనుకూలం)"); }
        else if (b2g_ok || g2b_ok) { s_tara = 1; print_row(1, "Tara Kuta", "తారా బలం", "AVERAGE (One-sided luck/obstacles)", "సాధారణం (ఏకపక్ష తారాబలం)"); }
        else { s_tara = 0; print_row(0, "Tara Kuta", "తారా బలం", "CHALLENGING (Vipat/Vadha for both)", "ప్రతికూలం (ఇద్దరికీ విపత్/వధ తారలు)"); }
    } else {
        int tara_dist = (nak_2 - nak_1 + 27) % 9;
        if (tara_dist==1||tara_dist==3||tara_dist==5||tara_dist==7||tara_dist==8) { 
            s_tara = 3; print_row(3, "Tara Kuta", "తారా బలం", "AUSPICIOUS (Sampat/Kshema/Sadhaka/Mitra)", "శుభకరం (సంపత్/క్షేమ/సాధక/మిత్ర)"); 
        } else if (tara_dist==4) { 
            s_tara = 1; print_row(1, "Tara Kuta", "తారా బలం", "PRATYAK (Obstacles / Karmic debt-clearing love)", "ప్రత్యక్ తార (కర్మ సంబంధిత అడ్డంకులు)"); 
        } else { 
            s_tara = 0; print_row(0, "Tara Kuta", "తారా బలం", "CHALLENGING (Vipat / Vadha / Janma)", "ప్రతికూలం (విపత్/వధ/జన్మ తారలు)"); 
        }
    }

    bool vedha_hit = false;
    int mals[] = {1, 3, 7, 8, 9}; 
    for (int m : mals) {
        if ((int)(p2.planet_lons[m] / (360.0/27.0)) == vedha_map[nak_1]) vedha_hit = true;
        if ((int)(p1.planet_lons[m] / (360.0/27.0)) == vedha_map[nak_2]) vedha_hit = true;
    }
    if (vedha_hit) { s_vedha = 0; print_row(0, "SBC Vedha", "వేధ దోషం", "AFFLICTED (Malefics cast Vedha on Moon Nakshatra)", "బాధాకరం (పాప గ్రహాలచే వేధ)"); }
    else { s_vedha = 2; print_row(2, "SBC Vedha", "వేధ దోషం", "CLEAR (No Malefic Vedha on Moon)", "సురక్షితం (చంద్రునిపై ఎలాంటి వేధ లేదు)"); }

    int m_lord1=1, m_lord2=1;
    for(int p=1; p<=7; p++) { if(string(rashi_lords[p1_mo])==p_names_full[p]) m_lord1=p; if(string(rashi_lords[p2_mo])==p_names_full[p]) m_lord2=p; }
    int maitri_grid[8][8] = { {0,0,0,0,0,0,0,0}, {0,2,2,2,1,2,0,0}, {0,2,2,1,2,1,1,1}, {0,2,2,2,0,2,1,1}, {0,2,0,1,2,1,2,1}, {0,2,2,2,0,2,0,1}, {0,0,0,1,2,1,2,2}, {0,0,0,0,2,1,2,2} };
    int m1 = maitri_grid[m_lord1][m_lord2], m2 = maitri_grid[m_lord2][m_lord1];
    if(m1==2&&m2==2) { s_maitri=5; print_row(5, "Graha Maitri", "గ్రహ మైత్రి", "EXCELLENT (Mutual planetary friends)", "అత్యుత్తమం (పరస్పర గ్రహ మిత్రులు)"); }
    else if((m1==2&&m2==1)||(m1==1&&m2==2)) { s_maitri=4; print_row(4, "Graha Maitri", "గ్రహ మైత్రి", "GOOD (Friend / Neutral)", "మంచిది (మిత్రుడు / తటస్థం)"); }
    else if(m1==1&&m2==1) { s_maitri=3; print_row(3, "Graha Maitri", "గ్రహ మైత్రి", "AVERAGE (Mutual Neutral)", "సాధారణం (పరస్పర తటస్థం)"); }
    else if((m1==2&&m2==0)||(m1==0&&m2==2)) { s_maitri=2; print_row(2, "Graha Maitri", "గ్రహ మైత్రి", "CHALLENGING (Friend / Enemy)", "సవాలు (మిత్రుడు / శత్రువు)"); }
    else { s_maitri=1; print_row(1, "Graha Maitri", "గ్రహ మైత్రి", "FRICTION (Mutual Enemies or Neutral/Enemy)", "శత్రుత్వం (పరస్పర శత్రువులు)"); }

    int sav_p1_in_p2 = p2.sav_scores[p1_mo];
    int sav_p2_in_p1 = p1.sav_scores[p2_mo];
    if(sav_p1_in_p2 >= 28) s_sav += 3; else if(sav_p1_in_p2 >= 25) s_sav += 1;
    if(sav_p2_in_p1 >= 28) s_sav += 3; else if(sav_p2_in_p1 >= 25) s_sav += 1;
    
    char buf_en[128], buf_te[128];
    snprintf(buf_en, sizeof(buf_en), "MUTUAL NOURISHMENT (P1 in P2: %d, P2 in P1: %d)", sav_p1_in_p2, sav_p2_in_p1);
    snprintf(buf_te, sizeof(buf_te), "పరస్పర పోషణ (P1 in P2: %d, P2 in P1: %d)", sav_p1_in_p2, sav_p2_in_p1);
    print_row(s_sav, "SAV Resonance", "SAV అనుకూలత", string(buf_en), string(buf_te));

    total_score += (s_bha + s_nadi + s_gana + s_tara + s_vedha + s_maitri + s_sav);
    print_cat_footer();

    // 3. KARMIC DESTINY
    print_cat_header("3. KARMIC DESTINY - Soul Binding & Exact Overlays (47 pts)", "3. కర్మ బంధం - ఆత్మల కలయిక (47 pts)");
    int s_nodal = 0, s_ul = 0, s_akdk = 0, s_bb = 0, s_d60_dig = 0, s_d60_mut = 0, s_ascmo = 0, s_vertex = 0;

    bool asc1_mo2 = (get_house(p1_asc, p2_mo)==1 || get_house(p1_asc, p2_mo)==7);
    bool asc2_mo1 = (get_house(p2_asc, p1_mo)==1 || get_house(p2_asc, p1_mo)==7);
    if (asc1_mo2 && asc2_mo1) { s_ascmo = 8; print_row(8, "Lagna-Moon", "లగ్న-చంద్ర బంధం", "DOUBLE SOUL TIE (Mutual Ascendant/Moon locks)", "ద్వంద్వ ఆత్మ బంధం (పరస్పర అనుసంధానం)"); }
    else if (asc1_mo2 || asc2_mo1) { s_ascmo = 6; print_row(6, "Lagna-Moon", "లగ్న-చంద్ర బంధం", "SOUL TIE (Partner's Moon on Ascendant axis)", "ఆత్మ బంధం (భాగస్వామి చంద్రుడు లగ్నంపై పడటం)"); }
    else { s_ascmo = 0; print_row(0, "Lagna-Moon", "లగ్న-చంద్ర బంధం", "INDEPENDENT (No direct Ascendant-Moon overlay)", "స్వతంత్రం (ప్రత్యక్ష లగ్న-చంద్ర సంబంధం లేదు)"); }

    bool mo_node_hit = (p1_ra==p2_mo || p1_ke==p2_mo || p2_ra==p1_mo || p2_ke==p1_mo);
    bool nodal_hit = false;
    int n1[] = {p1_ra, p1_ke}; int t2[] = {p2_su, p2_mo, p2_ve, p2_asc, p2.planet_rashis[p2_7L]};
    for(int n : n1) for(int t : t2) if(n == t) nodal_hit = true;
    int n2[] = {p2_ra, p2_ke}; int t1[] = {p1_su, p1_mo, p1_ve, p1_asc, p1.planet_rashis[p1_7L]};
    for(int n : n2) for(int t : t1) if(n == t) nodal_hit = true;

    if (mo_node_hit) { s_nodal = 10; print_row(10, "Nodal Grip", "రాహు/కేతు పట్టు", "KARMIC DEBT (Moon exactly on Nodal Axis - High intensity)", "కర్మ రుణం (చంద్రుడు కచ్చితంగా నోడల్ యాక్సిస్‌పై ఉన్నాడు - తీవ్రత ఎక్కువ)"); }
    else if (nodal_hit) { s_nodal = 6; print_row(6, "Nodal Grip", "రాహు/కేతు పట్టు", "INTENSE (Rahu/Ketu conjunct partner's core pillars)", "తీవ్రమైన బంధం (రాహు/కేతువులు భాగస్వామి ముఖ్య స్థానాలతో కలయిక)"); }
    else { s_nodal = 2; print_row(2, "Nodal Grip", "రాహు/కేతు పట్టు", "CLEAR (No heavy karmic debt or nodal obsession)", "సురక్షితం (భారీ కర్మ రుణం లేదు)"); }

    if (p1_ul == p2_ul || p1_a7 == p2_mo || p1_a7 == p2_ve || p2_a7 == p1_mo || p2_a7 == p1_ve) {
        s_ul = 7; print_row(7, "Arudha (A7/UL)", "ఆరూఢ లగ్న బంధం", "FATED (Darapada exactly hits spouse markers)", "విధి నిర్ణయం (దారపదం కచ్చితంగా భాగస్వామిపై పడటం)");
    } else { s_ul = 2; print_row(2, "Arudha (A7/UL)", "ఆరూఢ లగ్న బంధం", "STANDARD (No direct Arudha overlay)", "సాధారణం"); }

    double ak_1 = p1.planet_lons[p1.atmakaraka_idx], dk_2 = p2.planet_lons[p2.darakaraka_idx];
    double dk_1 = p1.planet_lons[p1.darakaraka_idx], mo_2 = p2.planet_lons[2];
    if (check_dist(ak_1, dk_2, 5.0) || check_dist(p2.planet_lons[p2.atmakaraka_idx], p1.planet_lons[p1.darakaraka_idx], 5.0)) {
        s_akdk = 8; print_row(8, "Exact Degrees", "డిగ్రీల కలయిక", "SOUL CONTRACT (AK conjunct DK within 5° orb)", "ఆత్మల ఒప్పందం (AK మరియు DK 5° లోపు కలయిక)");
    } else if (check_dist(dk_1, mo_2, 8.0) || check_dist(dk_2, p1.planet_lons[2], 8.0)) {
        s_akdk = 6; print_row(6, "Exact Degrees", "డిగ్రీల కలయిక", "DEFAULT SPOUSE (DK conjunct partner's Moon within orb)", "సహజ భాగస్వామి (DK భాగస్వామి చంద్రునితో కలయిక)");
    } else { s_akdk = 2; print_row(2, "Exact Degrees", "డిగ్రీల కలయిక", "INDEPENDENT (No exact Jaimini degree locks)", "స్వతంత్రం"); }

    if (check_dist(p1_bb, p2.planet_lons[6], 3.0) || check_dist(p1_bb, p2.planet_lons[p2_7L], 3.0) ||
        check_dist(p2_bb, p1.planet_lons[6], 3.0) || check_dist(p2_bb, p1.planet_lons[p1_7L], 3.0)) {
        s_bb = 4; print_row(4, "Bhrigu Bindu", "భృగు బిందు", "FATED TRIGGER (Destiny point exactly conjunct/opposes partner's 7L/Venus)", "విధి ప్రేరేపితం (డెస్టినీ పాయింట్ కచ్చితంగా భాగస్వామి 7వ అధిపతి/శుక్రునితో కలయిక)");
    } else { s_bb = 0; print_row(0, "Bhrigu Bindu", "భృగు బిందు", "SILENT (No exact destiny point triggers detected)", "తటస్థం"); }

    int ex_signs[] = {-1, 0, 1, 9, 5, 3, 11, 6}; 
    int own_1[] = {-1, 4, 3, 0, 2, 8, 1, 9};
    int own_2[] = {-1, -1, -1, 7, 5, 11, 6, 10};
    bool d60_p1_strong = (p1_d60_7L == ex_signs[p1_7L] || p1_d60_7L == own_1[p1_7L] || p1_d60_7L == own_2[p1_7L]);
    bool d60_p2_strong = (p2_d60_7L == ex_signs[p2_7L] || p2_d60_7L == own_1[p2_7L] || p2_d60_7L == own_2[p2_7L]);
    
    if (d60_p1_strong && d60_p2_strong) { s_d60_dig = 3; print_row(3, "D60 7L Dignity", "D60 7L బలం", "ETERNAL BOND (Both D60 7th Lords hold massive dignity across lifetimes)", "శాశ్వత బంధం (ఇద్దరి D60 7వ అధిపతులు అత్యంత బలంగా ఉన్నారు)"); }
    else if (d60_p1_strong || d60_p2_strong) { s_d60_dig = 1; print_row(1, "D60 7L Dignity", "D60 7L బలం", "PARTIAL PROMISE (One D60 7th Lord shows past-life marital mastery)", "పాక్షిక బలం (ఒకరి D60 7వ అధిపతి బలంగా ఉన్నాడు)"); }
    else { s_d60_dig = 0; print_row(0, "D60 7L Dignity", "D60 7L బలం", "STANDARD (D60 does not show exalted marital karma)", "సాధారణం"); }

    double vtx1 = p1.planet_lons[10]; 
    double avtx1 = fmod(vtx1 + 180.0, 360.0);
    double vtx2 = p2.planet_lons[10];
    double avtx2 = fmod(vtx2 + 180.0, 360.0);

    auto ang_sep = [](double a, double b) {
        double d = fabs(fmod(a - b, 360.0));
        if (d > 180.0) d = 360.0 - d;
        return d; 
    };
    auto is_conj = [&](double a, double b, double orb){ return ang_sep(a,b) <= orb; };

    bool vtx_hit = false;
    string vtx_reason = "";
    int v_targets[] = {0, 1, 2, 3, 6, 8, 9}; 
    string v_names_en[] = {"Lagna", "Sun", "Moon", "Mars", "Venus", "Rahu", "Ketu"};
    string v_names_te[] = {"లగ్నం", "సూర్య", "చంద్ర", "కుజ", "శుక్ర", "రాహు", "కేతు"};

    for (int i = 0; i < 7; i++) {
        int t = v_targets[i];
        string n_en = v_names_en[i];
        string n_te = v_names_te[i];
        
        if (is_conj(vtx1, p2.planet_lons[t], 3.0)) { vtx_hit = true; vtx_reason += "[P1 Vertex hits P2 " + n_en + "] "; }
        if (is_conj(avtx1, p2.planet_lons[t], 3.0)) { vtx_hit = true; vtx_reason += "[P1 Anti-Vertex hits P2 " + n_en + "] "; }
        if (is_conj(vtx2, p1.planet_lons[t], 3.0)) { vtx_hit = true; vtx_reason += "[P2 Vertex hits P1 " + n_en + "] "; }
        if (is_conj(avtx2, p1.planet_lons[t], 3.0)) { vtx_hit = true; vtx_reason += "[P2 Anti-Vertex hits P1 " + n_en + "] "; }
    }
    
    if (is_conj(vtx1, vtx2, 3.0)) { vtx_hit = true; vtx_reason += "[P1 Vertex hits P2 Vertex] "; }
    if (is_conj(vtx1, avtx2, 3.0)) { vtx_hit = true; vtx_reason += "[P1 Vertex hits P2 Anti-Vertex] "; }

    if (vtx_hit) { s_vertex = 5; print_row(5, "Vertex Gate", "వర్టెక్స్ (Vertex) బంధం", "FATED ENCOUNTER " + vtx_reason, "విధి నిర్ణయించిన కలయిక " + vtx_reason); }
    else { s_vertex = 0; print_row(0, "Vertex Gate", "వర్టెక్స్ (Vertex) బంధం", "SILENT (No exact Vertex overlays detected)", "తటస్థం"); }

    total_score += (s_ascmo + s_nodal + s_ul + s_akdk + s_bb + s_d60_dig + s_d60_mut + s_vertex);
    print_cat_footer();

    // 4. MARRIAGE STABILITY
    print_cat_header("4. MARRIAGE STABILITY & DHARMA - Longevity & Purpose (31 pts)", "4. వివాహ స్థిరత్వం & ధర్మం - ఆయుష్షు & లక్ష్యం (31 pts)");
    int s_sat = 0, s_7L = 0, s_kuja = 0, s_comp = 0, s_d30 = 0, s_pushkara = 0, s_nodal_dosha = 0, s_rajju = 0;

    if (p1_sa==p2_mo || p1_sa==p2_ve || p1_sa==p2_ul || p1_sa==p2.planet_rashis[p2_7L] ||
        p2_sa==p1_mo || p2_sa==p1_ve || p2_sa==p1_ul || p2_sa==p1.planet_rashis[p1_7L]) {
        s_sat = 6; print_row(6, "Saturn Binding", "శని బంధం", "GRAVITY (Saturn grips partner's marriage markers)", "దృఢత్వం (శని భాగస్వామి వివాహ స్థానాలను బలంగా పట్టుకున్నాడు)");
    } else { s_sat = 2; print_row(2, "Saturn Binding", "శని బంధం", "LIGHT (Lacks heavy Saturnian glue)", "సాధారణం (భారీ శని బంధం లేదు)"); }

    bool parivartana = (get_house(p1.planet_rashis[p1_7L], p2_asc) == get_house(p2.planet_rashis[p2_7L], p1_asc));
    if (parivartana && (p1_7L==p2_5L || p1_7L==p2_9L || p2_7L==p1_5L || p2_7L==p1_9L)) {
        s_7L = 8; print_row(8, "House Lords", "భావాధిపతుల బంధం", "KALANIDHI YOGA (Flawless mutual exchange and Trinal crossing)", "కళానిధి యోగం (దోషరహిత పరస్పర మార్పిడి మరియు త్రికోణ కలయిక)");
    } else if (p1_7L==p2_5L || p1_7L==p2_9L || p2_7L==p1_5L || p2_7L==p1_9L || p1_5L==p2_ve || p2_5L==p1_ve || get_house(p1.planet_rashis[p1_5L], p2_ve)==1 || get_house(p2.planet_rashis[p2_5L], p1_ve)==1) {
        s_7L = 6; print_row(6, "House Lords", "భావాధిపతుల బంధం", "DHARMIC (5th/9th lords cross-connect with 7th/Venus - Poorva Punya)", "ధార్మిక బంధం (5/9 అధిపతులు 7వ/శుక్రునితో కలయిక - పూర్వ పుణ్యం)");
    } else { s_7L = 2; print_row(2, "House Lords", "భావాధిపతుల బంధం", "AVERAGE (No major Trinal cross-chart exchanges)", "సాధారణం"); }

    bool kd1 = is_kd_house(get_house(p1_ma, p1_asc)) || is_kd_house(get_house(p1_ma, p1_mo));
    bool kd2 = is_kd_house(get_house(p2_ma, p2_asc)) || is_kd_house(get_house(p2_ma, p2_mo));
    if (kd1 == kd2) { s_kuja = 4; print_row(4, "Kuja Dosha", "కుజ దోషం", "EXCELLENT (Dosha Samya - Aggression neutralized)", "అద్భుతం (దోష సామ్యం - దూకుడు తటస్థీకరించబడింది)"); }
    else { s_kuja = 0; print_row(0, "Kuja Dosha", "కుజ దోషం", "ASYMMETRIC (Volatile marital heat)", "అసమతుల్యం (వివాహంలో తీవ్రమైన వేడి మరియు ఘర్షణ)"); }

    bool nd1 = get_nodal_dosha(p1_ra, p1_asc);
    bool nd2 = get_nodal_dosha(p2_ra, p2_asc);
    if (nd1 == nd2) { s_nodal_dosha = 5; print_row(5, "Nodal Samya", "రాహు/కేతు సామ్యం", "BALANCED (Shadow nodes neutralized)", "సమతుల్యం (ఛాయా గ్రహ దోషాలు తటస్థీకరించబడ్డాయి)"); }
    else { s_nodal_dosha = 0; print_row(0, "Nodal Samya", "రాహు/కేతు సామ్యం", "ASYMMETRIC (Fatal nodal imbalance)", "అసమతుల్యం (ప్రమాదకరమైన నోడల్ అసమతుల్యత)"); }

    if (rajju_arr[nak_1] == rajju_arr[nak_2]) { 
        s_rajju = -10; print_row(-10, "Rajju Kuta", "రజ్జు కూటమి", "FATAL DOSHA (Same Rajju - Threat to longevity)", "ఏక రజ్జు దోషం (ప్రాణ గండం - ఆయుష్షుకు ముప్పు)"); 
    } else { s_rajju = 0; print_row(0, "Rajju Kuta", "రజ్జు కూటమి", "SAFE (Different Rajjus)", "సురక్షితం (వేర్వేరు రజ్జువులు)"); }

    double comp_mo = get_midpoint(p1.planet_lons[2], p2.planet_lons[2]);
    double comp_ra = get_midpoint(p1.planet_lons[8], p2.planet_lons[8]);
    if (check_dist(comp_mo, p1.planet_lons[8], 10.0) || check_dist(comp_mo, p2.planet_lons[8], 10.0) || check_dist(comp_mo, comp_ra, 10.0)) { 
        s_comp = 4; print_row(4, "Composite", "ఉమ్మడి గ్రహ స్థితి", "FATED BOND (Composite Moon conjunct Rahu)", "విధి నిర్ణయం (కాంపోజిట్ చంద్రుడు రాహువుతో కలయిక)"); 
    } else { s_comp = 1; print_row(1, "Composite", "ఉమ్మడి గ్రహ స్థితి", "STANDARD (No profound composite planetary alignments)", "సాధారణం"); }

    int deb_signs[] = {-1, 6, 7, 3, 11, 9, 5, 0}; 
    if (p1_d30_7L != deb_signs[p1_7L] && p2_d30_7L != deb_signs[p2_7L]) {
        s_d30 = 2; print_row(2, "D30 Trimsamsa", "D30 త్రింశాంశ", "CLEAN (7th Lords free from deep hidden afflictions)", "దోష రహితం (7వ అధిపతులు దాగి ఉన్న దోషాల నుండి విముక్తం)");
    } else { s_d30 = 0; print_row(0, "D30 Trimsamsa", "D30 త్రింశాంశ", "AFFLICTED (Hidden marital karma / evils present)", "బాధాకరం (దాగి ఉన్న వైవాహిక కర్మ / దోషాలు ఉన్నాయి)"); }

    // Centralized 24-Pada Pushkara Navamsha check across both partners' Venus & Moon
    if (JyotishaEngine::is_pushkara_navamsha(p1.planet_lons[6]) ||
        JyotishaEngine::is_pushkara_navamsha(p1.planet_lons[2]) ||
        JyotishaEngine::is_pushkara_navamsha(p2.planet_lons[6]) ||
        JyotishaEngine::is_pushkara_navamsha(p2.planet_lons[2])) {
        s_pushkara = 2;
        print_row(2, "Pushkara Navamsa", "పుష్కర నవాంశ",
                  "DIVINE BLESSING (Venus/Moon in Pushkara Navamsa)",
                  "దైవిక ఆశీర్వాదం (శుక్రుడు/చంద్రుడు పుష్కర నవాంశలో ఉన్నారు)");
    } else {
        s_pushkara = 0;
        print_row(0, "Pushkara Navamsa", "పుష్కర నవాంశ",
                  "STANDARD (No Pushkara Navamsa protection)",
                  "సాధారణం (పుష్కర నవాంశ రక్షణ లేదు)");
    }

    total_score += (s_sat + s_7L + s_kuja + s_comp + s_d30 + s_pushkara + s_nodal_dosha + s_rajju);
    print_cat_footer();

    // 5. NAVAMSA (D9)
    print_cat_header("5. NAVAMSA (D9) & TIMING MANIFESTATION (15 pts)", "5. నవాంశ (D9) & సమయ అనుకూలత (15 pts)");
    int s_d9 = 0, s_time = 0;
    
    if (p1_d9_asc == p2_asc || p1_d9_asc == p2_mo || p2_d9_asc == p1_asc || p2_d9_asc == p1_mo || p1_d9_asc == p2_d9_asc) {
        s_d9 = 4; print_row(4, "D9 Lagna Lock", "D9 లగ్న అనుసంధానం", "SOUL RECOGNITION (D9 Lagnas exactly overlay D1 Lagnas/Moons)", "ఆత్మ గుర్తింపు (D9 లగ్నాలు D1 లగ్నాలు/చంద్రులతో కచ్చితంగా కలిశాయి)");
    } else if (get_house(p1_d9_asc, p2_d9_asc)==1 || get_house(p1_d9_asc, p2_d9_asc)==5 || get_house(p1_d9_asc, p2_d9_asc)==9 || get_house(p1_d9_asc, p2_d9_asc)==7) {
        s_d9 = 2; print_row(2, "D9 Lagna Axis", "D9 లగ్న అక్షం", "ALIGNED (D9 Lagnas in 1/5/9 or 1/7 relationship)", "అనుకూలం (D9 లగ్నాలు 1/5/9 లేదా 1/7 సంబంధంలో ఉన్నాయి)");
    } else { s_d9 = 0; print_row(0, "D9 Lagna Axis", "D9 లగ్న అక్షం", "DIVERGENT (Independent soul paths in Navamsa)", "స్వతంత్రం (నవాంశలో వేర్వేరు ఆత్మ మార్గాలు)"); }

    int d9_ve_dist = get_house(p1_d9_ve, p2_d9_ve);
    if (d9_ve_dist == 7) {
        s_d9 += 3; print_row(3, "D9 Venus Axis", "D9 శుక్ర బంధం", "SOUL POLARITY (D9 Venuses are opposite - highly magnetic)", "ఆత్మల ఆకర్షణ (D9 శుక్రులు పరస్పర దృష్టిలో ఉన్నారు - అత్యంత అయస్కాంత ఆకర్షణ)");
    }

    time_t t = time(nullptr); tm* now = gmtime(&t);
    double ut_dec = now->tm_hour + (now->tm_min / 60.0) + (now->tm_sec / 3600.0);
    double current_jd = swe_julday(now->tm_year + 1900, now->tm_mon + 1, now->tm_mday, ut_dec, SE_GREG_CAL);

    int p1_md, p1_ad, p2_md, p2_ad;
    p1.get_active_dasha_lords(current_jd, p1_md, p1_ad);
    p2.get_active_dasha_lords(current_jd, p2_md, p2_ad);

    int d_map[] = {-1, 2, 3, 4, 8, 6, 1, 7, 5, 0}; 
    int dasha_7L_1 = d_map[p1_7L], dasha_7L_2 = d_map[p2_7L];
    auto is_activator = [&](int md, int ad, int d7) { return (md==1||md==6||md==5||md==d7 || ad==1||ad==6||ad==5||ad==d7); };
    
    bool p1_active = is_activator(p1_md, p1_ad, dasha_7L_1);
    bool p2_active = is_activator(p2_md, p2_ad, dasha_7L_2);

    if (!html) {
        printf("  - Person 1 Dasha : %s / %s -> Readiness: %s\n", dasha_lords[p1_md], dasha_lords[p1_ad], p1_active ? "HIGH" : "Low");
        printf("  - Person 2 Dasha : %s / %s -> Readiness: %s\n", dasha_lords[p2_md], dasha_lords[p2_ad], p2_active ? "HIGH" : "Low");
    }

    if (p1_active && p2_active) { s_time = 8; print_row(8, "Manifestation", "దశా అనుకూలత", "SYNCHRONIZED (Universe is actively pushing union)", "సమకాలీకరించబడింది (విశ్వం మీ కలయికను చురుకుగా ప్రోత్సహిస్తోంది)"); }
    else if (p1_active || p2_active) { s_time = 4; print_row(4, "Manifestation", "దశా అనుకూలత", "ASYMMETRIC (Timing is off; one partner is delayed)", "అసమతుల్యత (సమయం సరిగ్గా లేదు; ఒక భాగస్వామికి జాప్యం ఉంది)"); }
    else { s_time = 0; print_row(0, "Manifestation", "దశా అనుకూలత", "DORMANT (No marital timing activated currently)", "నిద్రాణస్థితి (ప్రస్తుతం వివాహ సమయం యాక్టివ్‌గా లేదు)"); }

    total_score += (s_d9 + s_time);
    print_cat_footer();

    // 6. MUTUAL RECTIFICATION
    print_cat_header("6. MUTUAL RECTIFICATION & DESTRUCTION - Dosha Nullification (15 pts)", "6. దోష పరిహారాలు & నష్టాలు - పరస్పర శాంతి (15 pts)");
    int s_rect = 0;

    auto check_afflictions = [&](int mo, int ve, int l7, int sa, int ra, int ke) {
        int count = 0;
        if (mo==sa || mo==ra || mo==ke) count++;
        if (ve==sa || ve==ra || ve==ke) count++;
        if (l7==sa || l7==ra || l7==ke) count++;
        return count;
    };
    
    int p1_afflictions = check_afflictions(p1_mo, p1_ve, p1.planet_rashis[p1_7L], p1_sa, p1_ra, p1_ke);
    int p2_afflictions = check_afflictions(p2_mo, p2_ve, p2.planet_rashis[p2_7L], p2_sa, p2_ra, p2_ke);

    auto check_healing = [&](int mo, int ve, int l7, int partner_ju) {
        int heals = 0;
        int d_mo = get_house(mo, partner_ju); if(d_mo==1||d_mo==5||d_mo==7||d_mo==9) heals++;
        int d_ve = get_house(ve, partner_ju); if(d_ve==1||d_ve==5||d_ve==7||d_ve==9) heals++;
        int d_l7 = get_house(l7, partner_ju); if(d_l7==1||d_l7==5||d_l7==7||d_l7==9) heals++;
        return heals;
    };

    auto check_destruction = [&](int mo, int ve, int l7, int partner_sa, int partner_ra, int partner_ke) {
        int damages = 0;
        if (mo==partner_sa || mo==partner_ra || mo==partner_ke) damages++;
        if (ve==partner_sa || ve==partner_ra || ve==partner_ke) damages++;
        if (l7==partner_sa || l7==partner_ra || l7==partner_ke) damages++;
        return damages;
    };

    int p2_heals_p1 = check_healing(p1_mo, p1_ve, p1.planet_rashis[p1_7L], p2_ju);
    int p1_heals_p2 = check_healing(p2_mo, p2_ve, p2.planet_rashis[p2_7L], p1_ju);
    
    int p2_destroys_p1 = check_destruction(p1_mo, p1_ve, p1.planet_rashis[p1_7L], p2_sa, p2_ra, p2_ke);
    int p1_destroys_p2 = check_destruction(p2_mo, p2_ve, p2.planet_rashis[p2_7L], p1_sa, p1_ra, p1_ke);

    double p1_rect_pct = (p2_afflictions > 0) ? std::min(100.0, ((double)p1_heals_p2 / p2_afflictions) * 100.0) : 100.0;
    double p2_rect_pct = (p1_afflictions > 0) ? std::min(100.0, ((double)p2_heals_p1 / p1_afflictions) * 100.0) : 100.0;

    if (!html) {
        if (te) {
            printf("  - వ్యక్తి 1 గ్రహ దోషాలు : %d | వ్యక్తి 2 ద్వారా పరిహరించబడినవి: %.0f%%\n", p1_afflictions, p2_rect_pct);
            printf("  - వ్యక్తి 2 గ్రహ దోషాలు : %d | వ్యక్తి 1 ద్వారా పరిహరించబడినవి: %.0f%%\n", p2_afflictions, p1_rect_pct);
        } else {
            printf("  - Person 1 Internal Afflictions : %d | Rectified by P2: %.0f%%\n", p1_afflictions, p2_rect_pct);
            printf("  - Person 2 Internal Afflictions : %d | Rectified by P1: %.0f%%\n", p2_afflictions, p1_rect_pct);
        }
    }

    int net_healing = (p1_heals_p2 * 3) + (p2_heals_p1 * 3);
    int net_damage = (p1_destroys_p2 * 4) + (p2_destroys_p1 * 4);
    
    s_rect = 5 + net_healing - net_damage;
    if (s_rect > 15) s_rect = 15;
    if (s_rect < 0) s_rect = 0;

    if (net_damage > net_healing) {
        print_row(s_rect, "Dosha Exchange", "పరస్పర దోష పరిహారం", "AGGRAVATION (Charts compound each other's malefic flaws)", "దోష తీవ్రత పెరుగుదల (ఒకరి దోషాలను మరొకరు పెంచుతున్నారు)");
    } else if (net_healing > 0) {
        print_row(s_rect, "Dosha Exchange", "పరస్పర దోష పరిహారం", "HEALING (Charts successfully nullify internal afflictions)", "పరిహారం (ఒకరి అంతర్గత దోషాలను మరొకరు విజయవంతంగా తగ్గిస్తున్నారు)");
    } else {
        print_row(s_rect, "Dosha Exchange", "పరస్పర దోష పరిహారం", "NEUTRAL (No major cross-chart healing or destruction)", "సాధారణం (పెద్దగా ఒకరికొకరు నష్టం/మేలు చేయడం లేదు)");
    }

    total_score += s_rect;
    print_cat_footer();

    // =================================================================
    // FINAL VERDICT NORMALIZATION
    // =================================================================
    int max_score = 170;
    int final_percentage = (int)round(((double)total_score / max_score) * 100.0);
    
    string status_en, status_te;
    if (final_percentage >= 80) {
        status_en = "RARE SOULMATE (Profound karmic, physical, and spiritual union. Timing is aligned.)";
        status_te = "అరుదైన ఆత్మ బంధం (ప్రగాఢమైన కర్మ, శారీరక మరియు ఆధ్యాత్మిక కలయిక. దశా సమయం అనుకూలంగా ఉంది.)";
    } else if (final_percentage >= 60) {
        status_en = "HIGHLY AUSPICIOUS (Strong love, structural longevity, and excellent compatibility.)";
        status_te = "అత్యంత శుభకరం (బలమైన ప్రేమ, నిర్మాణపరమైన దీర్ఘాయువు మరియు అద్భుతమైన అనుకూలత.)";
    } else if (final_percentage >= 40) {
        status_en = "AVERAGE (Standard human connection; requires compromise and patience.)";
        status_te = "సాధారణం (సాధారణ మానవ సంబంధం; రాజీ మరియు ఓర్పు అవసరం.)";
    } else {
        status_en = "HIGH FRICTION / KARMIC DEBT (Not recommended for peace; structural obstacles detected.)";
        status_te = "తీవ్రమైన ఘర్షణ / కర్మ రుణం (శాంతి కోసం సిఫార్సు చేయబడదు; నిర్మాణపరమైన అడ్డంకులు ఉన్నాయి.)";
    }

    if (html) {
        printf("<div style='margin-top: 30px; padding: 20px; background: #2a2a35; border-radius: 8px; border-left: 5px solid %s;'>", final_percentage >= 60 ? "#2ecc71" : (final_percentage >= 40 ? "#f1c40f" : "#e74c3c"));
        printf("<h2 style='margin:0 0 10px 0; color:#fff;'>%s: <span style='color:var(--accent);'>%d / %d</span> (%d%%)</h2>", te?"తుది సార్వత్రిక జాతక పొంతన స్కోరు":"FINAL UNIVERSAL SYNASTRY INDEX", total_score, max_score, final_percentage);
        printf("<p style='font-size:16px; margin:0;'><b>%s:</b> %s</p>", te?"ఫలితం":"STATUS", te?status_te.c_str():status_en.c_str());
        printf("</div>\n");
    } else {
        printf("=================================================================\n");
        if (te) printf("తుది V8.7 సార్వత్రిక జాతక పొంతన స్కోరు: %d / %d పాయింట్లు (శాతం: %d%%)\n", (int)total_score, max_score, final_percentage);
        else printf("FINAL V8.7 UNIVERSAL SYNASTRY INDEX: %d / %d Raw Points (Normalized: %d%%)\n", (int)total_score, max_score, final_percentage);
        printf("STATUS: %s\n", te ? status_te.c_str() : status_en.c_str());
        printf("=================================================================\n");
    }
}

void predict_synastry_events(const JyotishaEngine& p1, const JyotishaEngine& p2, int start_year, int end_year) {
    bool html = p1.html_mode;
    bool te = p1.telugu_mode;
    
    if (html) {
        printf("<h2 style='color: var(--accent); margin-top: 30px; border-bottom: 1px solid var(--border); padding-bottom: 5px;'>%s</h2>", te ? "ఉమ్మడి సంఘటనల స్కానర్ (Mutual Event Scanner)" : "MUTUAL EVENT SCANNER (SYNASTRY DOUBLE-BLIND CROSS-TRANSIT)");
        printf("<p style='color: #888;'>Scanning %d to %d for days where BOTH charts hit critical mass...</p>", start_year, end_year);
        printf("<table class='data-table'><tr><th>Mutual Day</th><th>P1 Power</th><th>P2 Power</th><th>Cosmic Clock</th><th>Consolidated Env</th><th>P1 Life Theme</th><th>P2 Life Theme</th></tr>\n");
    } else {
        printf("\n=================================================================\n");
        printf("=== %s ===\n", te ? "ఉమ్మడి సంఘటనల స్కానర్ (MUTUAL EVENT SCANNER)" : "MUTUAL EVENT SCANNER (SYNASTRY DOUBLE-BLIND CROSS-TRANSIT)");
        printf("=================================================================\n");
        printf("Scanning %d to %d for days where BOTH charts hit critical mass...\n\n", start_year, end_year);
        printf("%-10s | %-13s | %-13s | %-19s | %-30s | %-20s | %-20s\n", "Mutual Day", "P1 Power", "P2 Power", "Cosmic Clock", "Consolidated Env", "P1 Life Theme", "P2 Life Theme");
        printf("----------------------------------------------------------------------------------------------------------------------------------------------------------------------\n");
    }

    double start_jd = swe_julday(start_year, 1, 1, 0.0 - p1.location.tz_offset, SE_GREG_CAL);
    double end_jd = swe_julday(end_year + 1, 1, 1, 0.0 - p1.location.tz_offset, SE_GREG_CAL);

    // --- Core Lords & Arudhas for P1 ---
    int p1_asc = p1.planet_rashis[0], p1_mo = p1.planet_rashis[2], p1_su = p1.planet_rashis[1];
    int p1_7L = 1, p1_3L = 1, p1_2L = 1, p1_11L = 1;
    for (int p=1; p<=7; p++) {
        if (string(rashi_lords[(p1_asc+6)%12]) == p_names_full[p]) p1_7L = p;
        if (string(rashi_lords[(p1_asc+2)%12]) == p_names_full[p]) p1_3L = p;
        if (string(rashi_lords[(p1_asc+1)%12]) == p_names_full[p]) p1_2L = p;
        if (string(rashi_lords[(p1_asc+10)%12]) == p_names_full[p]) p1_11L = p;
    }
    int p1_dk = p1.darakaraka_idx, p1_a3 = p1.get_arudha(3);
    double p1_d9_asc = (p1.get_varga(9, p1.planet_lons[0]) * 30.0) + 15.0;
    double p1_d9_ju  = (p1.get_varga(9, p1.planet_lons[5]) * 30.0) + 15.0;

    // --- Core Lords & Arudhas for P2 ---
    int p2_asc = p2.planet_rashis[0], p2_mo = p2.planet_rashis[2], p2_su = p2.planet_rashis[1];
    int p2_7L = 1, p2_3L = 1, p2_2L = 1, p2_11L = 1;
    for (int p=1; p<=7; p++) {
        if (string(rashi_lords[(p2_asc+6)%12]) == p_names_full[p]) p2_7L = p;
        if (string(rashi_lords[(p2_asc+2)%12]) == p_names_full[p]) p2_3L = p;
        if (string(rashi_lords[(p2_asc+1)%12]) == p_names_full[p]) p2_2L = p;
        if (string(rashi_lords[(p2_asc+10)%12]) == p_names_full[p]) p2_11L = p;
    }
    int p2_dk = p2.darakaraka_idx, p2_a3 = p2.get_arudha(3);
    double p2_d9_asc = (p2.get_varga(9, p2.planet_lons[0]) * 30.0) + 15.0;
    double p2_d9_ju  = (p2.get_varga(9, p2.planet_lons[5]) * 30.0) + 15.0;

    // --- DYNAMIC EXACT UL CALCULATION ---
    auto calculate_ul = [&](const JyotishaEngine& eng) {
        int h12_rashi = (eng.planet_rashis[0] + 11) % 12;
        int l12_idx = 1; 
        for(int x = 1; x <= 7; x++) { 
            if(string(rashi_lords[h12_rashi]) == p_names_full[x]) l12_idx = x; 
        }
        int distance = (eng.planet_rashis[l12_idx] - h12_rashi + 12) % 12;
        int ul_rashi = (eng.planet_rashis[l12_idx] + distance) % 12;
        if (ul_rashi == h12_rashi || ul_rashi == (h12_rashi + 6) % 12) {
            ul_rashi = (ul_rashi + 9) % 12; 
        }
        return ul_rashi;
    };

    int p1_ul = calculate_ul(p1);
    int p2_ul = calculate_ul(p2);
    
    auto get_arudha_exact = [&](const JyotishaEngine& eng, int r) { 
        return r * 30.0 + fmod(eng.planet_lons[0], 30.0); // Exact BPHS Lagna degree method
    };
    
    double p1_ul_exact = get_arudha_exact(p1, p1_ul);
    double p2_ul_exact = get_arudha_exact(p2, p2_ul);

    int p1_7th = (p1_ul + 6) % 12, p2_7th = (p2_ul + 6) % 12;
    int p1_2nd = (p1_ul + 1) % 12, p2_2nd = (p2_ul + 1) % 12;

    auto get_midpoint = [](double l1, double l2) {
        double diff = std::abs(l1 - l2);
        if (diff > 180.0) return fmod((l1 + l2 + 360.0) / 2.0, 360.0);
        return fmod((l1 + l2) / 2.0, 360.0);
    };
    
    auto short_arc = [](double l1, double l2) {
        double d = fmod(fmod(l1 - l2, 360.0) + 360.0, 360.0);
        return d > 180.0 ? 360.0 - d : d;
    };

    double p1_bb = get_midpoint(p1.planet_lons[8], p1.planet_lons[2]);
    double p1_yogi = fmod(p1.planet_lons[1] + p1.planet_lons[2] + (280.0 / 3.0), 360.0);
    double p2_bb = get_midpoint(p2.planet_lons[8], p2.planet_lons[2]);
    double p2_yogi = fmod(p2.planet_lons[1] + p2.planet_lons[2] + (280.0 / 3.0), 360.0);

    const char* en_short[] = {"Mes", "Vri", "Mit", "Kar", "Sim", "Kan", "Tul", "Vri", "Dha", "Mak", "Kum", "Mee"};
    const char* te_short[] = {"మేష", "వృష", "మిథు", "కర్కా", "సింహ", "కన్య", "తుల", "వృశ్చి", "ధను", "మక", "కుంభ", "మీన"};
    auto get_r_abbr = [&](int r) { return te ? string(te_short[r%12]) : string(en_short[r%12]); };

    struct OverlayHit { double lon; string name; };
    vector<OverlayHit> karmic_triggers;
    vector<int> core_targets = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10}; 

    // 1. Overlays
    for (int i : core_targets) {
        for (int j : core_targets) {
            if (short_arc(p1.planet_lons[i], p2.planet_lons[j]) <= 2.0) {
                string n1 = (i==0)?"Lagna":(i==10)?"Vertex":string(p_names_full[i]);
                string n2 = (j==0)?"Lagna":(j==10)?"Vertex":string(p_names_full[j]);
                karmic_triggers.push_back({get_midpoint(p1.planet_lons[i], p2.planet_lons[j]), n1 + "-" + n2 + " Overlay"});
            }
        }
    }
    
    // 2. GENERALIZED: All natal planets are karmic anchors
    for(int i : core_targets){
        string name = (i==0) ? "Lagna" : (i==10) ? "Vertex" : string(p_names_full[i]);
        karmic_triggers.push_back({p1.planet_lons[i], name + " P1"});
        karmic_triggers.push_back({p2.planet_lons[i], name + " P2"});
    }
    
    // 3. Derived Points
    karmic_triggers.push_back({(p1_a3 * 30.0) + 15.0, "P1 A3 (Arudha)"});
    karmic_triggers.push_back({(p2_a3 * 30.0) + 15.0, "P2 A3 (Arudha)"});
    karmic_triggers.push_back({p1_bb, "P1 BB"}); 
    karmic_triggers.push_back({p2_bb, "P2 BB"});
    karmic_triggers.push_back({p1_yogi, "P1 Yogi"}); 
    karmic_triggers.push_back({p2_yogi, "P2 Yogi"});
    karmic_triggers.push_back({p1.planet_lons[10], "P1 Vertex"}); 
    karmic_triggers.push_back({p2.planet_lons[10], "P2 Vertex"});
    karmic_triggers.push_back({p1.planet_lons[p1_dk], "P1 DK"}); 
    karmic_triggers.push_back({p2.planet_lons[p2_dk], "P2 DK"});
    karmic_triggers.push_back({p1_ul_exact, "P1 UL"}); 
    karmic_triggers.push_back({p2_ul_exact, "P2 UL"});
    karmic_triggers.push_back({p1.planet_lons[0], "P1 Lagna"}); 
    karmic_triggers.push_back({p2.planet_lons[0], "P2 Lagna"});

    // --- RASHI-GENERALIZED CIRCULAR SUPER-NODE CLUSTERING ---
    struct SuperNode { double lon; int count; int rashi; string rashi_name; };
    vector<SuperNode> super_nodes;

    for (int r = 0; r < 12; r++) {
        double sum_sin = 0, sum_cos = 0; 
        int c = 0;
        for (auto &t : karmic_triggers) {
            if ((int)(t.lon / 30.0) == r) { 
                sum_sin += sin(t.lon * 3.14159265358979323846 / 180.0); 
                sum_cos += cos(t.lon * 3.14159265358979323846 / 180.0); 
                c++; 
            }
        }
        if (c >= 2) { 
            double mean = atan2(sum_sin, sum_cos) * 180.0 / 3.14159265358979323846;
            if (mean < 0) mean += 360.0;
            
            bool is_karmic_rashi = (r == (p1_ul + 1) % 12 || r == (p1_ul + 6) % 12 || r == (p1_ul + 11) % 12 || 
                                    r == (p2_ul + 1) % 12 || r == (p2_ul + 6) % 12 || r == (p2_ul + 11) % 12);
            if (is_karmic_rashi) {
                super_nodes.push_back({mean, c, r, get_r_abbr(r)});
            }
        }
    }

    if (!html) {
        printf("SuperNodes generalized: ");
        for (auto &sn : super_nodes) {
            printf("%s(%d) %s from UL | ", sn.rashi_name.c_str(), sn.count, 
                   (sn.rashi == (p1_ul + 1) % 12 || sn.rashi == (p2_ul + 1) % 12) ? "2nd" : 
                   (sn.rashi == (p1_ul + 6) % 12 || sn.rashi == (p2_ul + 6) % 12) ? "7th" : "12th");
        }
        printf("\n");
    }

    auto exact_aspect = [&](double t_lon, double n_lon, int t_planet, double orb) {
        if (short_arc(t_lon, n_lon) <= orb) return true; 
        if (short_arc(fmod(t_lon + 180.0, 360.0), n_lon) <= orb) return true; 
        
        if (t_planet == 5 || t_planet == 8 || t_planet == 9) { 
            if (short_arc(fmod(t_lon + 120.0, 360.0), n_lon) <= orb) return true;
            if (short_arc(fmod(t_lon + 240.0, 360.0), n_lon) <= orb) return true;
        }
        else if (t_planet == 3) { 
            if (short_arc(fmod(t_lon + 90.0, 360.0), n_lon) <= orb) return true;
            if (short_arc(fmod(t_lon + 210.0, 360.0), n_lon) <= orb) return true;
        }
        else if (t_planet == 7) { 
            if (short_arc(fmod(t_lon + 60.0, 360.0), n_lon) <= orb) return true;
            if (short_arc(fmod(t_lon + 270.0, 360.0), n_lon) <= orb) return true;
        }
        return false;
    };

    auto calculate_person_score = [&](const JyotishaEngine& eng, int asc, int mo, int su, int l7, int dk, int ul, double d9_asc, double d9_ju, double jd, string& themes) {
        int score = 0;
        int md, ad; const_cast<JyotishaEngine&>(eng).get_active_dasha_lords(jd, md, ad);
        
        double xx[6]; char serr[256];
        swe_calc_ut(jd, SE_JUPITER, eng.iflag, xx, serr); double tr_ju = xx[0];
        swe_calc_ut(jd, SE_SATURN, eng.iflag, xx, serr); double tr_sa = xx[0];
        
        if (exact_aspect(tr_ju, eng.planet_lons[0], 5, 3.0) || exact_aspect(tr_ju, eng.planet_lons[2], 5, 3.0) || exact_aspect(tr_ju, eng.planet_lons[1], 5, 3.0)) { score += 4; themes += "[D1 Jup] "; }
        if (exact_aspect(tr_ju, eng.planet_lons[l7], 5, 3.0) || exact_aspect(tr_ju, eng.planet_lons[dk], 5, 3.0) || exact_aspect(tr_ju, (ul * 30.0) + 15.0, 5, 5.0)) { score += 5; themes += "[7H/UL Jup] "; }
        if (exact_aspect(tr_ju, d9_asc, 5, 5.0) || exact_aspect(tr_ju, d9_ju, 5, 5.0)) { score += 3; themes += "[D9 Jup] "; }

        if (exact_aspect(tr_sa, eng.planet_lons[0], 7, 3.0) || exact_aspect(tr_sa, eng.planet_lons[2], 7, 3.0) || exact_aspect(tr_sa, eng.planet_lons[1], 7, 3.0)) { score += 3; themes += "[D1 Sat] "; }
        if (exact_aspect(tr_sa, eng.planet_lons[l7], 7, 3.0) || exact_aspect(tr_sa, eng.planet_lons[dk], 7, 3.0)) { score += 4; themes += "[7H/DK Sat] "; }

        int d_map[] = {-1, 2, 3, 4, 8, 6, 1, 7, 5, 0}; 
        int dasha_l7 = d_map[l7], dasha_dk = d_map[dk];
        
        if (md == dasha_l7 || md == dasha_dk || md == 6 || md == 5 || md == 8) { score += 2; themes += "[" + string(dasha_lords[md]) + "/" + string(dasha_lords[ad]) + "] "; }
        if (ad == dasha_l7 || ad == dasha_dk || ad == 6 || ad == 5 || ad == 8) score += 1;
        
        auto is_dusthana = [](int from_rashi, int to_rashi) {
            int d = (to_rashi - from_rashi + 12) % 12;
            return d == 5 || d == 7 || d == 11; 
        };

        int lagnesh_idx = 1;
        for (int p = 1; p <= 7; p++) {
            if (string(rashi_lords[asc]) == p_names_full[p]) lagnesh_idx = p;
        }
        int lagnesh_rashi = eng.planet_rashis[lagnesh_idx];

        int ul_lord_idx = 1;
        for (int p = 1; p <= 7; p++) {
            if (string(rashi_lords[ul]) == p_names_full[p]) ul_lord_idx = p;
        }
        int ul_lord_rashi = eng.planet_rashis[ul_lord_idx];

        if (md == d_map[lagnesh_idx]) {
            if (!is_dusthana(asc, lagnesh_rashi)) { score += 2; themes += "[MD Lagnesh] "; }
        }
        if (md == d_map[ul_lord_idx]) {
            if (!is_dusthana(ul, ul_lord_rashi)) { score += 2; themes += "[MD UL Lord] "; }
        }
        
        if (ad == d_map[lagnesh_idx]) {
            if (!is_dusthana(asc, lagnesh_rashi)) { score += 1; themes += "[AD Lagnesh] "; }
        }
        if (ad == d_map[ul_lord_idx]) {
            if (!is_dusthana(ul, ul_lord_rashi)) { score += 1; themes += "[AD UL Lord] "; }
        }
        
        return score;
    };

    int last_printed_jd = -9999; 
    
    // --- TEMPORAL RESOLUTION FIX: 1.0 / 24.0 (1 Hour) ---
    for (double jd = start_jd; jd <= end_jd; jd += (1.0 / 24.0)) { 
        string t1 = "", t2 = "";
        int s1 = calculate_person_score(p1, p1_asc, p1_mo, p1_su, p1_7L, p1_dk, p1_ul, p1_d9_asc, p1_d9_ju, jd, t1);
        int s2 = calculate_person_score(p2, p2_asc, p2_mo, p2_su, p2_7L, p2_dk, p2_ul, p2_d9_asc, p2_d9_ju, jd, t2);

        double xx[6]; char serr[256];
        swe_calc_ut(jd, SE_MERCURY, p1.iflag, xx, serr); double tr_me = xx[0];
        swe_calc_ut(jd, SE_MOON, p1.iflag, xx, serr); double tr_mo = xx[0];
        swe_calc_ut(jd, SE_SUN, p1.iflag, xx, serr); double tr_su = xx[0];
        swe_calc_ut(jd, SE_VENUS, p1.iflag, xx, serr); double tr_ve = xx[0];
        
        double tr_asc; 
        { 
            double cusps[13], ascmc[10]; 
            swe_houses(jd, p1.location.lat, p1.location.lon, 'P', cusps, ascmc); 
            double ayan = swe_get_ayanamsa_ut(jd);
            tr_asc = fmod(ascmc[0] - ayan, 360.0); 
            if(tr_asc < 0) tr_asc += 360.0;
        }

        int p1_md, p1_ad; const_cast<JyotishaEngine&>(p1).get_active_dasha_lords(jd, p1_md, p1_ad);
        int p2_md, p2_ad; const_cast<JyotishaEngine&>(p2).get_active_dasha_lords(jd, p2_md, p2_ad);
        int d_map[] = {-1, 2, 3, 4, 8, 6, 1, 7, 5, 0}; 
        
        auto is_comm_dasha = [&](int md, int ad, int l3, int l2, int l11) {
            int d3 = d_map[l3], d2 = d_map[l2], d11 = d_map[l11];
            return (md==d3 || md==d2 || md==d11 || md==4 || ad==d3 || ad==d2 || ad==d11 || ad==4);
        };
        
        bool p1_comm_dasha = is_comm_dasha(p1_md, p1_ad, p1_3L, p1_2L, p1_11L);
        bool p2_comm_dasha = is_comm_dasha(p2_md, p2_ad, p2_3L, p2_2L, p2_11L);

        bool merc_hit = false; double best_comm_orb = 99.0; string best_comm_name = "";
        vector<string> comm_hits;
        
        vector<pair<double,string>> p1_comm = {{p1.planet_lons[4],"P1 Budha"}, {p1.planet_lons[p1_3L],"P1 3L"}, {p1.planet_lons[p1_2L],"P1 2L"}, {p1.planet_lons[p1_11L],"P1 11L"}, {(p1_a3*30.0)+15.0,"P1 A3"}};
        vector<pair<double,string>> p2_comm = {{p2.planet_lons[4],"P2 Budha"}, {p2.planet_lons[p2_3L],"P2 3L"}, {p2.planet_lons[p2_2L],"P2 2L"}, {p2.planet_lons[p2_11L],"P2 11L"}, {(p2_a3*30.0)+15.0,"P2 A3"}};

        const double COMM_ORB = 1.5;
        auto check_comm = [&](double tr) {
            for(auto &ct: p1_comm) {
                if(short_arc(tr, ct.first) <= COMM_ORB || short_arc(fmod(tr+180.0, 360.0), ct.first) <= COMM_ORB) {
                    merc_hit = true;
                    double d = std::min(short_arc(tr, ct.first), short_arc(fmod(tr+180.0, 360.0), ct.first));
                    if(d < best_comm_orb) { best_comm_orb = d; best_comm_name = ct.second; }
                }
            }
            for(auto &ct: p2_comm) {
                if(short_arc(tr, ct.first) <= COMM_ORB || short_arc(fmod(tr+180.0, 360.0), ct.first) <= COMM_ORB) {
                    merc_hit = true;
                    double d = std::min(short_arc(tr, ct.first), short_arc(fmod(tr+180.0, 360.0), ct.first));
                    if(d < best_comm_orb) { best_comm_orb = d; best_comm_name = ct.second; }
                }
            }
        };
        check_comm(tr_me);

        int comm_score = 0;
        if(merc_hit) comm_score += 2;
        if(merc_hit && (p1_comm_dasha || p2_comm_dasha)) { 
            comm_score += 1; 
            comm_hits.push_back("[P1/P2 in Comm Dasha]"); 
        }
        int tr_me_rashi = (int)(tr_me / 30.0);
        if(tr_me_rashi == (p1_asc+2)%12 || tr_me_rashi == (p2_asc+2)%12) { 
            if(merc_hit) comm_score += 1; 
            comm_hits.push_back("[Budha in 3H]"); 
        }
        if(merc_hit) comm_hits.push_back("[Tr.Budha exact hits " + best_comm_name + "]");
        if(!merc_hit) comm_score = 0;

        auto is_conj = [&](double a, double b, double orb) { return short_arc(a, b) <= orb; };

        bool moon_on_UL = is_conj(tr_mo, p1_ul_exact, 1.5) || is_conj(tr_mo, p2_ul_exact, 1.5);
        bool lagna_on_UL = is_conj(tr_asc, p1_ul_exact, 1.5) || is_conj(tr_asc, p2_ul_exact, 1.5);
        bool lagna_on_DK_now = is_conj(tr_asc, p1.planet_lons[p1_dk], 1.5) || is_conj(tr_asc, p2.planet_lons[p2_dk], 1.5);
        bool sun_on_7th = ((int)(tr_su / 30.0) == p1_7th || (int)(tr_su / 30.0) == p2_7th); 

        // --- RASHI-LEVEL FALLBACKS FOR SOCIAL MEETINGS (MEET_C) ---
        auto is_rashi = [&](double tr, double natal){ return (int)(tr/30) == (int)(natal/30); };
        
        bool moon_rashi_UL = is_rashi(tr_mo, p1_ul_exact) || is_rashi(tr_mo, p2_ul_exact);
        bool lagna_rashi_DK = is_rashi(tr_asc, p1.planet_lons[p1_dk]) || is_rashi(tr_asc, p2.planet_lons[p2_dk]);
        
        bool moon_rashi_supernode = false;
        for (const auto& sn : super_nodes) {
            if ((int)(tr_mo / 30.0) == sn.rashi) moon_rashi_supernode = true;
        }

        vector<string> fated_msgs;
        
        auto lagna_crossed_today = [&](double dk_lon) {
            double asc_next; 
            { 
                double cusps[13], asc[10]; 
                swe_houses(jd + 0.25, p1.location.lat, p1.location.lon, 'P', cusps, asc); 
                double ayan = swe_get_ayanamsa_ut(jd + 0.25);
                asc_next = fmod(asc[0] - ayan, 360.0); 
                if (asc_next < 0) asc_next += 360.0;
            }
            double span = fmod(fmod(asc_next - tr_asc, 360.0) + 360.0, 360.0); 
            double to_dk = fmod(fmod(dk_lon - tr_asc, 360.0) + 360.0, 360.0);
            return to_dk <= span + 1.5; 
        };
        
        bool lagna_crossed = lagna_crossed_today(p1.planet_lons[p1_dk]) || lagna_crossed_today(p2.planet_lons[p2_dk]);
        if (lagna_crossed && !lagna_on_DK_now) {
            fated_msgs.push_back("[Lagna crossed DK today]");
        }
        
        bool super_node_activation = false;
        for (const auto& sn : super_nodes) {
            if (is_conj(tr_su, sn.lon, 1.5) || is_conj(fmod(tr_su + 180.0, 360.0), sn.lon, 1.5)) {
                super_node_activation = true;
                char buf[160]; 
                snprintf(buf, sizeof(buf), "[Tr tight to %s Super-Node(%d) %s from UL]", 
                         sn.rashi_name.c_str(), sn.count, 
                         (sn.rashi == (p1_ul + 1) % 12 || sn.rashi == (p2_ul + 1) % 12) ? "2nd" : 
                         (sn.rashi == (p1_ul + 6) % 12 || sn.rashi == (p2_ul + 6) % 12) ? "7th" : "12th");
                fated_msgs.push_back(buf);
            }
        }

        if (lagna_on_DK_now) fated_msgs.push_back("[Tr.Lagna on DK]");
        if (moon_on_UL) fated_msgs.push_back("[Tr.Moon on UL]");
        if (lagna_on_UL) fated_msgs.push_back("[Tr.Lagna on UL]");
        if (sun_on_7th) fated_msgs.push_back("[Tr.Sun on 7th from UL]");

        auto is_aspect = [&](double tr, double natal, double orb) {
            return short_arc(tr, natal) <= orb || short_arc(fmod(tr + 180.0, 360.0), natal) <= orb;
        };
        bool fated_BB_merc = is_aspect(tr_me, p1_bb, 1.5) || is_aspect(tr_me, p2_bb, 1.5);
        if (fated_BB_merc) {
            double d = std::min(short_arc(tr_me, p1_bb), short_arc(fmod(tr_me + 180.0, 360.0), p1_bb));
            d = std::min(d, std::min(short_arc(tr_me, p2_bb), short_arc(fmod(tr_me + 180.0, 360.0), p2_bb)));
            char buf[128]; snprintf(buf, sizeof(buf), "[Tr.Budha Aspects Bhrigu Bindu (%.1f°)]", d);
            fated_msgs.push_back(string(buf));
        }

        // --- PURE MAJOR GATES ---
        bool meet_A = lagna_on_DK_now && moon_on_UL;
        bool meet_B = (lagna_on_UL || moon_on_UL) && sun_on_7th && super_node_activation;
        bool meet_C = lagna_rashi_DK && (moon_rashi_UL || moon_rashi_supernode);
        
        bool major_comm = (merc_hit && fated_BB_merc);
        
        bool major_meet = meet_A || meet_B;
        if (major_meet && (s1 < 4 || s2 < 3)) major_meet = false; 
        
        bool social_meet = meet_C;
        if (social_meet && (s1 < 2 || s2 < 2)) social_meet = false;

        bool major_fated = major_comm || major_meet || social_meet;

        if (social_meet && !major_meet && !major_comm) {
            if (!lagna_on_DK_now) fated_msgs.push_back("[Tr.Lagna in DK Rashi]");
            if (!moon_on_UL) {
                if (moon_rashi_UL) fated_msgs.push_back("[Tr.Moon in UL Rashi]");
                else if (moon_rashi_supernode) fated_msgs.push_back("[Tr.Moon in SuperNode Rashi]");
            }
        }

        bool structural_pass = false; 

        if (structural_pass || major_fated) {
            
            // --- DAY-LEVEL COOLDOWN ENFORCEMENT ---
            int cur_day = (int)(jd + (p1.location.tz_offset / 24.0));
            if ((cur_day - last_printed_jd) < 7) continue;
            last_printed_jd = cur_day;
            
            int y, m, d; double jut;
            swe_revjul(jd + (p1.location.tz_offset / 24.0), SE_GREG_CAL, &y, &m, &d, &jut);
            
            char date_buf[32]; snprintf(date_buf, sizeof(date_buf), "%02d/%02d/%04d", d, m, y);
            string ds = string(date_buf);

            string env = "Social setting & Work/Network";
            auto get_theme = [&](int rashi, int asc) {
                int hit_house = (rashi - asc + 12) % 12 + 1;
                if (hit_house == 5 || hit_house == 9) return "Creation/Lineage";
                if (hit_house == 1 || hit_house == 7) return "Union/Partnership";
                if (hit_house == 2 || hit_house == 11) return "Family Expand/Gains";
                if (hit_house == 4 || hit_house == 12) return "Foundation/Hospital";
                if (hit_house == 10) return "Status Shift/Career";
                return "Social/Karmic Shift";
            };

            string a1 = get_theme((int)(tr_su/30.0), p1_asc);
            string a2 = get_theme((int)(tr_su/30.0), p2_asc);

            string fated_type = (major_meet || major_comm) ? "🚨 FATED EMERGENCY COMM" : "🤝 SOCIAL / KARMIC MEETING";
            string html_color = (major_meet || major_comm) ? "#e74c3c" : "#f39c12";
            string ansi_color = (major_meet || major_comm) ? "\033[1;31m" : "\033[1;33m";

            double me_prev = const_cast<JyotishaEngine&>(p1).get_planet_lon_on_jd(4, jd - 0.1);
            if (short_arc(tr_me, me_prev) > 0 && fmod(tr_me - me_prev + 360.0, 360.0) > 180.0) {
                fated_msgs.push_back("[Retrograde Budha Return]");
            }

            if (html) {
                printf("<tr><td><b>%s</b></td><td><b style='color:%s;'>P1: %02d/22 pts</b><br><span style='font-size:11px;color:#aaa;'>%s</span></td><td><b style='color:%s;'>P2: %02d/22 pts</b><br><span style='font-size:11px;color:#aaa;'>%s</span></td><td><span style='color:#f1c40f;'>Su:%02d&deg;%s</span><br><span style='color:#ff9ff3;'>Ve:%02d&deg;%s</span></td><td>%s</td><td>%s</td><td>%s</td></tr>\n",
                       ds.c_str(), (s1>=16?"#2ecc71":(s1>=11?"#f1c40f":"#e74c3c")), s1, t1.c_str(), (s2>=16?"#2ecc71":(s2>=11?"#f1c40f":"#e74c3c")), s2, t2.c_str(), 
                       (int)fmod(tr_su, 30.0), get_r_abbr((int)(tr_su/30.0)).c_str(), (int)fmod(tr_ve, 30.0), get_r_abbr((int)(tr_ve/30.0)).c_str(), env.c_str(), a1.c_str(), a2.c_str());
                
                if (comm_score >= 2) {
                    string c_str = ""; for(string s : comm_hits) c_str += s + " ";
                    printf("<tr><td colspan='7' style='padding-left: 20px; color: #3498db;'>&#128222; <b>COMMUNICATION SPIKE (Score %d):</b> %s</td></tr>\n", comm_score, c_str.c_str());
                }
                
                string f_str = ""; for(string s : fated_msgs) f_str += s + " ";
                printf("<tr><td colspan='7' style='padding-left: 20px; color: %s;'><b>%s:</b> %s</td></tr>\n", html_color.c_str(), fated_type.c_str(), f_str.c_str());
                
            } else {
                printf("%-10s | P1: %02d/22 pts | P2: %02d/22 pts | Su:%02d°%-3s Ve:%02d°%-3s | %-30s | %-20s | %-20s\n",
                       ds.c_str(), s1, s2, (int)fmod(tr_su, 30.0), get_r_abbr((int)(tr_su/30.0)).c_str(), (int)fmod(tr_ve, 30.0), get_r_abbr((int)(tr_ve/30.0)).c_str(), env.c_str(), a1.c_str(), a2.c_str());
                printf("           | %-11s | %-11s\n", t1.c_str(), t2.c_str());
                if (comm_score >= 2) {
                    string c_str = ""; for(string s : comm_hits) c_str += s + " ";
                    printf("           | \033[1;36m📞 COMMUNICATION SPIKE (Score %d):\033[0m %s\n", comm_score, c_str.c_str());
                }
                string f_str = ""; for(string s : fated_msgs) f_str += s + " ";
                printf("           | %s%s:\033[0m %s\n", ansi_color.c_str(), fated_type.c_str(), f_str.c_str());
                printf("----------------------------------------------------------------------------------------------------------------------------------------------------------------------\n");
            }
        }
    }
    
    if (last_printed_jd == -9999) {
        if (html) printf("<tr><td colspan='7' style='text-align:center; padding:15px; color:#888;'>No mutual convergence found in this timeframe.</td></tr>\n");
        else printf("No mutual convergence found. The cosmic clocks for these two charts do not align in this timeframe.\n");
    }
    
    if (html) printf("</table>\n");
}
void run_ayush_analysis(JyotishaEngine& p) {
    // Silently calculate necessary data if running standalone
	p.analyze_auspiciousness(p.planet_rashis[0], p.planet_rashis);
    if (!p.av_calculated) p.calculate_ashtakavarga(true);
    
    printf("\n=================================================================================================\n");
    printf("=== ADVANCED AYUSH (LONGEVITY & VITALITY) ANALYSIS MODULE ===\n");
    printf("=================================================================================================\n");
    printf("DISCLAIMER: Classical Ayurdaya calculations evaluate physical vitality and sensitive health windows,\n");
    printf("not exact fatalistic predictions. Modern medicine heavily mitigates these classical algorithms.\n");
    printf("=================================================================================================\n\n");

    int asc_rashi = p.planet_rashis[0];
    
    // --- 1. AYUSH TRIKONA (The Longevity Triangle) ---
    int h1_rashi = asc_rashi;
    int h3_rashi = (asc_rashi + 2) % 12;
    int h8_rashi = (asc_rashi + 7) % 12;
    
    auto get_lord_idx = [&](int rashi) {
        for(int x=1; x<=7; x++) if(string(rashi_lords[rashi]) == p_names_full[x]) return x;
        return 1;
    };

    int l1_idx = get_lord_idx(h1_rashi);
    int l3_idx = get_lord_idx(h3_rashi);
    int l8_idx = get_lord_idx(h8_rashi);
    
    printf("[STEP 1: THE AYUSH TRIKONA (PILLARS OF VITALITY)]\n");
    printf("%-15s | %-10s | %-10s | %-45s\n", "House", "Sign", "Lord", "Vitality Status");
    printf("-------------------------------------------------------------------------------------------------\n");
    
    auto print_trikona_status = [&](string name, int rashi, int l_idx) {
        string status = (p.natal_scores[l_idx] >= 5) ? "Strong (High Life Force)" : 
                        (p.natal_scores[l_idx] >= 0) ? "Stable (Average Vitality)" : "Afflicted (Vulnerable)";
        printf("%-15s | %-10s | %-10s | %-45s\n", name.c_str(), rashi_names[rashi], p_names_full[l_idx], status.c_str());
    };
    
    print_trikona_status("1st (Lagna)", h1_rashi, l1_idx);
    print_trikona_status("3rd (Prana)", h3_rashi, l3_idx);
    print_trikona_status("8th (Ayush)", h8_rashi, l8_idx);
    printf("-------------------------------------------------------------------------------------------------\n\n");

    // --- 2. AYUSH KARAKAS (Significators) ---
    printf("[STEP 2: NATURAL LONGEVITY KARAKAS]\n");
    int sa_score = p.natal_scores[7]; 
    int ju_score = p.natal_scores[5]; 
    
    printf("Saturn (Ayushkaraka) : %s [Score: %d] - Dictates physical endurance and structural longevity.\n", 
           (sa_score >= 0) ? "SUPPORTIVE" : "VULNERABLE", sa_score);
    printf("Jupiter (Jeevakaraka): %s [Score: %d] - Dictates divine protection and recovery from illness.\n", 
           (ju_score >= 0) ? "SUPPORTIVE" : "VULNERABLE", ju_score);
           
    double ju_lon = p.planet_lons[5];
    int ju_rashi = (int)(ju_lon / 30.0);
    int d5 = (ju_rashi + 4) % 12; int d7 = (ju_rashi + 6) % 12; int d9 = (ju_rashi + 8) % 12;
    if (d5 == h8_rashi || d7 == h8_rashi || d9 == h8_rashi) {
        printf(">>> DIVINE SHIELD DETECTED: Jupiter casts a direct protective aspect onto the 8th House!\n");
    }
    printf("\n");

    // --- 3. MATHEMATICAL TRIAYURDAYA (Lifespan Calculations) ---
    printf("[STEP 3: TRIAYURDAYA ESTIMATIONS]\n");
    
    double pindayu_max[8] = {0, 19.0, 25.0, 15.0, 12.0, 15.0, 21.0, 20.0};
    double nisargayu_base[8] = {0, 20.0, 1.0, 2.0, 9.0, 18.0, 20.0, 50.0};

    double total_pindayu = 0;
    double total_nisargayu = 0;
    double total_amsayu = 0;

    for (int i = 1; i <= 7; i++) {
        double deg_in_sign = fmod(p.planet_lons[i], 30.0);
        double fraction = deg_in_sign / 30.0;
        
        double p_years = fraction * pindayu_max[i];
        
        int navamsa_completed = (int)(deg_in_sign / 3.333333);
        double a_years = (navamsa_completed + 1) * 1.5; 
        
        double strength_ratio = std::max(0.5, 1.0 + (p.natal_scores[i] / 20.0)); 
        double n_years = nisargayu_base[i] * strength_ratio;

        if (p.natal_scores[i] <= -5) {
            p_years *= 0.5; a_years *= 0.5; 
        }
        else if (p.natal_scores[i] >= 5) {
            p_years *= 1.5; a_years *= 1.5; 
        }

        total_pindayu += p_years;
        total_amsayu += a_years;
        total_nisargayu += n_years;
    }

    double asc_fraction = fmod(p.planet_lons[0], 30.0) / 30.0;
    total_pindayu += (asc_fraction * 19.0);

    total_pindayu = std::min(total_pindayu, 120.0);
    total_amsayu = std::min(total_amsayu, 120.0);
    total_nisargayu = std::min(total_nisargayu, 120.0);

    printf("%-20s : %.2f Years (Based on Degrees Traversed)\n", "Pindayu Method", total_pindayu);
    printf("%-20s : %.2f Years (Based on D9 Navamsa Positions)\n", "Amsayu Method", total_amsayu);
    printf("%-20s : %.2f Years (Based on Natural/Shadbala Strength)\n", "Nisargayu Method", total_nisargayu);
    printf("-------------------------------------------------------------------------------------------------\n\n");

    // --- 4. ASHTAKAVARGA AYURDAYA (Video Method) ---
    printf("[STEP 4: ASHTAKAVARGA AYURDAYA (SHODHYA PINDA METHOD)]\n");
    printf("-> Evaluated using exact Trikona and Ekadhipatya Shodhana mathematical reductions.\n\n");

    int rasi_gunakara[12] = {7, 10, 8, 4, 10, 5, 7, 8, 9, 5, 11, 12};
    int graha_gunakara[7] = {5, 5, 8, 5, 10, 7, 5}; 
    double total_ashtakavarga_ayush = 0;

    for (int graha = 0; graha < 7; graha++) {
        int bav[12];
        for(int r=0; r<12; r++) bav[r] = p.bav_scores[graha][r];

        // 1. Trikona Shodhana (Trinal Reduction)
        for (int trine = 0; trine < 4; trine++) {
            int t1 = trine, t2 = trine + 4, t3 = trine + 8;
            int v1 = bav[t1], v2 = bav[t2], v3 = bav[t3];
            
            if (v1 == 0 && v2 == 0 && v3 > 0) bav[t3] = 0;
            else if (v1 == 0 && v3 == 0 && v2 > 0) bav[t2] = 0;
            else if (v2 == 0 && v3 == 0 && v1 > 0) bav[t1] = 0;
            else if (v1 > 0 && v2 > 0 && v3 > 0) {
                int min_v = std::min(v1, std::min(v2, v3));
                bav[t1] -= min_v; bav[t2] -= min_v; bav[t3] -= min_v;
            }
        }

        // 2. Ekadhipatya Shodhana (Dual Lordship Reduction)
        int pairs[5][2] = {{0,7}, {1,6}, {2,5}, {8,11}, {9,10}};
        for (int i = 0; i < 5; i++) {
            int s1 = pairs[i][0];
            int s2 = pairs[i][1];
            bool occ1 = false, occ2 = false;
            for(int np=1; np<=7; np++) {
                if (p.planet_rashis[np] == s1) occ1 = true;
                if (p.planet_rashis[np] == s2) occ2 = true;
            }

            if (!occ1 && !occ2) {
                if (bav[s1] == bav[s2]) { bav[s1] = 0; bav[s2] = 0; }
                else { int min_v = std::min(bav[s1], bav[s2]); bav[s1] = min_v; bav[s2] = min_v; }
            } else if (occ1 && !occ2) {
                if (bav[s1] >= bav[s2]) bav[s2] = 0;
                else bav[s2] = bav[s1];
            } else if (!occ1 && occ2) {
                if (bav[s2] >= bav[s1]) bav[s1] = 0;
                else bav[s1] = bav[s2];
            }
        }

        // 3. Calculate Shodhya Pinda (Sum of Multipliers)
        int shodhya_pinda = 0;
        for (int r = 0; r < 12; r++) {
            if (bav[r] > 0) {
                shodhya_pinda += (bav[r] * rasi_gunakara[r]);
                for (int np = 1; np <= 7; np++) {
                    if (p.planet_rashis[np] == r) {
                        shodhya_pinda += (bav[r] * graha_gunakara[np-1]);
                    }
                }
            }
        }

        // 4. Calculate Final Years
        double ayush_years = (shodhya_pinda * 7.0) / 27.0;
        total_ashtakavarga_ayush += ayush_years;
    }

    total_ashtakavarga_ayush = std::min(total_ashtakavarga_ayush, 120.0);
    
    printf("%-20s : %.2f Years (Highly Accurate Post-Reduction Method)\n", "Ashtakavarga Ayush", total_ashtakavarga_ayush);
    printf("-------------------------------------------------------------------------------------------------\n");
    
    double average_ayush = (total_pindayu + total_amsayu + total_nisargayu + total_ashtakavarga_ayush) / 4.0;
    printf("FINAL AGGREGATED AVERAGE : %.2f Years\n", average_ayush);
    printf("-------------------------------------------------------------------------------------------------\n\n");

    // --- 5. MARAKA & VULNERABILITY ANALYSIS ---
    printf("[STEP 5: MARAKA (DEATH-INFLICTING) PLANETS]\n");
    int h2_rashi = (asc_rashi + 1) % 12;
    int h7_rashi = (asc_rashi + 6) % 12;
    int l2_idx = get_lord_idx(h2_rashi);
    int l7_idx = get_lord_idx(h7_rashi);

    printf("Primary Maraka Lord (2nd House): %s\n", p_names_full[l2_idx]);
    printf("Primary Maraka Lord (7th House): %s\n", p_names_full[l7_idx]);
    printf("-> Rule: The Mahadasha or Antardasha of these planets during old age or severe illness marks\n");
    printf("   the highest probability of physical transition. Extreme caution required if Saturn transits here.\n\n");

    // --- 6. FINAL CLASSIFICATION ---
    printf("[FINAL VITALITY CLASSIFICATION]\n");
    string category = "";
    if (average_ayush <= 36.0) category = "ALPAYU (Short Lifespan Tendency - Heavy Medical Mitigation Required)";
    else if (average_ayush <= 72.0) category = "MADHYAYU (Medium Lifespan Tendency - Standard Vulnerabilities)";
    else category = "PURNAYU (Long Lifespan Tendency - Strong Cosmic Protection)";

    printf(">>> CATEGORY: %s\n", category.c_str());
    printf("=================================================================================================\n");
}


// =========================================================================
// HELP MENU DEFINITION
// =========================================================================
void print_help_menu() {
    puts(R"HELP(
========================================================================================================
=== ASTROC — PURE ASTRONOMICAL VEDIC ASTROLOGY ENGINE (LAHIRI AYANAMSA / SWISS EPHEMERIS) ===
========================================================================================================

BASE USAGE:
  ./astroc <YYYY> <MM> <DD> <HH> <Min> <Sec> <City> <Command> [Args...] [Global Flags]
  ./astroc nama-nakshatra                  (Standalone 27-Nakshatra naming syllable table)

GLOBAL FLAGS (can be placed anywhere in the command):
  telugu | --te         Render output in Telugu
  html                  Render output as HTML tables
  savana | --savana     Use 360-day Savana year protocol (default: 365.2564 Sidereal year)
  true_node|--true-node Use True Rahu/Ketu nodes (default: Mean Node)
  --vimsopaka           Append 16-Varga Shodashavarga Vimsopaka Bala debug table
  --d60                 Append D60 Shashtiamsha Deity table

--------------------------------------------------------------------------------------------------------
1. CORE CHART, VARGAS & ANALYSIS
--------------------------------------------------------------------------------------------------------
  all [planet] [D<n>] [Y] [M] [D]
                        Full report: Navatara, Jaimini Karakas/Yogi, Muhurat, Panchang, Shadbala,
                        Bhava Bala, Graha Drishti, 17 Vargas, Ashtakavarga, 6-Layer Dasha, Rasi UI,
                        8-Step Auspiciousness Matrix & D1 Fate.
                        (Passing trailing args also runs the Precision Varga Transit Scanner.)
  analyze [D1|D9|...]   Detailed chart & 8-Step Auspiciousness analysis (default: D1)
  kp                    Krishnamurti Paddhati (KP) cusps & sub-lords
  vimsopaka             Standalone 16-Varga Vimsopaka Bala breakdown
  d60                   Standalone D60 Shashtiamsha Deity table
  nama-nakshatra        Native's Moon Pada Nama Akshara & core persona
  progeny [male|female] Progeny / Saptamsha (D7) analysis
  age_gap [male|female] Spouse age-gap analysis
  ayush                 Longevity (Ayush) analysis
  full_report [Name] [Male|Female]
                        Generate print-to-PDF HTML comprehensive report
  json                  Export chart, Ashtakavarga & 8-Step Matrix as JSON

--------------------------------------------------------------------------------------------------------
2. DASHAS, DAILY PANCHANG, TRANSITS & ANNUAL
--------------------------------------------------------------------------------------------------------
  dasha                 Interactive Vimshottari Dasha explorer
  dasha all             Export complete Dasha tree to CSV
  dasha <Y> <M> <D> [H M S | H:M:S]
                        6-Level Dasha (Maha -> Deha) + Muhurat/Panchang for target date/time
  deha [Y M D [H M S]]  Full-day Deha Dasha timeline (defaults to today)
  daily [Y M D]         Muhurat, Panchang transitions, Daily Lagnas & Daily Horas
  panchang [Y M D [H M S]]
                        Exact Panchang for target moment (defaults to current clock)
  lagna [Y M D [H M S]] Live Lagna dashboard for target moment (defaults to current clock)
  transit [Y M D [H M S]]
                        Gochar transit report (defaults to current clock)
  timeline <planet> <Y> [padas]
                        Full-year Rashi/Nakshatra transit log ('padas' adds Pada-level transitions)
  conjunction [Y] [--moon]
                        Pure sky planetary conjunctions in a year ('--moon' includes Moon)
  tithi <Y>             Annual Tithi Return (Tithi Pravesha) exact timestamp
  annual <Y>            Varsha Kundali (Annual Tithi Return chart + analysis)
  alert [Y1] [Y2]       Transit / Dasha alert scanner

--------------------------------------------------------------------------------------------------------
3. MUHURAT SCANNER & LAGNA-SWEEPING FD ENGINE
--------------------------------------------------------------------------------------------------------
  muhurat <event> <Y> <M> [D] [24h]
                        Events: marriage (vivaha), house (griha), vehicle (vahana),
                                electronics (tv), gold (jewelry),
                                fd (deposit | fixed_deposit | investment | savings)

  [FD ENGINE SPECIFICS — 'muhurat fd']
    * Sweeps minute-by-minute across actual rising Lagnas for your exact city coordinates.
    * Hard-blocks: Rahu Kaal, Yamaganda, Gulika Kaal, Dushta Muhurta, Ratri Gulika, Tue/Sat/Sun,
      Rikta Tithis/Amavasya, Vipat/Pratyak/Vadha Tara, Ashtama Chandra, Non-Benefic Hora,
      and ANY Lagna with an occupied 8th House (Ashtama Shuddhi) or malefic in 5H/9H.
    * Grades windows as PURE (5/8/9 Empty, Yellow) vs GOOD (8H Empty, Cyan), tagging [Fixed-FD]
      and [Movable] Lagnas.
    * Month scan ('Y M') scans Daytime (Sunrise-Sunset); append '24h' (or 'allday') for 24h online FD.
    * Single-day scan ('Y M D' or auto-tab 'Y M D H M S') auto-scans full 24h with Kaala summary.

--------------------------------------------------------------------------------------------------------
4. DEGREE TRANSIT & MULTI-TARGET OVERLAP SUITE ('degree')
--------------------------------------------------------------------------------------------------------
  [A] SINGLE PLANET -> RASHI / NATAL PLANET / ALL
      degree <planet> <sign> [Y] [M] [D] [aspects] [sort=time|planet]
      degree <planet> <natal_planet> [Y] [M] [D] [aspects] [sort=time|planet]
      degree <planet> all [Y] [M] [D] [aspects] [sort=time|planet]
      degree all <Y> [M] [D] [aspects] [sort=time|planet]
      degree all <sign|natal_planet> [Y] [M] [D] [aspects] [sort=time|planet]

  [B] EXACT DEGREE (DMS) SEARCH — SINGLE & DUAL
      degree <planet|all> <sign> <deg> <min> <sec> <Y> [M] [D]
      degree <p1> <s1> <d1> <m1> <sec1> <p2> <s2> <d2> <m2> <sec2> <Y> [M]

  [C] MULTI-TARGET (2, 3, OR N-PLANET) SIMULTANEOUS OVERLAP
      degree <p1> <target1> <p2> <target2> [<p3> <target3> ...]
             [Y | Y1 Y2 | Y1-Y2 | Y M] [aspects] [mutual] [orb | orb=<deg>]

      Targets : <target> can be ANY Rashi (mesha, tula, ...) OR Natal Planet/Lagna (sun, moon,
                mangal, budha, guru, shukra, shani, rahu, ketu, lagna). Mix freely!
      Scope   : Single year (2026), single month (2023 5), or year range (2023 2030 or 2023-2030).
      Flags   :
        aspects | aspect | drishti
                Match Transit -> Natal Vedic Graha Drishti (4/8 Mars, 5/9 Jup/Nodes, 3/10 Sat, 7 All).
                Automatically prints compact ±2° exact orb peak sub-windows for Natal targets.
        mutual | reverse
                Implies 'aspects' AND includes reverse Natal -> Transit special aspects (N-10th->T etc.).
        orb     Strict simultaneous ±2.0° orb filter (2° left & 2° right around exact Natal degree).
        orb=<d> Custom strict orb radius (e.g., orb=1 gives 1° left & 1° right = 2° total span;
                orb=1.5, orb=3, etc.). Displays Peak Time and tightest MaxSep.

--------------------------------------------------------------------------------------------------------
5. MULTI-PLANET EXACT RETURN / RESONANCE SCANNER ('return')
--------------------------------------------------------------------------------------------------------
  return <Y1> [Y2 | M] [orb=<deg>] [min=<n>] [exclude=p1,p2 | -p1 -p2] [sort=count|time]
  (Aliases: 'returns', 'resonance' | Hyphen range supported: 'return 2020-2030 ...')

  * Finds exact dates/times when 2+, 3+, ... planets simultaneously return to the EXACT SAME Rashi
    and within ±orb degrees of their position at the base date/time (Lagna excluded automatically).
  * Rahu & Ketu are locked 180° apart and count as 1 independent axis (Ra/Ke) when both are active.
  * Options:
      orb=<deg>          Left & right orb radius in degrees (default: 2.0)
      min=<n>            Minimum simultaneous independent planet matches (default: 2)
      exclude=ravi,moon  Exclude planets via CSV ('excl=', 'no=') OR shorthand ('-ravi -moon')
      sort=count|time    Group ascending by match count 2, 3, 4... (default) or chronological

--------------------------------------------------------------------------------------------------------
6. SYNASTRY, COLLISIONS & LIFE-EVENT PREDICTORS
--------------------------------------------------------------------------------------------------------
  collision <planet> [D<n>] <Y> [M] [D]
                        Single-chart transit collision scanner
  collision <Y2> <M2> <D2> <H2> <Min2> <S2> <City2> [D9|both] [P1|P2] [Y | Y1 Y2 | Y M D [Y2]]
                        Synastry overlays & Rashi midpoints (D1 default, 'D9' Navamsha, or 'both';
                        'P1' = P1->P2 only, 'P2' = P2->P1 only) + Cross-Transit Destiny Sweeper
  match <Y2> <M2> <D2> <H2> <Min2> <S2> <City2> [M|F M|F]
                        Ashtakoota & directional synastry compatibility
  match_predict <StartY> <EndY> <Y2> <M2> <D2> <H2> <Min2> <S2> <City2> [M|F M|F]
                        Joint synastry event window predictor
  predict <StartY> <EndY> [male|female]   Marriage timing predictor
  job <StartY> <EndY>                     Career / Job milestone predictor
  business <StartY> <EndY>                Business / Enterprise predictor
  study <StartY> <EndY>                   Education / Study milestone predictor

--------------------------------------------------------------------------------------------------------
7. QUICK EXAMPLES
--------------------------------------------------------------------------------------------------------
  # Full natal chart + Shadbala/Bhava Bala + 8-Step Matrix
  ./astroc 1981 7 29 12 3 26 bitragunta all

  # FD Muhurat: single-day 24h scan vs full-month daytime scan vs full-month 24h scan
  ./astroc 1981 7 29 12 3 26 bitragunta muhurat fd 2026 11 25
  ./astroc 1981 7 29 12 3 26 bitragunta muhurat fd 2026 11
  ./astroc 1981 7 29 12 3 26 bitragunta muhurat fd 2026 11 24h

  # Multi-planet degree overlap: 2-planet year range + aspects + ±1.5° orb
  ./astroc 1981 7 29 12 3 26 bitragunta degree rahu shukra ketu mangal 2023-2030 aspects orb=1.5

  # Multi-planet degree overlap: 3-planet mixed Natal + Rashi with mutual reverse aspects
  ./astroc 1981 7 29 12 3 26 bitragunta degree guru moon rahu moon mangal lagna 2026 aspects
  ./astroc 1981 7 29 12 3 26 bitragunta degree guru shani moon guru 2025 mutual orb

  # Exact same-Rashi/same-degree planetary returns across 2024-2035 (excluding Ravi & Moon)
  ./astroc 2023 2 22 20 30 0 nellore return 2024 2035 orb=1.5 exclude=ravi,moon sort=time
  ./astroc 1981 7 29 12 3 26 bitragunta return 2025-2035 orb=1 -ravi -moon min=2
========================================================================================================
)HELP");
}


// =========================================================================
// MAIN COMMAND LINE PARSER
// =========================================================================

int main(int argc, char *argv[]) {
    // --- FLAG INTERCEPTOR ---
    bool telugu_ui = false;
    bool html_ui = false;
    bool use_savana = false;
    bool use_true_node = false;
    bool flag_vimsopaka = false;
    bool flag_d60 = false;
    vector<char*> clean_args;
    clean_args.push_back(argv[0]);
    
    for (int i = 1; i < argc; i++) {
        if (strcasecmp(argv[i], "telugu") == 0 || strcasecmp(argv[i], "--te") == 0) {
            telugu_ui = true;
        } else if (strcasecmp(argv[i], "html") == 0) {
            html_ui = true; 
        } else if (strcasecmp(argv[i], "savana") == 0 || strcasecmp(argv[i], "--savana") == 0) {
            use_savana = true; 
        } else if (strcasecmp(argv[i], "true_node") == 0 || strcasecmp(argv[i], "--true-node") == 0) {
            use_true_node = true;
        } else if (strcasecmp(argv[i], "--vimsopaka") == 0 || strcasecmp(argv[i], "--vim-debug") == 0) {
            flag_vimsopaka = true;
        } else if (strcasecmp(argv[i], "--d60") == 0 || strcasecmp(argv[i], "--d60-deities") == 0) {
            flag_d60 = true;
        } else {
            clean_args.push_back(argv[i]);
        }
    }
    
    int clean_argc = clean_args.size();
    char** clean_argv = clean_args.data();

    // 1. Standalone Table Catch (Prints without needing a date)
    if (clean_argc == 2 && strcasecmp(clean_argv[1], "nama-nakshatra") == 0) {
        printf("\n=== NAMA NAKSHATRA (STARTING LETTERS FOR NAMING) ===\n");
        printf("--------------------------------------------------------------------------------\n");
        printf("%-18s | %-10s | %-10s | %-10s | %-10s\n", "Nakshatra", "Pada 1", "Pada 2", "Pada 3", "Pada 4");
        printf("--------------------------------------------------------------------------------\n");
        for (int i = 0; i < 27; i++) {
            printf("%-18s | %-10s | %-10s | %-10s | %-10s\n",
                   nak_names[i], nama_aksharas[i][0], nama_aksharas[i][1], nama_aksharas[i][2], nama_aksharas[i][3]);
        }
        printf("--------------------------------------------------------------------------------\n\n");
        return 0;
    }

    // 2. Help Menu Catch
    if (clean_argc < 8) { print_help_menu(); return 1; }
    
    // 2. Parse Base Chart Requirements (These are mandatory for all commands)
    int year = stoi(clean_argv[1]), month = stoi(clean_argv[2]), day = stoi(clean_argv[3]);
    int hour = stoi(clean_argv[4]), minute = stoi(clean_argv[5]), second = stoi(clean_argv[6]);
    string target_city = clean_argv[7];

    auto it = find_if(city_db.begin(), city_db.end(), [&](const City& c) { return strcasecmp(c.name.c_str(), target_city.c_str()) == 0; });
    if (it == city_db.end()) { printf("Error: City '%s' not found.\n", target_city.c_str()); return 1; }

    // 3. Pre-Parse JSON Mode Flag (Needs to be passed to engine)
    bool json_mode = false;
    if (clean_argc >= 9 && strcasecmp(clean_argv[8], "json") == 0) json_mode = true;

    // 4. Initialize Core Engine (Global Access for all commands)
	JyotishaEngine engine(year, month, day, hour, minute, second, *it, json_mode, telugu_ui, html_ui, use_savana, use_true_node);
    engine.vimsopaka_debug = flag_vimsopaka;
    engine.d60_deity_mode  = flag_d60;
    // We run calculate_chart() here because 99% of commands rely on the Natal arrays being populated!
    engine.calculate_chart(); 

    // ========================================================
    // 5. COMMAND ROUTING
    // ========================================================
    if (clean_argc >= 9) {
        string cmd = clean_argv[8];
        
        // Command variables
        int t_year = 0, t_month = 0, t_day = 0;
        int t_hour = 12, t_min = 0, t_sec = 0; 
        bool time_provided = false;

        auto parse_target_time = [&](int start_idx) {
            if (clean_argc >= start_idx + 1) {
                string t_str = clean_argv[start_idx];
                if (t_str.find(':') != string::npos) {
                    sscanf(t_str.c_str(), "%d:%d:%d", &t_hour, &t_min, &t_sec); time_provided = true;
                } else if (clean_argc >= start_idx + 3) {
                    t_hour = stoi(clean_argv[start_idx]); t_min = stoi(clean_argv[start_idx+1]); t_sec = stoi(clean_argv[start_idx+2]); time_provided = true;
                }
            }
        };

        if (strcasecmp(cmd.c_str(), "json") == 0) {
            engine.calculate_ashtakavarga(true);
            engine.analyze_auspiciousness(engine.planet_rashis[0], engine.planet_rashis);
            engine.export_web_json(year, month, day); 
            printf("\n"); fflush(stdout); 
            return 0;
        }
        else if (strcasecmp(cmd.c_str(), "web_natal") == 0) {
            engine.user_name = (clean_argc > 9) ? clean_argv[9] : "Guest";
            engine.user_gender = (clean_argc > 10) ? clean_argv[10] : "Not Specified";
            engine.html_mode = html_ui; 
            
            // 1. Print Standard Birth Chart UI
            engine.print_birth_chart_ui(); 
            
            // 2. Print Ashtakavarga Table
            engine.calculate_ashtakavarga(false); 

            // 3. Print Shadbala (Now Natively HTML formatted!)
            int v_lord = -1, m_lord = -1;
			engine.calculate_muhurat(year, month, day, false);
            engine.calculate_varsha_masa(v_lord, m_lord);
            
            ShadbalaEngine::calculate(engine.lagna_lon, engine.planet_lons, engine.moon_lon, engine.tjd_ut, 
                                      engine.local_hour_decimal, engine.sunrise_hour_decimal, engine.sunset_hour_decimal, 
                                      engine.current_weekday, v_lord, m_lord, false, html_ui, telugu_ui, engine.json_output);

            printf("\n"); fflush(stdout); 
            return 0; 
        }
        else if (strcasecmp(cmd.c_str(), "web_general") == 0) {
            // General Tab is strictly for Predictive Text! No tables here.
            engine.analyze_chart("D1",true); 
            printf("\n"); fflush(stdout); 
            return 0;
        }
        else if (strcasecmp(cmd.c_str(), "web_dasha") == 0) {
            engine.calculate_ashtakavarga(true); 
            engine.analyze_auspiciousness(engine.planet_rashis[0], engine.planet_rashis);
            engine.calculate_dasha_balance();
            engine.print_dasha_web(); 

            if (engine.html_mode) {
                time_t t = time(nullptr); tm* now_utc = gmtime(&t);
                double ut_dec = now_utc->tm_hour + (now_utc->tm_min / 60.0) + (now_utc->tm_sec / 3600.0);
                double current_jd = swe_julday(now_utc->tm_year + 1900, now_utc->tm_mon + 1, now_utc->tm_mday, ut_dec, SE_GREG_CAL);
                engine.print_dasha_tables_html(current_jd);
            }
            printf("\n"); fflush(stdout); 
            return 0;
        }
        else if (strcasecmp(cmd.c_str(), "web_dosha") == 0) {
            engine.analyze_doshas(engine.planet_rashis, engine.planet_rashis[0]);
            printf("\n"); fflush(stdout); 
            return 0;
        }
        else if (strcasecmp(cmd.c_str(), "web_transit") == 0) {
            if (clean_argc >= 12) { 
                t_year = stoi(clean_argv[9]); t_month = stoi(clean_argv[10]); t_day = stoi(clean_argv[11]); parse_target_time(12);
                engine.calculate_transits(t_year, t_month, t_day, t_hour, t_min, t_sec, false, true); 
            }
            printf("\n"); fflush(stdout); 
            return 0;
        }
        else if (strcasecmp(cmd.c_str(), "web_progeny") == 0 || strcasecmp(cmd.c_str(), "progeny") == 0) {
            bool is_female = false;
            bool gender_provided = false;
            if (clean_argc >= 10) {
                if (strcasecmp(clean_argv[9], "female") == 0 || strcasecmp(clean_argv[9], "f") == 0 || strcasecmp(clean_argv[9], "wife") == 0) {
                    is_female = true; gender_provided = true;
                } else if (strcasecmp(clean_argv[9], "male") == 0 || strcasecmp(clean_argv[9], "m") == 0 || strcasecmp(clean_argv[9], "husband") == 0) {
                    is_female = false; gender_provided = true;
                }
            }
            engine.analyze_progeny(is_female, gender_provided);
            printf("\n"); fflush(stdout); 
            return 0;
        }
		else if (strcasecmp(cmd.c_str(), "web_age_gap") == 0 || strcasecmp(cmd.c_str(), "age_gap") == 0) {
            bool is_female = false;
            bool gender_provided = false;
            if (clean_argc >= 10) {
                for (int k = 9; k < clean_argc; k++) {
                    if (strcasecmp(clean_argv[k], "female") == 0 || strcasecmp(clean_argv[k], "f") == 0 || strcasecmp(clean_argv[k], "wife") == 0) {
                        is_female = true; gender_provided = true; break;
                    } else if (strcasecmp(clean_argv[k], "male") == 0 || strcasecmp(clean_argv[k], "m") == 0 || strcasecmp(clean_argv[k], "husband") == 0) {
                        is_female = false; gender_provided = true; break;
                    }
                }
            }
            engine.analyze_spouse_age_gap(is_female, gender_provided);
            printf("\n"); fflush(stdout);
            return 0;
        }
		else if (strcasecmp(cmd.c_str(), "nama-nakshatra") == 0) {
            engine.print_specific_nama();
            printf("\n"); fflush(stdout); 
            return 0;
        }
        // =========================================================================
        // NEW: FULL REPORT GENERATOR (PRINT-TO-PDF CAPABLE)
        // =========================================================================
        else if (strcasecmp(cmd.c_str(), "full_report") == 0) {
            engine.html_mode = true;
            engine.user_name = (clean_argc > 9) ? clean_argv[9] : "User";
            string gender = (clean_argc > 10) ? clean_argv[10] : "Male";
            bool is_female = (strcasecmp(gender.c_str(), "Female") == 0 || strcasecmp(gender.c_str(), "F") == 0);

            printf("<!DOCTYPE html>\n<html lang=\"en\">\n<head>\n<meta charset=\"UTF-8\">\n");
            printf("<title>Astrology Report - %s</title>\n", engine.user_name.c_str());
            printf("<style>\n");
            // Screen styles (Dark Mode)
            printf("body { background: #121212; color: #e0e0e0; font-family: 'Segoe UI', Tahoma, Geneva, Verdana, sans-serif; padding: 40px; max-width: 1000px; margin: auto; }\n");
            printf("h1, h2, h3, h4 { color: #f39c12; }\n");
            printf(".data-table { width: 100%%; border-collapse: collapse; margin-bottom: 20px; }\n");
            printf(".data-table th, .data-table td { border: 1px solid #444; padding: 10px; text-align: left; }\n");
            printf(".data-table th { background: #2a2a35; }\n");
            printf(".rasi-table { width: 100%%; border-collapse: collapse; margin-bottom: 20px; }\n");
            printf(".rasi-table td { border: 1px solid #444; width: 25%%; height: 100px; padding: 5px; vertical-align: top; }\n");
            printf(".rasi-center { text-align: center; vertical-align: middle !important; color: #888; font-size: 1.5em; }\n");
            
            // Print styles (Light Mode for A4 PDF Generation)
            // Print styles (Light Mode for A4 PDF Generation)
            printf("@media print {\n");
            printf("  body { background: #fff; padding: 0; }\n");
            
            // --- THE FIX: Force all text tags to solid black to override inline dark-mode greys ---
            printf("  body, p, span, div, td, th, h1, h2, h3, h4, b, i, ul, li { color: #000 !important; }\n");
            
            printf("  h1, h2, h3, h4 { page-break-after: avoid; }\n");
            printf("  .data-table th, .data-table td, .rasi-table td { border: 1px solid #000 !important; }\n");
            printf("  .data-table th { background: #eee !important; -webkit-print-color-adjust: exact; }\n");
            printf("  div { page-break-inside: avoid; }\n");
            printf("}\n");
            printf("</style>\n</head>\n<body>\n");

            if (engine.telugu_mode) {
                printf("<h1 style='text-align:center; border-bottom:2px solid #f39c12; padding-bottom:10px;'>సంపూర్ణ జ్యోతిష్య నివేదిక</h1>\n");
                printf("<h3 style='text-align:center; color:#888; margin-top:-15px;'>జాతకుడు/జాతకురాలు: %s</h3>\n", engine.user_name.c_str());
            } else {
                printf("<h1 style='text-align:center; border-bottom:2px solid #f39c12; padding-bottom:10px;'>Vedic Astrology Comprehensive Report</h1>\n");
                printf("<h3 style='text-align:center; color:#888; margin-top:-15px;'>Generated for: %s</h3>\n", engine.user_name.c_str());
            }

            // Run all tabs sequentially
            engine.print_birth_chart_ui(); 
            engine.analyze_chart("D1", true); 
            
            engine.calculate_dasha_balance();
            engine.print_dasha_web();
            
            time_t t = time(nullptr); tm* now = gmtime(&t);
            engine.calculate_transits(now->tm_year + 1900, now->tm_mon + 1, now->tm_mday, 12, 0, 0, true, true);
            
            engine.analyze_doshas(engine.planet_rashis, engine.planet_rashis[0]);
            engine.analyze_spouse_age_gap(is_female, true);
            engine.analyze_progeny(is_female, true);

            printf("</body>\n</html>\n");
            fflush(stdout); 
            return 0;
        }

        // --- RESTORED ORIGINAL CLI COMMANDS & WEB ALIASES ---
		else if (strcasecmp(cmd.c_str(), "kp") == 0) {
            engine.calculate_kp(); 
            printf("\n"); fflush(stdout); 
            return 0; 
        }
        else if (strcasecmp(cmd.c_str(), "vimsopaka") == 0) {
            engine.print_vimsopaka_shodashavarga_debug(engine.planet_rashis);
            printf("\n"); fflush(stdout);
            return 0;
        }
        else if (strcasecmp(cmd.c_str(), "d60") == 0) {
            engine.print_d60_deity_table();
            printf("\n"); fflush(stdout);
            return 0;
        }
        else if (strcasecmp(cmd.c_str(), "analyze") == 0) {
            string varga = "D1"; if (clean_argc >= 10) varga = clean_argv[9];
            engine.analyze_chart(varga,false); 
            printf("\n"); fflush(stdout); 
            return 0;
        }
        else if (strcasecmp(cmd.c_str(), "collision") == 0) {
            if (clean_argc >= 10) {
                // If 9th arg starts with a digit, it's Chart 2 Year -> Synastry mode!
                if (isdigit(static_cast<unsigned char>(clean_argv[9][0]))) {
                    if (clean_argc >= 16) {
                        int m_y = stoi(clean_argv[9]), m_m = stoi(clean_argv[10]), m_d = stoi(clean_argv[11]);
                        int m_h = stoi(clean_argv[12]), m_min = stoi(clean_argv[13]), m_s = stoi(clean_argv[14]);
                        string m_city = clean_argv[15];

                        auto it2 = find_if(city_db.begin(), city_db.end(), [&](const City& c) {
                            return strcasecmp(c.name.c_str(), m_city.c_str()) == 0;
                        });
                        if (it2 == city_db.end()) { printf("Error: Person 2 City '%s' not found.\n", m_city.c_str()); return 1; }

                        JyotishaEngine p2_engine(m_y, m_m, m_d, m_h, m_min, m_s, *it2, json_mode, telugu_ui, html_ui, use_savana, use_true_node);
                        p2_engine.calculate_chart();

                        // Parse optional D1/D9/both + P1/P2 direction flags + trailing numeric timeframe parameters
                        bool req_d1 = false, req_d9 = false;
                        bool req_p1 = false, req_p2 = false;
                        vector<int> time_nums;

                        for (int i = 16; i < clean_argc; i++) {
                            string tok = clean_argv[i];
                            if (strcasecmp(tok.c_str(), "d9") == 0 || strcasecmp(tok.c_str(), "--d9") == 0 ||
                                strcasecmp(tok.c_str(), "navamsha") == 0 || strcasecmp(tok.c_str(), "navamsa") == 0) {
                                req_d9 = true;
                            } else if (strcasecmp(tok.c_str(), "d1") == 0 || strcasecmp(tok.c_str(), "--d1") == 0) {
                                req_d1 = true;
                            } else if (strcasecmp(tok.c_str(), "both") == 0 || strcasecmp(tok.c_str(), "d1+d9") == 0 ||
                                       strcasecmp(tok.c_str(), "all") == 0) {
                                req_d1 = true; req_d9 = true;
                            } else if (strcasecmp(tok.c_str(), "p1") == 0 || strcasecmp(tok.c_str(), "--p1") == 0 ||
                                       strcasecmp(tok.c_str(), "p1->p2") == 0) {
                                req_p1 = true;
                            } else if (strcasecmp(tok.c_str(), "p2") == 0 || strcasecmp(tok.c_str(), "--p2") == 0 ||
                                       strcasecmp(tok.c_str(), "p2->p1") == 0) {
                                req_p2 = true;
                            } else if (!tok.empty() && isdigit(static_cast<unsigned char>(tok[0]))) {
                                time_nums.push_back(stoi(tok));
                            }
                        }
                        if (!req_d1 && !req_d9) req_d1 = true; // Default: D1 only

                        int dir_mode = 0; // 0 = Both, 1 = P1 -> P2 only, 2 = P2 -> P1 only
                        if (req_p1 && !req_p2) dir_mode = 1;
                        else if (req_p2 && !req_p1) dir_mode = 2;

                        int s_year = 0, s_month = 0, s_day = 0, e_year = 0;
                        bool has_timeframe = !time_nums.empty();

                        if (time_nums.size() == 1) {
                            s_year = time_nums[0];
                        } else if (time_nums.size() == 2) {
                            s_year = time_nums[0];
                            if (time_nums[1] > 1000) e_year = time_nums[1];
                            else s_month = time_nums[1];
                        } else if (time_nums.size() >= 3) {
                            s_year  = time_nums[0];
                            s_month = time_nums[1];
                            s_day   = time_nums[2];
                            if (time_nums.size() >= 4) e_year = time_nums[3];
                        }

                        if (has_timeframe) {
                            string timeframe = "Target Tracking Horizon: ";
                            for (size_t k = 0; k < time_nums.size(); k++) {
                                timeframe += to_string(time_nums[k]);
                                if (k + 1 < time_nums.size()) timeframe += " ";
                            }
                            if (html_ui) printf("<p style='color:#f1c40f; font-weight:bold; margin-top:20px; margin-bottom:0;'>%s</p>", timeframe.c_str());
                            else         printf("\n[%s]\n", timeframe.c_str());
                        }

                        if (req_d1) calculate_synastry_collisions(engine, p2_engine, s_year, s_month, s_day, e_year, has_timeframe, 1, dir_mode);
                        if (req_d9) calculate_synastry_collisions(engine, p2_engine, s_year, s_month, s_day, e_year, has_timeframe, 9, dir_mode);
                    } else {
                        printf("Error: Synastry collision requires Person 2 details.\n");
                        printf("Usage: collision <Y2> <M2> <D2> <H2> <Min2> <S2> <City2> [D9|both] [P1|P2] [Target Year/Range]\n");
                    }
					
                } else {
                    // It's a word (e.g., "sun", "jupiter"), so run the original Single Chart Transit Collision
                    string col_planet = clean_argv[9];
                    int v_num = 1;
                    int arg_idx = 10;
                    
                    if (clean_argc > arg_idx && toupper(clean_argv[arg_idx][0]) == 'D') {
                        string v_str = clean_argv[arg_idx++];
                        v_num = stoi(v_str.substr(1));
                    }
                    
                    bool col_year_only = false, col_month_only = false;
                    if (clean_argc == arg_idx + 1) { t_year = stoi(clean_argv[arg_idx]); col_year_only = true; }
                    else if (clean_argc == arg_idx + 2) { t_year = stoi(clean_argv[arg_idx]); t_month = stoi(clean_argv[arg_idx+1]); col_month_only = true; }
                    else if (clean_argc >= arg_idx + 3) { t_year = stoi(clean_argv[arg_idx]); t_month = stoi(clean_argv[arg_idx+1]); t_day = stoi(clean_argv[arg_idx+2]); }
                    
                    engine.calculate_collisions(col_planet, t_year, t_month, t_day, col_year_only, col_month_only, v_num); 
                }
            } else print_help_menu();
            
            printf("\n"); fflush(stdout); 
            return 0;
        }
		else if (strcasecmp(cmd.c_str(), "daily") == 0) {
            if (clean_argc >= 12) { t_year = stoi(clean_argv[9]); t_month = stoi(clean_argv[10]); t_day = stoi(clean_argv[11]); }
            else { t_year = year; t_month = month; t_day = day; }
            engine.calculate_muhurat(t_year, t_month, t_day, true);
            engine.calculate_daily_panchang_transitions(t_year, t_month, t_day);
            engine.calculate_daily_lagnas(t_year, t_month, t_day); 
            engine.calculate_daily_horas(t_year, t_month, t_day); 
            printf("\n"); fflush(stdout); 
            return 0;
        }
		else if (strcasecmp(cmd.c_str(), "panchang") == 0) {
            if (clean_argc >= 12) { 
                t_year = stoi(clean_argv[9]); t_month = stoi(clean_argv[10]); t_day = stoi(clean_argv[11]); 
                parse_target_time(12); // Defaults to 12:00:00 noon if exact time isn't passed
                engine.calculate_target_panchang(t_year, t_month, t_day, t_hour, t_min, t_sec, false);
            } else {
                // If no date is passed, use the current system date & time
                engine.calculate_target_panchang(0, 0, 0, 0, 0, 0, true);
            }
            printf("\n"); fflush(stdout); 
            return 0;
        }
        else if (strcasecmp(cmd.c_str(), "lagna") == 0) {
            if (clean_argc >= 12) { 
                t_year = stoi(clean_argv[9]); t_month = stoi(clean_argv[10]); t_day = stoi(clean_argv[11]); 
                parse_target_time(12);
                engine.display_lagna_dashboard(t_year, t_month, t_day, t_hour, t_min, t_sec, false);
            } else {
                engine.display_lagna_dashboard(0, 0, 0, 0, 0, 0, true);
            }
            printf("\n"); fflush(stdout); 
            return 0;
        }
		else if (strcasecmp(cmd.c_str(), "dasha") == 0) {
            if (clean_argc >= 10 && strcasecmp(clean_argv[9], "all") == 0) engine.export_all_dashas_csv();
            else if (clean_argc >= 12) { 
                t_year = stoi(clean_argv[9]); t_month = stoi(clean_argv[10]); t_day = stoi(clean_argv[11]); parse_target_time(12);
                engine.calculate_muhurat(t_year, t_month, t_day, true);
                engine.calculate_daily_panchang_transitions(t_year, t_month, t_day);
                engine.calculate_6_level_dasha_target(t_year, t_month, t_day, t_hour, t_min, t_sec, false);
            }
            else { engine.calculate_dasha_balance(); engine.interactive_dasha(); }
            printf("\n"); fflush(stdout); 
            return 0;
        }
        else if (strcasecmp(cmd.c_str(), "deha") == 0) {
            if (clean_argc >= 12) { 
                t_year = stoi(clean_argv[9]); t_month = stoi(clean_argv[10]); t_day = stoi(clean_argv[11]); parse_target_time(12);
                engine.calculate_muhurat(t_year, t_month, t_day, true);
                engine.calculate_daily_panchang_transitions(t_year, t_month, t_day);
                engine.calculate_daily_dehas(t_year, t_month, t_day, t_hour, t_min, t_sec, false, time_provided);
            } else {
                time_t t = time(nullptr); tm* now = localtime(&t);
                engine.calculate_muhurat(now->tm_year + 1900, now->tm_mon + 1, now->tm_mday, true);
                engine.calculate_daily_panchang_transitions(now->tm_year + 1900, now->tm_mon + 1, now->tm_mday);
                engine.calculate_daily_dehas(0, 0, 0, 0, 0, 0, true, false);
            }
            printf("\n"); fflush(stdout); 
            return 0;
        }
        else if (strcasecmp(cmd.c_str(), "transit") == 0) {
            if (clean_argc >= 12) { 
                t_year = stoi(clean_argv[9]); t_month = stoi(clean_argv[10]); t_day = stoi(clean_argv[11]); parse_target_time(12);
                engine.calculate_muhurat(t_year, t_month, t_day, true);
                engine.calculate_daily_panchang_transitions(t_year, t_month, t_day);
                engine.calculate_transits(t_year, t_month, t_day, t_hour, t_min, t_sec, false, false); 
            } else {
                time_t t = time(nullptr); tm* now = localtime(&t);
                engine.calculate_muhurat(now->tm_year + 1900, now->tm_mon + 1, now->tm_mday, true);
                engine.calculate_daily_panchang_transitions(now->tm_year + 1900, now->tm_mon + 1, now->tm_mday);
                engine.calculate_transits(0, 0, 0, 0, 0, 0, true, false);
            }
            printf("\n"); fflush(stdout); 
            return 0;
        }

		else if (strcasecmp(cmd.c_str(), "degree") == 0) {
            bool include_aspects = false;
            bool include_mutual  = false;
            double orb_limit     = -1.0; // -1 = full Rashi/Aspect + automatic ±2° sub-windows; >0 = strict orb filter
            string sort_type     = "time";
            vector<string> deg_pos_args;

            // Strip keyword flags first so flag placement never triggers stoi() errors
            for (int k = 9; k < clean_argc; k++) {
                string a = clean_argv[k];
                if (strcasecmp(a.c_str(), "aspects") == 0 ||
                    strcasecmp(a.c_str(), "aspect")  == 0 ||
                    strcasecmp(a.c_str(), "drishti") == 0) {
                    include_aspects = true;
                } else if (strcasecmp(a.c_str(), "mutual") == 0 ||
                           strcasecmp(a.c_str(), "reverse") == 0) {
                    include_mutual  = true;
                    include_aspects = true;
                } else if (strcasecmp(a.c_str(), "orb") == 0) {
                    orb_limit = 2.0;
                } else if (a.size() > 4 && strncasecmp(a.c_str(), "orb=", 4) == 0) {
                    try {
                        double v = stod(a.substr(4));
                        if (v > 0.0 && v <= 30.0) orb_limit = v;
                    } catch (...) {}
                } else if (strcasecmp(a.c_str(), "sort=planet") == 0) {
                    sort_type = "planet";
                } else if (strcasecmp(a.c_str(), "sort=time") == 0) {
                    sort_type = "time";
                } else {
                    deg_pos_args.push_back(a);
                }
            }
            auto is_uint = [](const string& s) {
                if (s.empty()) return false;
                for (unsigned char c : s) if (!isdigit(c)) return false;
                return true;
            };
            auto is_signed_int = [](const string& s) {
                if (s.empty()) return false;
                size_t start = (s[0] == '-') ? 1 : 0;
                if (start == s.size()) return false;
                for (size_t i = start; i < s.size(); i++) {
                    if (!isdigit(static_cast<unsigned char>(s[i]))) return false;
                }
                return true;
            };

            // 1. DUAL EXACT DEGREE SEARCH
            // Syntax: degree p1 s1 d1 m1 sec1 p2 s2 d2 m2 sec2 year [month]
            if (deg_pos_args.size() >= 11 &&
                engine.get_planet_idx(deg_pos_args[0]) != -1 &&
                engine.get_rashi_idx(deg_pos_args[1]) != -1 &&
                is_uint(deg_pos_args[2]) && is_uint(deg_pos_args[3]) && is_uint(deg_pos_args[4]) &&
                engine.get_planet_idx(deg_pos_args[5]) != -1 &&
                engine.get_rashi_idx(deg_pos_args[6]) != -1 &&
                is_uint(deg_pos_args[7]) && is_uint(deg_pos_args[8]) && is_uint(deg_pos_args[9]) &&
                is_uint(deg_pos_args[10])) {

                string p1 = deg_pos_args[0], s1 = deg_pos_args[1];
                int d1 = stoi(deg_pos_args[2]), m1 = stoi(deg_pos_args[3]), sec1 = stoi(deg_pos_args[4]);

                string p2 = deg_pos_args[5], s2 = deg_pos_args[6];
                int d2 = stoi(deg_pos_args[7]), m2 = stoi(deg_pos_args[8]), sec2 = stoi(deg_pos_args[9]);

                int s_year  = stoi(deg_pos_args[10]);
                int s_month = (deg_pos_args.size() >= 12 && is_uint(deg_pos_args[11])) ? stoi(deg_pos_args[11]) : 0;

                engine.search_dual_exact_degree(p1, s1, d1, m1, sec1, p2, s2, d2, m2, sec2, s_year, s_month);
                printf("\n"); fflush(stdout);
                return 0;
            }

            // 2. MULTI-TARGET (2, 3, OR N) RASHI / NATAL PLANET OVERLAP SEARCH
            // Syntax: degree p1 target1 p2 target2 [p3 target3 ...] [year] [month] [aspects]
            vector<pair<string, string>> overlap_targets;
            size_t idx = 0;
            while (idx + 1 < deg_pos_args.size() &&
                   !is_uint(deg_pos_args[idx]) && !is_uint(deg_pos_args[idx + 1]) &&
                   engine.get_planet_idx(deg_pos_args[idx]) != -1 &&
                   engine.is_valid_rashi_or_natal(deg_pos_args[idx + 1])) {
                overlap_targets.push_back({deg_pos_args[idx], deg_pos_args[idx + 1]});
                idx += 2;
            }

            
			if (overlap_targets.size() >= 2) {
                time_t now_t = time(nullptr);
                tm* now_tm = localtime(&now_t);
                int s_year  = now_tm->tm_year + 1900;
                int e_year  = 0;
                int s_month = 0;

                if (idx < deg_pos_args.size()) {
                    string t1 = deg_pos_args[idx];
                    size_t dash = t1.find('-');
                    if (dash != string::npos && dash > 0 && dash + 1 < t1.size() &&
                        is_uint(t1.substr(0, dash)) && is_uint(t1.substr(dash + 1))) {
                        // Supports "2023-2030" hyphen syntax
                        s_year = stoi(t1.substr(0, dash));
                        e_year = stoi(t1.substr(dash + 1));
                        idx++;
                    } else if (is_uint(t1)) {
                        s_year = stoi(t1);
                        idx++;
                        if (idx < deg_pos_args.size() && is_uint(deg_pos_args[idx])) {
                            int val2 = stoi(deg_pos_args[idx++]);
                            if (val2 >= 1 && val2 <= 12) {
                                s_month = val2;
                            } else {
                                e_year = val2;
                            }
                        }
                    }
                }

                if (e_year > 0 && e_year < s_year) {
                    std::swap(s_year, e_year);
                }

                engine.search_multi_rashi_overlap(overlap_targets, s_year, s_month, include_aspects, include_mutual, orb_limit, e_year);
                printf("\n"); fflush(stdout);
                return 0;
            }
			
            // 3. SINGLE DEGREE CATCHES (Includes unified "all" logic)
            if (deg_pos_args.size() >= 2) {
                string arg1 = deg_pos_args[0];
                string arg2 = deg_pos_args[1];

                bool arg2_is_year = is_uint(arg2);
                string target_arg = arg2_is_year ? "all" : arg2;
                size_t k_start    = arg2_is_year ? 1 : 2;

                bool is_all_arg1 = (strcasecmp(arg1.c_str(), "all") == 0);
                bool is_all_arg2 = (strcasecmp(target_arg.c_str(), "all") == 0);

                int tgt_p_idx = engine.get_planet_idx(target_arg);
                int tgt_s_idx = engine.get_rashi_idx(target_arg);

                vector<int> nums;
                for (size_t k = k_start; k < deg_pos_args.size(); k++) {
                    if (is_signed_int(deg_pos_args[k])) {
                        nums.push_back(stoi(deg_pos_args[k]));
                    }
                }

                if (is_all_arg2) {
                    // Format: <planet> all <year> OR all 2026
                    int s_year = 0, s_month = 0, s_day = 0;
                    if (nums.size() >= 1) s_year  = nums[0];
                    if (nums.size() >= 2) s_month = nums[1];
                    if (nums.size() >= 3) s_day   = nums[2];
                    engine.search_planet_all_natal_hits(arg1, s_year, s_month, s_day, include_aspects, sort_type);
                }
                else if (is_all_arg1) {
                    // Format: all <sign> <deg> <min> <sec> <year> OR all <planet/sign> <year>
                    if (tgt_s_idx != -1 && nums.size() >= 4 && nums[0] < 360) {
                        int s_deg = nums[0], s_min = nums[1], s_sec = nums[2];
                        int s_year = nums[3], s_month = 0, s_day = 0;
                        if (nums.size() >= 5) s_month = nums[4];
                        if (nums.size() >= 6) s_day   = nums[5];
                        engine.search_exact_degree("all", target_arg, s_deg, s_min, s_sec, s_year, s_month, s_day);
                    } else {
                        int s_year = 0, s_month = 0, s_day = 0;
                        if (nums.size() >= 1) s_year  = nums[0];
                        if (nums.size() >= 2) s_month = nums[1];
                        if (nums.size() >= 3) s_day   = nums[2];

                        if (tgt_p_idx != -1) {
                            engine.search_planet_conjunct_planet("all", target_arg, s_year, s_month, s_day, include_aspects, sort_type);
                        } else if (tgt_s_idx != -1) {
                            engine.search_planet_transit_rashi("all", target_arg, s_year, s_month, s_day, include_aspects, sort_type);
                        } else {
                            printf("Error: Target '%s' is not a recognized planet or sign.\n", target_arg.c_str());
                        }
                    }
                }
                else if (tgt_p_idx != -1) {
                    // Format: <planet> <planet> <year>
                    int s_year = 0, s_month = 0, s_day = 0;
                    if (nums.size() >= 1) s_year  = nums[0];
                    if (nums.size() >= 2) s_month = nums[1];
                    if (nums.size() >= 3) s_day   = nums[2];
                    engine.search_planet_conjunct_planet(arg1, target_arg, s_year, s_month, s_day, include_aspects, sort_type);
                }
                else if (tgt_s_idx != -1) {
                    // Format: <planet> <sign> <year> OR <planet> <sign> <deg> <min> <sec> <year>
                    if (!nums.empty()) {
                        if (nums[0] > 1000 || nums.size() < 3) {
                            int s_year = nums[0], s_month = 0, s_day = 0;
                            if (nums.size() >= 2) s_month = nums[1];
                            if (nums.size() >= 3) s_day   = nums[2];
                            engine.search_planet_transit_rashi(arg1, target_arg, s_year, s_month, s_day, include_aspects, sort_type);
                        } else {
                            int s_deg = nums[0], s_min = nums[1], s_sec = nums[2];
                            int s_year = 0, s_month = 0, s_day = 0;
                            if (nums.size() >= 4) s_year  = nums[3];
                            if (nums.size() >= 5) s_month = nums[4];
                            if (nums.size() >= 6) s_day   = nums[5];
                            engine.search_exact_degree(arg1, target_arg, s_deg, s_min, s_sec, s_year, s_month, s_day);
                        }
                    } else {
                        engine.search_planet_transit_rashi(arg1, target_arg, 0, 0, 0, include_aspects, sort_type);
                    }
                }
                else {
                    printf("Error: Target '%s' is not a recognized planet or sign.\n", target_arg.c_str());
                }
            } else {
                printf("Error: 'degree' requires at least a Source Planet and a Target (Planet, Sign, 'all', or Year).\n");
            }
            printf("\n"); fflush(stdout);
            return 0;
        }
		else if (strcasecmp(cmd.c_str(), "return") == 0 ||
                 strcasecmp(cmd.c_str(), "returns") == 0 ||
                 strcasecmp(cmd.c_str(), "resonance") == 0) {
            time_t now_t = time(nullptr);
            tm* now_tm = localtime(&now_t);
            int s_year = now_tm->tm_year + 1900;
            int e_year = 0;
            int s_month = 0;
            double orb_val = 2.0;
            int min_m = 2;
            int excl_mask = 0;
            bool sort_time = false;

            auto is_uint = [](const string& s) {
                if (s.empty()) return false;
                for (unsigned char c : s) if (!isdigit(c)) return false;
                return true;
            };

            auto resolve_p_alias = [&](string tok) -> int {
                int idx = engine.get_planet_idx(tok);
                if (idx >= 1 && idx <= 9) return idx;
                transform(tok.begin(), tok.end(), tok.begin(), ::tolower);
                if (tok == "ravi" || tok == "su" || tok == "sun" || tok == "surya") return 1;
                if (tok == "mo" || tok == "moon" || tok == "chandra" || tok == "soma") return 2;
                if (tok == "kuja" || tok == "ma" || tok == "mars" || tok == "mangal") return 3;
                if (tok == "me" || tok == "mercury" || tok == "budha") return 4;
                if (tok == "brihaspati" || tok == "ju" || tok == "jupiter" || tok == "guru") return 5;
                if (tok == "ve" || tok == "venus" || tok == "shukra") return 6;
                if (tok == "sa" || tok == "saturn" || tok == "shani") return 7;
                if (tok == "ra" || tok == "rahu") return 8;
                if (tok == "ke" || tok == "ketu") return 9;
                return -1;
            };

            auto add_exclusions = [&](const string& csv) {
                size_t start = 0;
                while (start < csv.size()) {
                    size_t comma = csv.find(',', start);
                    string tok = (comma == string::npos) ? csv.substr(start) : csv.substr(start, comma - start);
                    int p = resolve_p_alias(tok);
                    if (p >= 1 && p <= 9) excl_mask |= (1 << p);
                    if (comma == string::npos) break;
                    start = comma + 1;
                }
            };

            vector<string> pos_nums;
            for (int k = 9; k < clean_argc; k++) {
                string a = clean_argv[k];
                if (a.size() > 4 && strncasecmp(a.c_str(), "orb=", 4) == 0) {
                    try { orb_val = stod(a.substr(4)); } catch (...) {}
                } else if (a.size() > 4 && strncasecmp(a.c_str(), "min=", 4) == 0) {
                    try { min_m = stoi(a.substr(4)); } catch (...) {}
                } else if (a.size() > 8 && strncasecmp(a.c_str(), "exclude=", 8) == 0) {
                    add_exclusions(a.substr(8));
                } else if (a.size() > 5 && strncasecmp(a.c_str(), "excl=", 5) == 0) {
                    add_exclusions(a.substr(5));
                } else if (a.size() > 3 && strncasecmp(a.c_str(), "no=", 3) == 0) {
                    add_exclusions(a.substr(3));
                } else if (a.size() > 1 && a[0] == '-' && resolve_p_alias(a.substr(1)) != -1) {
                    int p = resolve_p_alias(a.substr(1));
                    excl_mask |= (1 << p);
                } else if (strcasecmp(a.c_str(), "sort=time") == 0) {
                    sort_time = true;
                } else if (strcasecmp(a.c_str(), "sort=count") == 0) {
                    sort_time = false;
                } else {
                    pos_nums.push_back(a);
                }
            }

            if (!pos_nums.empty()) {
                string t1 = pos_nums[0];
                size_t dash = t1.find('-');
                if (dash != string::npos && dash > 0 && dash + 1 < t1.size() &&
                    is_uint(t1.substr(0, dash)) && is_uint(t1.substr(dash + 1))) {
                    s_year = stoi(t1.substr(0, dash));
                    e_year = stoi(t1.substr(dash + 1));
                } else if (is_uint(t1)) {
                    s_year = stoi(t1);
                    if (pos_nums.size() >= 2 && is_uint(pos_nums[1])) {
                        int v2 = stoi(pos_nums[1]);
                        if (v2 >= 1 && v2 <= 12) s_month = v2;
                        else e_year = v2;
                    }
                }
            }

            engine.search_planetary_returns(s_year, e_year, s_month, orb_val, min_m, excl_mask, sort_time);
            printf("\n"); fflush(stdout);
            return 0;
        }
		else if (strcasecmp(cmd.c_str(), "timeline") == 0) {
            if (clean_argc >= 11) {
                bool show_padas = false;
                // Check if the user appended "padas" to the command to increase granularity
                for (int k = 11; k < clean_argc; k++) {
                    if (strcasecmp(clean_argv[k], "padas") == 0) show_padas = true;
                }
                engine.search_planet_all_transits(clean_argv[9], stoi(clean_argv[10]), show_padas);
            } else {
                printf("Error: 'timeline' requires a Planet and Year.\n");
                printf("Example: timeline mangal 2024\n");
                printf("Example (with Pada granularity): timeline guru 2026 padas\n");
            }
            printf("\n"); fflush(stdout); 
            return 0;
        }
		else if (strcasecmp(cmd.c_str(), "tithi") == 0) {
            if (clean_argc >= 10) engine.calculate_tithi_return(stoi(clean_argv[9]));
            else printf("Error: 'tithi' requires a target year. Example: tithi 2026\n");
            printf("\n"); fflush(stdout); 
            return 0;
        }
		else if (strcasecmp(cmd.c_str(), "match") == 0 || strcasecmp(cmd.c_str(), "match_predict") == 0 || strcasecmp(cmd.c_str(), "web_match") == 0 || strcasecmp(cmd.c_str(), "web_synastry") == 0) {
            if (clean_argc >= 16) {
                int start_y = 0, end_y = 0, m_idx = 9;
                bool is_predict = (strcasecmp(cmd.c_str(), "match_predict") == 0);
                if (is_predict) {
                    if (clean_argc < 18) { printf("Error: match_predict requires StartY EndY P2_Y P2_M P2_D P2_H P2_Min P2_S P2_City\n"); return 1; }
                    start_y = stoi(clean_argv[m_idx++]); end_y = stoi(clean_argv[m_idx++]);
                }
                int m_y = stoi(clean_argv[m_idx++]), m_m = stoi(clean_argv[m_idx++]), m_d = stoi(clean_argv[m_idx++]);
                int m_h = stoi(clean_argv[m_idx++]), m_min = stoi(clean_argv[m_idx++]), m_s = stoi(clean_argv[m_idx++]);
                string m_city = clean_argv[m_idx++];
                
                auto it2 = find_if(city_db.begin(), city_db.end(), [&](const City& c) { return strcasecmp(c.name.c_str(), m_city.c_str()) == 0; });
                if (it2 == city_db.end()) { printf("Error: Person 2 City '%s' not found.\n", m_city.c_str()); return 1; }
                
                // --- NEW: CAPTURE GENDERS FOR DIRECTIONAL KUTAS ---
                string g1 = "", g2 = "";
                if (clean_argc >= m_idx + 2) {
                    g1 = clean_argv[m_idx++];
                    g2 = clean_argv[m_idx++];
                }
                
                JyotishaEngine p2_engine(m_y, m_m, m_d, m_h, m_min, m_s, *it2, json_mode, telugu_ui, html_ui, use_savana, use_true_node);
                p2_engine.calculate_chart();
                
                if (is_predict) predict_synastry_events(engine, p2_engine, start_y, end_y);
                else calculate_synastry(engine, p2_engine, g1, g2); // Pass genders to synastry engine
            } else printf("Error: Missing parameters for match command.\n");
            
            printf("\n"); fflush(stdout); 
            return 0;
        }
		else if (strcasecmp(cmd.c_str(), "conjunction") == 0) {
            int target_year = year;
            bool include_moon = false;
            
            for (int k = 9; k < clean_argc; k++) {
                if (strcasecmp(clean_argv[k], "--moon") == 0) {
                    include_moon = true;
                } else if (isdigit(clean_argv[k][0])) {
                    target_year = stoi(clean_argv[k]);
                }
            }
            
            engine.calculate_pure_transiting_conjunctions(target_year, include_moon);
            printf("\n"); fflush(stdout); 
            return 0;
        }
		else if (strcasecmp(cmd.c_str(), "annual") == 0 || strcasecmp(cmd.c_str(), "web_annual") == 0 || strcasecmp(cmd.c_str(), "web_varshaphal") == 0) {
            if (clean_argc >= 10) {
                int annual_year = stoi(clean_argv[9]);
                double tithi_jd = engine.calculate_tithi_return(annual_year);
                if (tithi_jd > 0.0) {
                    int ty, tm, td; double jut; 
                    swe_revjul(tithi_jd + (engine.location.tz_offset / 24.0), SE_GREG_CAL, &ty, &tm, &td, &jut);
                    int th = (int)jut; int tmin = (int)((jut - th) * 60.0); int tsec = (int)((((jut - th) * 60.0) - tmin) * 60.0);
                    
                    if (html_ui) {
                        printf("<h2 style='margin-top: 20px; margin-bottom: 15px; color: var(--accent);'>VARSHA KUNDALI (ANNUAL CHART FOR %d)</h2>", annual_year);
                    } else {
                        printf("\n=================================================================\n");
                        printf("=== VARSHA KUNDALI (ANNUAL CHART FOR %d) ===\n", annual_year);
                        printf("=================================================================\n");
                    }
                    
                    JyotishaEngine annual_engine(ty, tm, td, th, tmin, tsec, *it, json_mode, telugu_ui, html_ui, use_savana, use_true_node);
                    annual_engine.calculate_chart();
                    
                    // --- FIX: Print the actual Rasi Chart Grid so it doesn't look empty! ---
                    annual_engine.print_birth_chart_ui(); 
                    
                    annual_engine.analyze_placements(annual_engine.planet_rashis, annual_engine.planet_rashis[0]);
                    annual_engine.analyze_lordships(annual_engine.planet_rashis[0], annual_engine.planet_rashis);
                    annual_engine.analyze_conjunctions(annual_engine.planet_rashis, annual_engine.planet_rashis[0]);
                }
            } else printf("Error: 'annual' requires a target year.\n");
            
            printf("\n"); fflush(stdout); 
            return 0;
        }
		else if (strcasecmp(cmd.c_str(), "muhurat") == 0 || strcasecmp(cmd.c_str(), "web_muhurat") == 0) {
            if (clean_argc >= 12) {
                string ev_type = clean_argv[9];
                int m_year  = stoi(clean_argv[10]);
                int m_month = stoi(clean_argv[11]);
                int m_day   = 0;
                bool full_24h = false;

                for (int k = 12; k < clean_argc; k++) {
                    if (strcasecmp(clean_argv[k], "24h") == 0 || strcasecmp(clean_argv[k], "allday") == 0) {
                        full_24h = true;
                    } else if (m_day == 0 && isdigit(static_cast<unsigned char>(clean_argv[k][0]))) {
                        int d_val = stoi(clean_argv[k]);
                        if (d_val >= 1 && d_val <= 31) m_day = d_val;
                    }
                    // Trailing HH MM SS from auto-tab is safely ignored
                }
                engine.calculate_event_muhurat(ev_type, m_year, m_month, m_day, full_24h);
            } else {
                printf("Error: 'muhurat' requires Event, Year, Month [Day] [24h].\n");
                printf("  Examples: muhurat fd 2026 11  |  muhurat fd 2026 11 25  |  muhurat fd 2026 11 24h\n");
            }

            printf("\n"); fflush(stdout);
            return 0;
        }
		else if (strcasecmp(cmd.c_str(), "predict") == 0) {
            if (clean_argc >= 11) 
			{
				string gender_arg = "UNKNOWN";
				if (clean_argc >= 12) {
					gender_arg = clean_argv[11];
				}
				
				engine.predict_marriage(stoi(clean_argv[9]), stoi(clean_argv[10]), gender_arg);
			}
            else printf("Error: 'predict' requires Start Year and End Year.\n");
            
            printf("\n"); fflush(stdout); 
            return 0;
        }
        else if (strcasecmp(cmd.c_str(), "ayush") == 0) { 
            run_ayush_analysis(engine); 
            printf("\n"); fflush(stdout); 
            return 0; 
        }
        else if (strcasecmp(cmd.c_str(), "all") == 0) {
            bool has_transit_subargs = (clean_argc > 9);
            string target_planet_all = "all";
            int v_num = 1;
            int arg_idx = 9;

            auto is_varga_arg = [](const char* s) {
                return s && s[0] != '\0' && toupper(static_cast<unsigned char>(s[0])) == 'D' &&
                       s[1] != '\0' && isdigit(static_cast<unsigned char>(s[1]));
            };

            // Check if arg is a specific planet (not a year/number and not a Varga like D9)
            if (clean_argc > arg_idx && !isdigit(static_cast<unsigned char>(clean_argv[arg_idx][0])) && !is_varga_arg(clean_argv[arg_idx])) {
                target_planet_all = clean_argv[arg_idx++];
            }

            // Check if arg is a Varga (D9, D10, etc.)
            if (clean_argc > arg_idx && is_varga_arg(clean_argv[arg_idx])) {
                string v_str = clean_argv[arg_idx++];
                v_num = stoi(v_str.substr(1));
            }

            if (clean_argc > arg_idx) t_year  = stoi(clean_argv[arg_idx++]);
            if (clean_argc > arg_idx) t_month = stoi(clean_argv[arg_idx++]);
            if (clean_argc > arg_idx) t_day   = stoi(clean_argv[arg_idx++]);

            int target_year = (t_year > 0) ? t_year : year;

            engine.calculate_navatara_table();
            engine.calculate_special_karakas();
            engine.calculate_muhurat(year, month, day, true);
            engine.calculate_daily_panchang_transitions(year, month, day);

            int varsha_lord_idx = -1, masa_lord_idx = -1;
            engine.calculate_varsha_masa(varsha_lord_idx, masa_lord_idx);

            ShadbalaEngine::calculate(engine.lagna_lon, engine.planet_lons, engine.moon_lon, engine.tjd_ut,
                                      engine.local_hour_decimal, engine.sunrise_hour_decimal, engine.sunset_hour_decimal,
                                      engine.current_weekday, varsha_lord_idx, masa_lord_idx, false, html_ui, telugu_ui, engine.json_output);

            engine.calculate_aspects();
            engine.calculate_shodashvarga();
            engine.calculate_ashtakavarga();
            engine.calculate_panchang();

            engine.calculate_dasha_balance();
            engine.calculate_6_level_dasha_target(0, 0, 0, 12, 0, 0, true);

            string varga_str = (v_num == 1) ? "D1" : "D" + to_string(v_num);
            engine.print_birth_chart_ui();
            engine.analyze_chart(varga_str, true);

            // Run the heavy Precision Transit Scanner ONLY when explicit sub-arguments are passed
            if (has_transit_subargs) {
                // 1. Execute the Varga Transit Scanner (D_x Transit -> D_x Natal)
                engine.scan_planetary_collisions(target_planet_all, target_year, t_month, t_day, v_num);

                // 2. Execute the Rasi Tulya Varga Scanner (D1 Transit -> D_x Natal)
                if (v_num > 1) {
                    engine.scan_rasi_tulya_varga_collisions(target_planet_all, target_year, t_month, t_day, v_num);
                }
            }

            printf("\n"); fflush(stdout);
            return 0;
        }
		else if (strcasecmp(cmd.c_str(), "alert") == 0) {
            int s_year = year;
            int e_year = year + 1; 
            
            if (clean_argc >= 10) s_year = stoi(clean_argv[9]);
            if (clean_argc >= 11) e_year = stoi(clean_argv[10]);
            else e_year = s_year; 
            
            engine.run_alert_scanner(s_year, e_year);
            printf("\n"); fflush(stdout); 
            return 0;
        }
		else if (strcasecmp(cmd.c_str(), "job") == 0) {
            int s_year = year;
            int e_year = year + 10; // Default to a 10-year span
            
            if (clean_argc >= 10) s_year = stoi(clean_argv[9]);
            if (clean_argc >= 11) e_year = stoi(clean_argv[10]);
            
            engine.predict_job(s_year, e_year);
            printf("\n"); fflush(stdout); 
            return 0;
        }
		else if (strcasecmp(cmd.c_str(), "business") == 0) {
            int s_year = year;
            int e_year = year + 10; // Default to a 10-year span
            
            if (clean_argc >= 10) s_year = stoi(clean_argv[9]);
            if (clean_argc >= 11) e_year = stoi(clean_argv[10]);
            
            engine.predict_business(s_year, e_year);
            printf("\n"); fflush(stdout); 
            return 0;
        }
		else if (strcasecmp(cmd.c_str(), "study") == 0) {
            int s_year = year;
            int e_year = year + 25; // Default to a 25-year span to cover childhood to masters
            
            if (clean_argc >= 10) s_year = stoi(clean_argv[9]);
            if (clean_argc >= 11) e_year = stoi(clean_argv[10]);
            
            engine.predict_study(s_year, e_year);
            printf("\n"); fflush(stdout); 
            return 0;
        }
		else { print_help_menu(); return 1; }
    }

    // Allow flag-only invocation (e.g., ./astroc Y M D H M S city --vimsopaka --d60)
    if (flag_vimsopaka || flag_d60) {
        if (flag_vimsopaka) engine.print_vimsopaka_shodashavarga_debug(engine.planet_rashis);
        if (flag_d60)       engine.print_d60_deity_table();
        printf("\n"); fflush(stdout);
        return 0;
    }

    // Default action if no command is provided
    print_help_menu();
    return 0;
}