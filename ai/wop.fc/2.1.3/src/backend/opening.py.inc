# wop.fc 2.1.3, derived offline from this build's engine, mass and transmission.
_WC_FAST = frozenset("cn_al_khalid_1 cn_cm_25 cn_cm_34 cn_hj_9 cn_m113a1_tow cn_m18_hellcat cn_m1a2t cn_m41_a3_walker_bulldog cn_m8_scott cn_m_41d cn_mbt2000 cn_mbt2000_sm cn_object_211 cn_oplot_t cn_plz_05 cn_t_80ud_478be cn_type_62 cn_type_63_I cn_type_64 cn_type_86 cn_vn_20 cn_vt_4 cn_vt_4b cn_vt_5 cn_wz_1001 cn_wz_141 cn_zbd_04 cn_zbd_04a cn_ztl_11 cn_zts_63_1980 cn_ztz_96a_race cn_ztz_96b cn_ztz_99 cn_ztz_99_w cn_ztz_99a cn_ztz_99b fr_amx_10m_acra fr_amx_10rc fr_amx_13_75 fr_amx_13_75_ss11 fr_amx_13_90 fr_amx_13_chaffee fr_amx_13_fl_11 fr_amx_13_hot fr_amx_30 fr_amx_30_1972 fr_amx_30_ACRA fr_amx_30_b2 fr_amx_30_b2_brenus fr_amx_30_super fr_amx_32 fr_amx_32_105 fr_amx_40 fr_amx_elc_901 fr_amx_elc_bis fr_bat_chat_25t fr_cv_9035_nl fr_embt fr_jaguar_ebrc fr_leclerc_azur fr_leclerc_s1 fr_leclerc_s2 fr_leclerc_sxxi fr_leopard_1a5be fr_leopard_2a4nl fr_leopard_2a4nl_les fr_leopard_2a5nl fr_leopard_2a6nl fr_lorraine_155 fr_lorraine_40t fr_marder_clovis fr_marder_df_105 fr_mars_15 fr_msc fr_sk105_a2 fr_vbci fr_vbci2_mct30 fr_vbci_philoctetes fr_vcac_mephisto fr_vextra_105 germ_begleitpanzer_57 germ_bmp_1_ddr germ_boxer_3105 germ_boxer_swatrinf germ_embt germ_erprobungstrager_3_achs_turm germ_jaguar_2 germ_kanonenjagdpanzer germ_kpz_70 germ_le_kpz_m41 germ_leopard_1a3 germ_leopard_1a5 germ_leopard_2_pt14 germ_leopard_2a4 germ_leopard_2a4_pzbtl_123 germ_leopard_2a4m_can germ_leopard_2a4m_can_sm germ_leopard_2a5 germ_leopard_2a5_pso germ_leopard_2a5_yt_cup_2019 germ_leopard_2a6 germ_leopard_2a7v germ_leopard_2a8 germ_leopard_2av germ_leopard_2k germ_leopard_2pl germ_leopard_I germ_leopard_I_a1 germ_leopard_a1a1_120 germ_leopard_c2_mexas germ_marder_1a1 germ_marder_1a3 germ_marder_clovis germ_marder_df_105 germ_pzh_2000 germ_pzkpfw_38t_na germ_radpanzer_90 germ_raketenjagdpanzer_2 germ_raketenjagdpanzer_2_hot germ_ru251 germ_schutzenpanzer_puma germ_schutzenpanzer_puma_vjtf germ_schutzenpanzer_puma_vjtf_mod germ_sdkfz_221_s_pz_b_41 germ_sdkfz_234_1 germ_sdkfz_234_2 germ_sdkfz_234_2_mod germ_sdkfz_234_2_td germ_sdkfz_234_3 germ_sdkfz_234_4 germ_sk105_a2 germ_sppz2_luchs_a2 germ_th_400 germ_th_800_bismark germ_thyssen_henschel_tam germ_thyssen_henschel_tam_2c germ_thyssen_henschel_tam_2ip germ_vilkas germ_vt_1_2 germ_wiesel_1_tow il_amx_13_75 il_eitan il_hunter_afv il_leopard_2a6_hel il_m113a1_tow il_merkava_mk_3_raam_segol il_merkava_mk_3b il_merkava_mk_3c il_merkava_mk_4_lic il_merkava_mk_4b il_merkava_mk_4m il_ss_11_halftrack it_2s1 it_ariete_amv_pt1 it_as_42_47 it_aubl_74_60_70m it_b1_centauro it_b1_centauro_romor it_btr_80a_hungary it_c13_t90 it_c13_tua it_c1_ariete it_c1_ariete_certezza it_c1_ariete_hitfact_mk2 it_c1_ariete_preserie it_c1_ariete_pso it_centauro_2 it_centauro_mgs_120 it_centauro_rgo_120 it_dardo_vcc it_fiat_6614_106sr it_fiat_6614_firos it_fiat_6616_cockerill it_fiat_6616_ub it_freccia it_freccia_hitfist_ows it_kf_41 it_leopard_1a2 it_leopard_1a5 it_leopard_2a4 it_leopard_2a7_hungary it_m113a1_tow it_m18_hellcat it_of_40_mk_1 it_of_40_mk_2a it_of_40_mtca it_oto_r3_106sr it_pzh_2000 it_pzh_2000_hu it_sahariano it_vbc_pt2 it_vcc_80_hitfist_30 it_vcc_80_hitfist_60 it_vrcc_centauro jp_bmp_3f jp_btr_3e1 jp_harimau jp_icv_ifv_prototype jp_icv_prototype jp_leopard_2ri jp_m41_walker_bulldog jp_mmpm jp_oplot_t jp_st_b1 jp_stingray jp_tkx_prot jp_type_10 jp_type_10_prototype jp_type_16 jp_type_16_mcv_prot jp_type_16_mod jp_type_74 jp_type_74_c jp_type_74_f jp_type_74_mod_g_kai jp_type_74_red_star jp_type_87_rcv jp_type_87_rcv_prot jp_type_89 jp_type_90 jp_type_90b jp_type_90b_camo jp_type_90b_sm sw_aero_mr_vp sw_bmp_2md sw_bt_42 sw_cv_90105 sw_cv_90105_tml sw_cv_90120 sw_cv_9030_fin sw_cv_9035_dk sw_cv_90_mk4 sw_ikv_91 sw_ikv_91_105 sw_k9_vidar sw_leopard_1a5no sw_leopard_2a4_fin sw_leopard_2a6nl sw_leopard_2a8no sw_patria_amv_ctcv_105 sw_patria_bmp_3 sw_pbv_302_bill sw_pbv_501 sw_strf_9056 sw_strf_90b sw_strf_90c sw_strv121b_christian2 sw_strv_121 sw_strv_122 sw_strv_122b_plss sw_strv_122b_plus sw_t_80u uk_a17_mk_1_tetrarch uk_a27m_cromwell_1 uk_a27m_cromwell_5 uk_a27m_cromwell_5_rp3 uk_ajax uk_arjun_mk1 uk_badger uk_boxer_crv_block2 uk_challenger_1 uk_challenger_1_mk_3_gulf uk_challenger_2_bn uk_challenger_2_lep uk_challenger_2e uk_challenger_II uk_challenger_II_yt_cup_2019 uk_desert_warrior uk_fv102_striker uk_fv107_scimitar uk_fv107_scimitar_mk2 uk_fv510_isv uk_fv721_fox uk_khalid uk_m1a1_aim_abrams uk_m1a2_sep3_abrams uk_m3a1_stuart uk_rooikat_105_td uk_rooikat_76 uk_rooikat_mttd uk_shir_2 uk_t_90s_bheeshma uk_ttd uk_vfm_5 uk_vickers_mk7 uk_vickers_mk_11 us_ags_teledyne us_amx_13_75 us_amx_13_90 us_ccvl us_efv_p1 us_himag us_hstv_l us_losat_ccv us_m10_booker_late us_m1128_mgs us_m1128_wolfpack us_m1134 us_m18_hellcat us_m18_hellcat_black_cat us_m18_hellcat_black_cat_race us_m18_hellcat_kit_3rank us_m18_super_hellcat us_m1_abrams us_m1_abrams_kvt us_m1_ip_abrams us_m1a1_abrams us_m1a1_abrams_yt_cup_2019 us_m1a1_aim_abrams us_m1a1_hc_abrams us_m1a1_hc_usmc us_m1a1_hc_usmc_sm us_m1a2_abrams us_m1a2_sep2_abrams us_m1a2_sep2_abrams_trophy us_m1a2_sep3_abrams us_m1a2_sep_abrams us_m22_locust us_m2_medium us_m2a2 us_m2a4 us_m2a4_1st_armor_div us_m3_bradley us_m3a1_stuart us_m3a1_stuart_nvidia us_m3a1_stuart_usmc us_m3a3_bradley us_m41_walker_bulldog us_m551 us_m551_76 us_m60a3_slep us_m8_scott us_m8_scott_snowball us_m8a1 us_m901_itv us_mbt_70 us_merkava_mk_3d us_rdf_lt us_stingray us_stingray_2 us_t114 us_t55e1 us_t86 us_t92 us_xm1_chrysler us_xm1_gm us_xm_8 us_xm_800t us_xm_803 ussr_2s1 ussr_2s19_m1 ussr_2s19_m2 ussr_2s25 ussr_2s25m ussr_2s38 ussr_9p149 ussr_9p157 ussr_aero_nkl_26 ussr_aero_nkl_26_42 ussr_bmd_4 ussr_bmd_4m ussr_bmd_4m2 ussr_bmp_1 ussr_bmp_2 ussr_bmp_2m ussr_bmp_3 ussr_bmpt ussr_bmpt_72 ussr_bt_7_1937 ussr_bt_7_1937_td ussr_bt_7_m ussr_bt_7_m_816 ussr_bt_7a_f32 ussr_btr_80a ussr_btr_82at ussr_btr_90_2004 ussr_object_120 ussr_object_292 ussr_object_685 ussr_object_775 ussr_object_906 ussr_pt_76_57 ussr_su_100p ussr_su_57 ussr_t_64_b_1984 ussr_t_64a_1971 ussr_t_72b3_2011 ussr_t_72b3_2017_race ussr_t_72b3_arena ussr_t_72b3_arena_m ussr_t_80b ussr_t_80bv_rm ussr_t_80bvm ussr_t_80u ussr_t_80u_race ussr_t_80u_yt_cup_2019 ussr_t_80ud ussr_t_80ue1 ussr_t_80ue1_sm ussr_t_80uk ussr_t_80um2 ussr_t_90a ussr_t_90m_2020 ussr_t_90m_arena_m ussr_type_62".split())


