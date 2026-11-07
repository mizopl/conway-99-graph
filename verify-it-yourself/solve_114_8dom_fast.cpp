#include <cstdint>
#include <cstring>
#include <vector>
#include <thread>
#include <atomic>
#include <algorithm>

static inline bool has_1bit(uint64_t x) {
    return x != 0ULL && (x & (x - 1ULL)) == 0ULL;
}

static inline bool has_2bits(uint64_t x) {
    uint64_t t = x & (x - 1ULL);
    return t != 0ULL && (t & (t - 1ULL)) == 0ULL;
}

static inline uint64_t apply_lut_cpp(uint64_t x, const uint64_t* lut_p) {
    return lut_p[(x & 0xFFULL)] |
           lut_p[256 + ((x >> 8) & 0xFFULL)] |
           lut_p[512 + ((x >> 16) & 0xFFULL)] |
           lut_p[768 + ((x >> 24) & 0xFFULL)] |
           lut_p[1024 + ((x >> 32) & 0xFFULL)] |
           lut_p[1280 + ((x >> 40) & 0xFFULL)] |
           lut_p[1536 + ((x >> 48) & 0xFFULL)] |
           lut_p[1792 + ((x >> 56) & 0xFFULL)];
}

struct ThreadBuffers114 {
    std::vector<uint64_t> X_0_rx[8], X_0_rgx[8], X_0_rox[8];
    std::vector<uint64_t> X_1_rx[8], X_1_rgx[8], X_1_rox[8];
    std::vector<uint64_t> X_2_rx[8], X_2_rgx[8], X_2_rox[8];
    uint64_t cand_rx[8256], cand_rgx[8256], cand_rox[8256];
    uint64_t ar_rx[8][8256];
    int32_t arena[8][8256];
    int32_t dom_v[8][8], dom_start[8][8], dom_cnt[8][8], j_ord[8][8];
    int32_t cur_choice[8];
    uint64_t u1_stack[8], u2_stack[8], pu_stack[8];
    std::vector<int32_t> stab0_idx, stab01_idx, c2_0, c2_1;
    std::vector<uint64_t> py2_cache;
    std::vector<uint8_t> in_c2_1;

    ThreadBuffers114(int32_t n_g01, int32_t n_y2) {
        for (int d = 0; d < 8; ++d) {
            X_0_rx[d].resize(65536); X_0_rgx[d].resize(65536); X_0_rox[d].resize(65536);
            X_1_rx[d].resize(24576); X_1_rgx[d].resize(24576); X_1_rox[d].resize(24576);
            X_2_rx[d].resize(6144);  X_2_rgx[d].resize(6144);  X_2_rox[d].resize(6144);
        }
        stab0_idx.resize(n_g01 + 1);
        stab01_idx.resize(n_g01 + 1);
        py2_cache.resize(n_g01 + 1);
        c2_0.resize(n_y2 + 1);
        c2_1.resize(n_y2 + 1);
        in_c2_1.assign(n_y2, 0);
    }
};

static inline void backtrack_8dom_cpp(
    uint64_t col_u1_3, uint64_t col_u2_3, uint64_t av1, uint64_t av2,
    ThreadBuffers114& buf,
    const int32_t* Gp8, const int32_t* KW8, uint64_t ALL60,
    int64_t& out_nodes, int64_t& out_sols
) {
    if (((col_u2_3 | (col_u1_3 & av1) | av2) & ALL60) != ALL60 || ((col_u1_3 | av1) & ALL60) != ALL60) {
        return;
    }

    int32_t bj = 0;
    int32_t bc = buf.dom_cnt[0][0];
    for (int32_t j = 1; j < 8; ++j) {
        if (buf.dom_cnt[0][j] < bc) {
            bc = buf.dom_cnt[0][j];
            bj = j;
        }
    }
    if (bj != 0) {
        std::swap(buf.dom_v[0][0], buf.dom_v[0][bj]);
        std::swap(buf.dom_start[0][0], buf.dom_start[0][bj]);
        std::swap(buf.dom_cnt[0][0], buf.dom_cnt[0][bj]);
    }
    for (int32_t jj = 0; jj < 7; ++jj) buf.j_ord[0][jj] = jj + 1;
    for (int32_t a = 1; a < 7; ++a) {
        int32_t key_j = buf.j_ord[0][a];
        int32_t key_c = buf.dom_cnt[0][key_j];
        int32_t b = a - 1;
        while (b >= 0 && buf.dom_cnt[0][buf.j_ord[0][b]] > key_c) {
            buf.j_ord[0][b + 1] = buf.j_ord[0][b];
            --b;
        }
        buf.j_ord[0][b + 1] = key_j;
    }

    int32_t depth = 0;
    buf.cur_choice[0] = 0;
    buf.u1_stack[0] = col_u1_3;
    buf.u2_stack[0] = col_u2_3;
    buf.pu_stack[0] = 0ULL;
    int64_t nodes = 1;
    int64_t sols = 0;

    while (depth >= 0) {
        int32_t n_doms = 8 - depth;
        int32_t c_idx = buf.cur_choice[depth];
        if (c_idx >= buf.dom_cnt[depth][0]) {
            --depth;
            continue;
        }
        buf.cur_choice[depth] = c_idx + 1;
        int32_t pos_k = buf.dom_start[depth][0] + c_idx;
        uint64_t cxm = buf.ar_rx[depth][pos_k];
        int32_t cand_k = buf.arena[depth][pos_k];
        uint64_t cgm = buf.cand_rgx[cand_k];
        uint64_t cpm = buf.cand_rox[cand_k];
        uint64_t nu2 = buf.u2_stack[depth] | (buf.u1_stack[depth] & cxm);
        uint64_t nu1 = buf.u1_stack[depth] | cxm;
        uint64_t npu = buf.pu_stack[depth] | cpm;

        if (n_doms == 1) {
            ++nodes;
            ++sols;
            continue;
        }

        int32_t v_cur = buf.dom_v[depth][0];
        int32_t nxt_d = depth + 1;
        int32_t n_rest = n_doms - 1;
        int32_t n_ptr = 0;
        uint64_t av1_sub = 0ULL;
        uint64_t av2_sub = 0ULL;
        bool sub_ok = true;

        const uint64_t* cur_ar_rx = buf.ar_rx[depth];
        const int32_t* cur_arena = buf.arena[depth];
        uint64_t* nxt_ar_rx = buf.ar_rx[nxt_d];
        int32_t* nxt_arena = buf.arena[nxt_d];

        for (int32_t jj = 0; jj < n_rest; ++jj) {
            int32_t j = buf.j_ord[depth][jj];
            int32_t v_nxt = buf.dom_v[depth][j];
            int32_t gp_req = Gp8[v_cur * 8 + v_nxt];
            int32_t kw_req = KW8[v_cur * 8 + v_nxt];
            int32_t st = buf.dom_start[depth][j];
            int32_t en = st + buf.dom_cnt[depth][j];
            int32_t ns_st = n_ptr;
            uint64_t d_or = 0ULL;
            uint64_t forb_x = nu2 | (gp_req == 0 ? cxm : 0ULL) | (kw_req == 0 ? cgm : 0ULL);

            if (gp_req == 0) {
                if (kw_req == 0) {
                    for (int32_t p_i = st; p_i < en; ++p_i) {
                        uint64_t rxm = cur_ar_rx[p_i];
                        if ((rxm & forb_x) != 0ULL) continue;
                        int32_t rk = cur_arena[p_i];
                        if ((buf.cand_rox[rk] & npu) == 0ULL) {
                            nxt_ar_rx[n_ptr] = rxm; nxt_arena[n_ptr] = rk; ++n_ptr; d_or |= rxm;
                        }
                    }
                } else if (kw_req == 1) {
                    for (int32_t p_i = st; p_i < en; ++p_i) {
                        uint64_t rxm = cur_ar_rx[p_i];
                        if ((rxm & forb_x) != 0ULL || !has_1bit(cgm & rxm)) continue;
                        int32_t rk = cur_arena[p_i];
                        if ((buf.cand_rox[rk] & npu) == 0ULL) {
                            nxt_ar_rx[n_ptr] = rxm; nxt_arena[n_ptr] = rk; ++n_ptr; d_or |= rxm;
                        }
                    }
                } else {
                    for (int32_t p_i = st; p_i < en; ++p_i) {
                        uint64_t rxm = cur_ar_rx[p_i];
                        if ((rxm & forb_x) != 0ULL || !has_2bits(cgm & rxm)) continue;
                        int32_t rk = cur_arena[p_i];
                        if ((buf.cand_rox[rk] & npu) == 0ULL) {
                            nxt_ar_rx[n_ptr] = rxm; nxt_arena[n_ptr] = rk; ++n_ptr; d_or |= rxm;
                        }
                    }
                }
            } else {
                if (kw_req == 0) {
                    for (int32_t p_i = st; p_i < en; ++p_i) {
                        uint64_t rxm = cur_ar_rx[p_i];
                        if ((rxm & forb_x) != 0ULL || !has_1bit(cxm & rxm)) continue;
                        int32_t rk = cur_arena[p_i];
                        if ((buf.cand_rox[rk] & npu) == 0ULL) {
                            nxt_ar_rx[n_ptr] = rxm; nxt_arena[n_ptr] = rk; ++n_ptr; d_or |= rxm;
                        }
                    }
                } else if (kw_req == 1) {
                    for (int32_t p_i = st; p_i < en; ++p_i) {
                        uint64_t rxm = cur_ar_rx[p_i];
                        if ((rxm & forb_x) != 0ULL || !has_1bit(cxm & rxm) || !has_1bit(cgm & rxm)) continue;
                        int32_t rk = cur_arena[p_i];
                        if ((buf.cand_rox[rk] & npu) == 0ULL) {
                            nxt_ar_rx[n_ptr] = rxm; nxt_arena[n_ptr] = rk; ++n_ptr; d_or |= rxm;
                        }
                    }
                } else {
                    for (int32_t p_i = st; p_i < en; ++p_i) {
                        uint64_t rxm = cur_ar_rx[p_i];
                        if ((rxm & forb_x) != 0ULL || !has_1bit(cxm & rxm) || !has_2bits(cgm & rxm)) continue;
                        int32_t rk = cur_arena[p_i];
                        if ((buf.cand_rox[rk] & npu) == 0ULL) {
                            nxt_ar_rx[n_ptr] = rxm; nxt_arena[n_ptr] = rk; ++n_ptr; d_or |= rxm;
                        }
                    }
                }
            }

            int32_t ns_c = n_ptr - ns_st;
            if (ns_c == 0) {
                sub_ok = false;
                break;
            }
            av2_sub |= av1_sub & d_or;
            av1_sub |= d_or;
            buf.dom_v[nxt_d][j - 1] = v_nxt;
            buf.dom_start[nxt_d][j - 1] = ns_st;
            buf.dom_cnt[nxt_d][j - 1] = ns_c;
        }

        if (sub_ok) {
            if (((nu2 | (nu1 & av1_sub) | av2_sub) & ALL60) != ALL60 || ((nu1 | av1_sub) & ALL60) != ALL60) {
                continue;
            }
            int32_t bj_n = 0;
            int32_t bc_n = buf.dom_cnt[nxt_d][0];
            for (int32_t j = 1; j < n_rest; ++j) {
                if (buf.dom_cnt[nxt_d][j] < bc_n) {
                    bc_n = buf.dom_cnt[nxt_d][j];
                    bj_n = j;
                }
            }
            if (bj_n != 0) {
                std::swap(buf.dom_v[nxt_d][0], buf.dom_v[nxt_d][bj_n]);
                std::swap(buf.dom_start[nxt_d][0], buf.dom_start[nxt_d][bj_n]);
                std::swap(buf.dom_cnt[nxt_d][0], buf.dom_cnt[nxt_d][bj_n]);
            }
            for (int32_t jj = 0; jj < n_rest - 1; ++jj) buf.j_ord[nxt_d][jj] = jj + 1;
            for (int32_t a = 1; a < n_rest - 1; ++a) {
                int32_t key_j = buf.j_ord[nxt_d][a];
                int32_t key_c = buf.dom_cnt[nxt_d][key_j];
                int32_t b = a - 1;
                while (b >= 0 && buf.dom_cnt[nxt_d][buf.j_ord[nxt_d][b]] > key_c) {
                    buf.j_ord[nxt_d][b + 1] = buf.j_ord[nxt_d][b];
                    --b;
                }
                buf.j_ord[nxt_d][b + 1] = key_j;
            }
            buf.u1_stack[nxt_d] = nu1;
            buf.u2_stack[nxt_d] = nu2;
            buf.pu_stack[nxt_d] = npu;
            buf.cur_choice[nxt_d] = 0;
            ++nodes;
            depth = nxt_d;
        }
    }

    out_nodes += nodes;
    out_sols += sols;
}