def _wc_openings(mode, policy, draw, openings, members):
    if (mode.get("id") != "offline_army_realistic" or mode.get("group") != "army"
            or mode.get("difficulty") != "realistic" or mode.get("eventId")
            or mode.get("cooperative") or mode.get("customMode") or mode.get("tokyo")
            or mode.get("infantryUnits") or (mode.get("map") or {}).get("escalation")
            or not members):
        return None
    settings = (policy.get("modSettings") or {}).get("wop.fc")
    if not isinstance(settings, dict) or settings.get("command") is not True:
        return None
    try:
        from core.wop_firecontrol import DATA
    except ImportError:
        return None
    if not isinstance(DATA, dict) or DATA.get("version") != "2.1.3":
        return None
    # Preserve all native draws, including BR compensation, before resolving ties.
    wave = [draw.choose(openings, lambda n: openings[n][1]) for _ in members]
    refill = mode.get("aiForceRefill") and mode.get("aiOpeningSPAA") and not mode.get("disableAiSpaa")
    slots = range(len(wave)-1, -1, -1) if refill else range(len(wave))
    need = min(len(wave), 3 if refill or len(wave) >= 10 else 2) - sum(n in _WC_FAST for n in wave)
    if need <= 0:
        return wave
    free = [n for n in openings if n in _WC_FAST and not draw.usage[n]]
    for i in slots:
        original = wave[i]
        if original in _WC_FAST:
            continue
        alt = next((n for n in free if openings[n] == openings[original]), None)
        if alt is not None:
            wave[i] = alt
            free.remove(alt)
            need -= 1
            if not need:
                break
    # A country may lack mobile vehicles at this exact BR. Trade target tiers
    # only when both countries have legal, unused native anchors at the other tier.
    if need:
        spare = [n for n in openings if not draw.usage[n] and n not in wave]
        for i in slots:
            original = wave[i]
            if original in _WC_FAST:
                continue
            nation, br, floor = openings[original]
            for j in slots:
                other = wave[j]
                country, target, lower = openings[other]
                if country == nation or target == br or other in _WC_FAST:
                    continue
                alt = next((n for n in spare if n in _WC_FAST and openings[n] == (nation, target, lower)), None)
                if alt is None:
                    continue
                choices = [n for n in spare if openings[n] == (country, br, floor)]
                if not choices:
                    continue
                partner = min(choices, key=lambda n: (n in _WC_FAST) != (need > 1))
                wave[i], wave[j] = alt, partner
                spare.remove(alt)
                spare.remove(partner)
                need -= 1 + int(partner in _WC_FAST)
                break
            if need <= 0:
                break
    return wave