static void solve_rep_114_8dom_cpp(
    int32_t i0, uint64_t min_can,
    const uint64_t* Y0, int32_t n_y0, const int32_t* Y0_adj, const int32_t* Y0_deg, const uint64_t* cy1_can,
    const uint64_t* Y2, int32_t n_y2, const int32_t* Y2_adj, const int32_t* Y2_deg, const uint64_t* cy2_can,
    const uint64_t* const X_ptrs[8], const int32_t X_lens[8],
    const int32_t* Gp8, const int32_t* KW8, uint64_t ALL60,
    const uint64_t* luts_g01, int32_t n_g01, const int32_t* is_g012_flag,
    const uint64_t* luts_swap01, int32_t n_swap01,
    ThreadBuffers114& buf,
    int64_t& out_b1, int64_t& out_nodes, int64_t& out_sols
) {
    uint64_t y0 = Y0[i0 * 6 + 0];
    uint64_t gy0 = Y0[i0 * 6 + 1];

    int32_t n_stab0 = 0;
    for (int32_t p_idx = 0; p_idx < n_g01; ++p_idx) {
        if (apply_lut_cpp(y0, luts_g01 + p_idx * 2048) == y0) {
            buf.stab0_idx[n_stab0++] = p_idx;
        }
    }

    int32_t c1_0[32];
    int32_t n1_0 = 0;
    int32_t deg0 = Y0_deg[i0];
    for (int32_t k1 = 0; k1 < deg0; ++k1) {
        int32_t j1 = Y0_adj[i0 * 32 + k1];
        if (j1 <= i0) continue;
        if (cy1_can[j1] >= min_can) {
            uint64_t ry = Y0[j1 * 6 + 0];
            bool is_rep1 = true;
            for (int32_t s_i = 0; s_i < n_stab0; ++s_i) {
                if (apply_lut_cpp(ry, luts_g01 + buf.stab0_idx[s_i] * 2048) < ry) {
                    is_rep1 = false;
                    break;
                }
            }
            if (is_rep1 && n_swap01 > 0) {
                for (int32_t p_idx = 0; p_idx < n_swap01; ++p_idx) {
                    const uint64_t* sw_lut = luts_swap01 + p_idx * 2048;
                    if (apply_lut_cpp(ry, sw_lut) == y0) {
                        if (apply_lut_cpp(y0, sw_lut) < ry) {
                            is_rep1 = false;
                            break;
                        }
                    }
                }
            }
            if (is_rep1) c1_0[n1_0++] = j1;
        }
    }
    if (n1_0 == 0) return;

    int32_t n2_0 = 0;
    for (int32_t j2 = 0; j2 < n_y2; ++j2) {
        if (cy2_can[j2] >= min_can) {
            uint64_t ry = Y2[j2 * 6 + 0];
            if (has_1bit(y0 & ry) && has_2bits(gy0 & ry)) {
                buf.c2_0[n2_0++] = j2;
            }
        }
    }
    if (n2_0 == 0) return;

    int32_t nx_0[8] = {-1, 0, 0, 0, 0, 0, 0, 0};
    int32_t nx_1[8] = {0, 0, 0, 0, 0, 0, 0, 0};
    int32_t nx_2[8] = {0, 0, 0, 0, 0, 0, 0, 0};

    int64_t loc_b1 = 0, loc_nodes = 0, loc_sols = 0;

    for (int32_t idx1 = 0; idx1 < n1_0; ++idx1) {
        int32_t i1 = c1_0[idx1];
        uint64_t y1 = Y0[i1 * 6 + 0];
        uint64_t gy1 = Y0[i1 * 6 + 1];
        uint64_t col_u1_1 = y0 | y1;

        int32_t n_stab01 = 0;
        for (int32_t s_i = 0; s_i < n_stab0; ++s_i) {
            int32_t p_idx = buf.stab0_idx[s_i];
            if (is_g012_flag[p_idx] == 1 && apply_lut_cpp(y1, luts_g01 + p_idx * 2048) == y1) {
                buf.stab01_idx[n_stab01++] = p_idx;
            }
        }

        int32_t n2_1 = 0;
        for (int32_t k2 = 0; k2 < n2_0; ++k2) {
            int32_t i2 = buf.c2_0[k2];
            uint64_t ry = Y2[i2 * 6 + 0];
            if (has_1bit(y1 & ry) && has_2bits(gy1 & ry)) {
                buf.in_c2_1[i2] = 1;
                buf.c2_1[n2_1++] = i2;
            }
        }
        if (n2_1 == 0) continue;

        nx_1[0] = -1;
        for (int32_t idx2 = 0; idx2 < n2_1; ++idx2) {
            if (nx_1[0] == 0) break;
            int32_t i2 = buf.c2_1[idx2];
            uint64_t y2 = Y2[i2 * 6 + 0];
            uint64_t gy2 = Y2[i2 * 6 + 1];
            if (n_stab01 > 0) {
                bool is_rep2 = true;
                for (int32_t s_i = 0; s_i < n_stab01; ++s_i) {
                    uint64_t py2_val = apply_lut_cpp(y2, luts_g01 + buf.stab01_idx[s_i] * 2048);
                    if (py2_val < y2) {
                        is_rep2 = false;
                        break;
                    }
                    buf.py2_cache[s_i] = py2_val;
                }
                if (!is_rep2) continue;
            }
            nx_2[0] = -1;
            uint64_t col_u2_2 = col_u1_1 & y2;
            uint64_t col_u1_2 = col_u1_1 | y2;
            int32_t deg2 = Y2_deg[i2];

            for (int32_t k3 = 0; k3 < deg2; ++k3) {
                int32_t i3 = Y2_adj[i2 * 32 + k3];
                if (buf.in_c2_1[i3] == 0) continue;
                uint64_t ry3 = Y2[i3 * 6 + 0];
                uint64_t rgy3 = Y2[i3 * 6 + 1];
                if (n_stab01 > 0) {
                    bool is_rep3 = true;
                    for (int32_t s_i = 0; s_i < n_stab01; ++s_i) {
                        const uint64_t* p_lut = luts_g01 + buf.stab01_idx[s_i] * 2048;
                        uint64_t py3 = apply_lut_cpp(ry3, p_lut);
                        if (py3 < y2) { is_rep3 = false; break; }
                        uint64_t py2 = buf.py2_cache[s_i];
                        if (py2 == y2 && py3 < ry3) { is_rep3 = false; break; }
                        if (py3 == y2 && py2 < ry3) { is_rep3 = false; break; }
                    }
                    if (!is_rep3) continue;
                }
                ++loc_b1;

                if (nx_0[0] == -1) {
                    for (int d = 0; d < 8; ++d) {
                        int32_t cnt = 0;
                        const uint64_t* Xd = X_ptrs[d];
                        int32_t len_d = X_lens[d];
                        uint64_t* dst_rx = buf.X_0_rx[d].data();
                        uint64_t* dst_rgx = buf.X_0_rgx[d].data();
                        uint64_t* dst_rox = buf.X_0_rox[d].data();
                        for (int32_t jx = 0; jx < len_d; ++jx) {
                            uint64_t rx = Xd[jx * 7 + 0];
                            if (has_1bit(rx & y0) && has_2bits(rx & gy0)) {
                                dst_rx[cnt] = rx;
                                dst_rgx[cnt] = Xd[jx * 7 + 1];
                                dst_rox[cnt] = Xd[jx * 7 + 6];
                                ++cnt;
                            }
                        }
                        nx_0[d] = cnt;
                    }
                }
                if (nx_1[0] == -1) {
                    bool any_zero = false;
                    for (int d = 0; d < 8; ++d) {
                        int32_t cnt = 0;
                        int32_t len_0 = nx_0[d];
                        const uint64_t* src_rx = buf.X_0_rx[d].data();
                        const uint64_t* src_rgx = buf.X_0_rgx[d].data();
                        const uint64_t* src_rox = buf.X_0_rox[d].data();
                        uint64_t* dst_rx = buf.X_1_rx[d].data();
                        uint64_t* dst_rgx = buf.X_1_rgx[d].data();
                        uint64_t* dst_rox = buf.X_1_rox[d].data();
                        for (int32_t jx = 0; jx < len_0; ++jx) {
                            uint64_t rx = src_rx[jx];
                            if (has_1bit(rx & y1) && has_2bits(rx & gy1)) {
                                dst_rx[cnt] = rx;
                                dst_rgx[cnt] = src_rgx[jx];
                                dst_rox[cnt] = src_rox[jx];
                                ++cnt;
                            }
                        }
                        nx_1[d] = cnt;
                        if (cnt == 0) { any_zero = true; break; }
                    }
                    if (any_zero) {
                        nx_1[0] = 0;
                        break;
                    }
                }
                if (nx_2[0] == -1) {
                    bool any_zero = false;
                    for (int d = 0; d < 8; ++d) {
                        int32_t cnt = 0;
                        int32_t len_1 = nx_1[d];
                        const uint64_t* src_rx = buf.X_1_rx[d].data();
                        const uint64_t* src_rgx = buf.X_1_rgx[d].data();
                        const uint64_t* src_rox = buf.X_1_rox[d].data();
                        uint64_t* dst_rx = buf.X_2_rx[d].data();
                        uint64_t* dst_rgx = buf.X_2_rgx[d].data();
                        uint64_t* dst_rox = buf.X_2_rox[d].data();
                        for (int32_t jx = 0; jx < len_1; ++jx) {
                            uint64_t rx = src_rx[jx];
                            if ((rx & col_u2_2) == 0ULL && has_1bit(rx & y2) && has_2bits(rx & gy2)) {
                                dst_rx[cnt] = rx;
                                dst_rgx[cnt] = src_rgx[jx];
                                dst_rox[cnt] = src_rox[jx];
                                ++cnt;
                            }
                        }
                        nx_2[d] = cnt;
                        if (cnt == 0) { any_zero = true; break; }
                    }
                    if (any_zero) {
                        break;
                    }
                }

                uint64_t col_u2_3 = col_u2_2 | (col_u1_1 & ry3);
                uint64_t col_u1_3 = col_u1_2 | ry3;

                int32_t ptr = 0;
                uint64_t av1 = 0ULL, av2 = 0ULL;
                bool ok3 = true;
                for (int d = 0; d < 8; ++d) {
                    int32_t ns_st = ptr;
                    uint64_t d_or = 0ULL;
                    int32_t len_2 = nx_2[d];
                    const uint64_t* src_rx = buf.X_2_rx[d].data();
                    const uint64_t* src_rgx = buf.X_2_rgx[d].data();
                    const uint64_t* src_rox = buf.X_2_rox[d].data();
                    for (int32_t jx = 0; jx < len_2; ++jx) {
                        uint64_t rx = src_rx[jx];
                        if ((rx & col_u2_3) == 0ULL && has_1bit(rx & ry3) && has_2bits(rx & rgy3)) {
                            buf.ar_rx[0][ptr] = rx;
                            buf.cand_rx[ptr] = rx;
                            buf.cand_rgx[ptr] = src_rgx[jx];
                            buf.cand_rox[ptr] = src_rox[jx];
                            buf.arena[0][ptr] = ptr;
                            ++ptr;
                            d_or |= rx;
                        }
                    }
                    int32_t n_s = ptr - ns_st;
                    if (n_s == 0) {
                        ok3 = false;
                        break;
                    }
                    av2 |= av1 & d_or;
                    av1 |= d_or;
                    buf.dom_v[0][d] = d;
                    buf.dom_start[0][d] = ns_st;
                    buf.dom_cnt[0][d] = n_s;
                }
                if (!ok3) continue;

                backtrack_8dom_cpp(
                    col_u1_3, col_u2_3, av1, av2,
                    buf, Gp8, KW8, ALL60,
                    loc_nodes, loc_sols
                );
            }
        }
        for (int32_t k2 = 0; k2 < n2_1; ++k2) buf.in_c2_1[buf.c2_1[k2]] = 0;
    }

    out_b1 += loc_b1;
    out_nodes += loc_nodes;
    out_sols += loc_sols;
}

extern "C" void solve_class_114_cpp(
    int32_t n_test, const int32_t* reps, const uint64_t* rep_canons,
    const uint64_t* Y0, int32_t n_y0, const int32_t* Y0_adj, const int32_t* Y0_deg, const uint64_t* cy1_can,
    const uint64_t* Y2, int32_t n_y2, const int32_t* Y2_adj, const int32_t* Y2_deg, const uint64_t* cy2_can,
    const uint64_t* X0, int32_t nx0, const uint64_t* X1, int32_t nx1,
    const uint64_t* X2, int32_t nx2, const uint64_t* X3, int32_t nx3,
    const uint64_t* X4, int32_t nx4, const uint64_t* X5, int32_t nx5,
    const uint64_t* X6, int32_t nx6, const uint64_t* X7, int32_t nx7,
    const int32_t* Gp8, const int32_t* KW8, uint64_t ALL60,
    const uint64_t* luts_g01, int32_t n_g01, const int32_t* is_g012_flag,
    const uint64_t* luts_swap01, int32_t n_swap01,
    int32_t n_threads, int64_t* out_res
) {
    const uint64_t* X_ptrs[8] = {X0, X1, X2, X3, X4, X5, X6, X7};
    const int32_t X_lens[8] = {nx0, nx1, nx2, nx3, nx4, nx5, nx6, nx7};

    std::atomic<int32_t> next_idx(0);
    std::vector<int64_t> th_b1(n_threads, 0), th_nodes(n_threads, 0), th_sols(n_threads, 0);
    std::vector<std::thread> workers;
    workers.reserve(n_threads);

    for (int32_t t = 0; t < n_threads; ++t) {
        workers.emplace_back([&, t]() {
            ThreadBuffers114 buf(n_g01, n_y2);
            int64_t b1 = 0, nodes = 0, sols = 0;
            while (true) {
                int32_t idx = next_idx.fetch_add(1, std::memory_order_relaxed);
                if (idx >= n_test) break;
                solve_rep_114_8dom_cpp(
                    reps[idx], rep_canons[idx],
                    Y0, n_y0, Y0_adj, Y0_deg, cy1_can,
                    Y2, n_y2, Y2_adj, Y2_deg, cy2_can,
                    X_ptrs, X_lens,
                    Gp8, KW8, ALL60,
                    luts_g01, n_g01, is_g012_flag,
                    luts_swap01, n_swap01,
                    buf, b1, nodes, sols
                );
            }
            th_b1[t] = b1;
            th_nodes[t] = nodes;
            th_sols[t] = sols;
        });
    }

    int64_t tot_b1 = 0, tot_nodes = 0, tot_sols = 0;
    for (int32_t t = 0; t < n_threads; ++t) {
        workers[t].join();
        tot_b1 += th_b1[t];
        tot_nodes += th_nodes[t];
        tot_sols += th_sols[t];
    }
    out_res[0] = tot_b1;
    out_res[1] = tot_nodes;
    out_res[2] = tot_sols;
}
