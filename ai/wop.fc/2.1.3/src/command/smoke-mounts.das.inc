// Each bit denotes a model-specific exclusive smoke rocket mount, not its trigger ID.
[never_inline]
def public wc210_smoke_mask(cls:string) : int
  if cls=="tankmodels/it_44m_zrinyi_1" || cls=="tankmodels/sw_pvrbv_551" || cls=="tankmodels/uk_valentine_mk_9" || cls=="tankmodels/ussr_btr_90_2004" || cls=="tankmodels/ussr_valentine_mk_9"
    return 2
  if cls=="tankmodels/cn_hj_9" || cls=="tankmodels/fr_amx_13_75" || cls=="tankmodels/fr_amx_13_90" || cls=="tankmodels/fr_amx_13_fl_11" || cls=="tankmodels/fr_m4a1_sherman_fl_10" || cls=="tankmodels/fr_pzkpfw_v_panther_dauphine" || cls=="tankmodels/fr_vcac_mephisto"
    return 4
  if cls=="tankmodels/germ_jgdpz_iv_l48" || cls=="tankmodels/germ_panther_ii" || cls=="tankmodels/germ_pz_iv_l70" || cls=="tankmodels/germ_pz_iv_l70_a" || cls=="tankmodels/germ_pzkpfw_iii_ausf_f" || cls=="tankmodels/germ_pzkpfw_iii_ausf_j" || cls=="tankmodels/germ_pzkpfw_iii_ausf_j_l42"
    return 4
  if cls=="tankmodels/germ_pzkpfw_iii_ausf_j_td" || cls=="tankmodels/germ_pzkpfw_iii_ausf_m" || cls=="tankmodels/germ_pzkpfw_iii_ausf_n" || cls=="tankmodels/germ_pzkpfw_iv_ausf_c" || cls=="tankmodels/germ_pzkpfw_iv_ausf_e" || cls=="tankmodels/germ_pzkpfw_iv_ausf_f" || cls=="tankmodels/germ_pzkpfw_iv_ausf_f2"
    return 4
  if cls=="tankmodels/germ_pzkpfw_iv_ausf_g" || cls=="tankmodels/germ_pzkpfw_iv_ausf_j" || cls=="tankmodels/germ_pzkpfw_vi_ausf_b_tiger_iih" || cls=="tankmodels/germ_pzkpfw_vi_ausf_b_tiger_iip" || cls=="tankmodels/germ_pzkpfw_vi_ausf_h1_tiger" || cls=="tankmodels/germ_pzkpfw_vi_ausf_h1_tiger_animal_version" || cls=="tankmodels/germ_pzkpfw_vi_ausf_h1_tiger_east"
    return 4
  if cls=="tankmodels/germ_pzkpfw_vi_ausf_h1_tiger_west" || cls=="tankmodels/germ_pzkpfw_v_ausf_a_panther" || cls=="tankmodels/germ_pzkpfw_v_ausf_d_panther" || cls=="tankmodels/germ_pzkpfw_v_ausf_f_panther" || cls=="tankmodels/germ_pzkpfw_v_ausf_g_panther" || cls=="tankmodels/germ_sdkfz_234_2" || cls=="tankmodels/germ_sdkfz_234_2_mod"
    return 4
  if cls=="tankmodels/germ_sdkfz_234_2_td" || cls=="tankmodels/germ_vk_3002m" || cls=="tankmodels/il_amx_13_75" || cls=="tankmodels/it_40_43m_zrinyi_2" || cls=="tankmodels/it_40m_turan_1" || cls=="tankmodels/it_41m_turan_2" || cls=="tankmodels/it_43m_turan_3"
    return 4
  if cls=="tankmodels/it_aubl_74_60_70m" || cls=="tankmodels/it_c13_t90" || cls=="tankmodels/it_fiat_6614_106sr" || cls=="tankmodels/it_fiat_6614_firos" || cls=="tankmodels/it_fiat_6616_cockerill" || cls=="tankmodels/it_pzkpfw_iii_ausf_n" || cls=="tankmodels/it_pzkpfw_iv_ausf_g"
    return 4
  if cls=="tankmodels/it_stug_iii_ausf_g" || cls=="tankmodels/it_vcc_80_hitfist_60" || cls=="tankmodels/sw_charioteer_mk_7" || cls=="tankmodels/sw_kungstiger" || cls=="tankmodels/sw_pbv_302_bill" || cls=="tankmodels/sw_pzkpfw_iv_ausf_j" || cls=="tankmodels/sw_sav_fm48"
    return 4
  if cls=="tankmodels/sw_strf_90c" || cls=="tankmodels/uk_a17_mk_1_tetrarch" || cls=="tankmodels/uk_a25_mk_8" || cls=="tankmodels/uk_a_12_mk_2_matilda_2" || cls=="tankmodels/uk_a_13_mk1" || cls=="tankmodels/uk_a_13_mk1_3rd_rtr" || cls=="tankmodels/uk_a_13_mk2"
    return 4
  if cls=="tankmodels/uk_a_13_mk2_1939" || cls=="tankmodels/uk_as_90_mk_2" || cls=="tankmodels/uk_centurion_mk_1" || cls=="tankmodels/uk_charioteer_mk_7" || cls=="tankmodels/uk_daimler_mk_2" || cls=="tankmodels/uk_g6_spg" || cls=="tankmodels/uk_sarc_mk4_a"
    return 4
  if cls=="tankmodels/uk_ttd" || cls=="tankmodels/uk_valentine_mk_11" || cls=="tankmodels/uk_vickers_gbt_155" || cls=="tankmodels/us_amx_13_75" || cls=="tankmodels/us_amx_13_90" || cls=="tankmodels/us_m901_itv" || cls=="tankmodels/us_t18_e2"
    return 4
  if cls=="tankmodels/ussr_a_12_mk_2_matilda_2a_f96" || cls=="tankmodels/ussr_asu_85" || cls=="tankmodels/ussr_pt_76_57" || cls=="tankmodels/ussr_pzkpfw_iii_ausf_j_l42" || cls=="tankmodels/ussr_pzkpfw_v"
    return 4
  if cls=="tankmodels/cn_cm_34" || cls=="tankmodels/cn_m3a3_stuart" || cls=="tankmodels/cn_m3a3_stuart_1st_ptg" || cls=="tankmodels/cn_m_41d" || cls=="tankmodels/cn_ptz_89" || cls=="tankmodels/fr_aml_90" || cls=="tankmodels/fr_amx_13_75_ss11"
    return 8
  if cls=="tankmodels/fr_amx_13_chaffee" || cls=="tankmodels/fr_amx_13_hot" || cls=="tankmodels/fr_amx_30_super" || cls=="tankmodels/fr_amx_50_surbaisse" || cls=="tankmodels/fr_amx_elc_bis" || cls=="tankmodels/fr_crusader_mk_2" || cls=="tankmodels/fr_embt"
    return 8
  if cls=="tankmodels/fr_leclerc_azur" || cls=="tankmodels/fr_leclerc_s1" || cls=="tankmodels/fr_leclerc_s2" || cls=="tankmodels/fr_leclerc_sxxi" || cls=="tankmodels/fr_leopard_2a4nl" || cls=="tankmodels/fr_leopard_2a4nl_les" || cls=="tankmodels/fr_m3a3_stuart"
    return 8
  if cls=="tankmodels/fr_m4a3_105_sherman" || cls=="tankmodels/fr_marder_clovis" || cls=="tankmodels/fr_marder_df_105" || cls=="tankmodels/fr_mars_15" || cls=="tankmodels/fr_panhard_ebr_1951" || cls=="tankmodels/fr_panhard_ebr_1954" || cls=="tankmodels/fr_panhard_ebr_1963"
    return 8
  if cls=="tankmodels/fr_sk105_a2" || cls=="tankmodels/germ_embt" || cls=="tankmodels/germ_infanterie_kampfpanzer_churchill" || cls=="tankmodels/germ_jaguar_2" || cls=="tankmodels/germ_le_kpz_m41" || cls=="tankmodels/germ_leopard_2a4" || cls=="tankmodels/germ_leopard_2a4_pzbtl_123"
    return 8
  if cls=="tankmodels/germ_leopard_2a4m_can" || cls=="tankmodels/germ_leopard_2a4m_can_sm" || cls=="tankmodels/germ_leopard_2av" || cls=="tankmodels/germ_marder_clovis" || cls=="tankmodels/germ_marder_df_105" || cls=="tankmodels/germ_panzerbefelhswagen_jagdpanther" || cls=="tankmodels/germ_panzerjager_panther"
    return 8
  if cls=="tankmodels/germ_panzerjager_panther_g2" || cls=="tankmodels/germ_panzerjager_tiger" || cls=="tankmodels/germ_pzkpfw_38t_marder_iii" || cls=="tankmodels/germ_pzkpfw_38t_ausf_f" || cls=="tankmodels/germ_pzkpfw_iii_ausf_b" || cls=="tankmodels/germ_pzkpfw_iii_ausf_e" || cls=="tankmodels/germ_pzkpfw_maus"
    return 8
  if cls=="tankmodels/germ_pzkpfw_vi_ausf_b_tiger_iih_kwk46" || cls=="tankmodels/germ_pzkpfw_vi_ausf_b_tiger_iih_sla" || cls=="tankmodels/germ_pzkpfw_vi_ausf_e_tiger" || cls=="tankmodels/germ_pzkpfw_e_100" || cls=="tankmodels/germ_pzsflk40_sturer_emil" || cls=="tankmodels/germ_raketenjagdpanzer_2_hot" || cls=="tankmodels/germ_ru251"
    return 8
  if cls=="tankmodels/germ_schutzenpanzer_puma" || cls=="tankmodels/germ_schutzenpanzer_puma_vjtf" || cls=="tankmodels/germ_schutzenpanzer_puma_vjtf_mod" || cls=="tankmodels/germ_sk105_a2" || cls=="tankmodels/germ_stug_iii_ausf_a" || cls=="tankmodels/germ_stug_iii_ausf_f" || cls=="tankmodels/germ_stug_iii_ausf_g"
    return 8
  if cls=="tankmodels/germ_stuh_iii_ausf_g" || cls=="tankmodels/germ_sturmmorser_sturmtiger" || cls=="tankmodels/germ_sturmmorser_sturmtiger_event" || cls=="tankmodels/il_aml_90" || cls=="tankmodels/il_hunter_afv" || cls=="tankmodels/il_m_51" || cls=="tankmodels/il_m_51_w"
    return 8
  if cls=="tankmodels/it_fiat_6616_ub" || cls=="tankmodels/it_leopard_2a4" || cls=="tankmodels/it_m15_42" || cls=="tankmodels/it_m3a3_stuart" || cls=="tankmodels/it_p_26_40" || cls=="tankmodels/it_p_40" || cls=="tankmodels/it_semovente_m42_75_34"
    return 8
  if cls=="tankmodels/it_semovente_m43_105" || cls=="tankmodels/it_semovente_m43_105_leoncello" || cls=="tankmodels/it_semovente_m43_75_34" || cls=="tankmodels/it_semovente_m43_75_46" || cls=="tankmodels/it_sherman_75_37" || cls=="tankmodels/it_sherman_vii" || cls=="tankmodels/it_sherman_vc_firefly"
    return 8
  if cls=="tankmodels/jp_btr_3e1" || cls=="tankmodels/jp_stingray" || cls=="tankmodels/jp_type_95_ha_go_commander" || cls=="tankmodels/sw_a_34_comet" || cls=="tankmodels/sw_cv_90105" || cls=="tankmodels/sw_cv_90105_tml" || cls=="tankmodels/sw_cv_90120"
    return 8
  if cls=="tankmodels/sw_leopard_2a4_fin" || cls=="tankmodels/sw_strv121b_christian2" || cls=="tankmodels/sw_strv_101" || cls=="tankmodels/sw_strv_74" || cls=="tankmodels/sw_strv_81" || cls=="tankmodels/uk_a27m_cromwell_1" || cls=="tankmodels/uk_a27m_cromwell_5"
    return 8
  if cls=="tankmodels/uk_a27m_cromwell_5_rp3" || cls=="tankmodels/uk_a30_challenger" || cls=="tankmodels/uk_a_22_mk_1_churchill_1941" || cls=="tankmodels/uk_a_22b_mk_3_churchill_1942" || cls=="tankmodels/uk_a_22f_mk_7_churchill_1944" || cls=="tankmodels/uk_a_22f_mk_7_churchill_crocodile" || cls=="tankmodels/uk_a_33_excelsior"
    return 8
  if cls=="tankmodels/uk_a_34_comet" || cls=="tankmodels/uk_a_34_comet_iron_duke" || cls=="tankmodels/uk_a_43_black_prince" || cls=="tankmodels/uk_armored_car_aec_mk_2" || cls=="tankmodels/uk_badger" || cls=="tankmodels/uk_centurion_action_x" || cls=="tankmodels/uk_centurion_mk_10"
    return 8
  if cls=="tankmodels/uk_centurion_mk_2" || cls=="tankmodels/uk_centurion_mk_3" || cls=="tankmodels/uk_centurion_mk_5_avre_era" || cls=="tankmodels/uk_challenger_2_dorchester" || cls=="tankmodels/uk_churchill_avre" || cls=="tankmodels/uk_churchill_na75" || cls=="tankmodels/uk_crusader_mk_2"
    return 8
  if cls=="tankmodels/uk_crusader_mk_2_the_saint" || cls=="tankmodels/uk_crusader_mk_3" || cls=="tankmodels/uk_eland_90_mk_7" || cls=="tankmodels/uk_fv107_scimitar" || cls=="tankmodels/uk_fv107_scimitar_mk2" || cls=="tankmodels/uk_fv221_caernarvon" || cls=="tankmodels/uk_fv4004_conway"
    return 8
  if cls=="tankmodels/uk_fv4202" || cls=="tankmodels/uk_fv721_fox" || cls=="tankmodels/uk_marmon_herrington_mk_6_6pdr" || cls=="tankmodels/uk_mk1_grant" || cls=="tankmodels/uk_olifant_mk_2" || cls=="tankmodels/uk_olifant_optimering" || cls=="tankmodels/uk_ratel_90"
    return 8
  if cls=="tankmodels/uk_ratel_zt3" || cls=="tankmodels/uk_rooikat_105_td" || cls=="tankmodels/uk_rooikat_76" || cls=="tankmodels/uk_sherman_ic_firefly" || cls=="tankmodels/uk_sherman_vc_firefly" || cls=="tankmodels/uk_sherman_vc_firefly_kit_3rank" || cls=="tankmodels/uk_tog_2"
    return 8
  if cls=="tankmodels/uk_valentine_mk_1" || cls=="tankmodels/uk_vickers_mk7" || cls=="tankmodels/us_ags_teledyne" || cls=="tankmodels/us_ccvl" || cls=="tankmodels/us_efv_p1" || cls=="tankmodels/us_lvt_a1_m24" || cls=="tankmodels/us_m24_chaffee"
    return 8
  if cls=="tankmodels/us_m24_chaffee_tl" || cls=="tankmodels/us_m3_bradley" || cls=="tankmodels/us_m4a2_1944_germ" || cls=="tankmodels/us_m4a2_sherman" || cls=="tankmodels/us_m4a3_105_sherman" || cls=="tankmodels/us_m551" || cls=="tankmodels/us_m551_76"
    return 8
  if cls=="tankmodels/us_mk1_grant" || cls=="tankmodels/us_stingray" || cls=="tankmodels/us_stingray_2" || cls=="tankmodels/us_t14" || cls=="tankmodels/us_xm_8" || cls=="tankmodels/ussr_2s25" || cls=="tankmodels/ussr_2s38"
    return 8
  if cls=="tankmodels/ussr_bmp_2m" || cls=="tankmodels/ussr_object_268" || cls=="tankmodels/ussr_object_416" || cls=="tankmodels/ussr_object_685" || cls=="tankmodels/ussr_t_34_100" || cls=="tankmodels/ussr_t_34_85_stp_s53" || cls=="tankmodels/ussr_t_44_100"
    return 8
  if cls=="tankmodels/cn_cm11" || cls=="tankmodels/cn_cm_25" || cls=="tankmodels/cn_is_2_1944" || cls=="tankmodels/cn_m60a3_tts" || cls=="tankmodels/cn_mbt2000" || cls=="tankmodels/cn_mbt2000_sm" || cls=="tankmodels/cn_oplot_t"
    return 16
  if cls=="tankmodels/cn_plz_05" || cls=="tankmodels/cn_plz_45" || cls=="tankmodels/cn_ptl_02" || cls=="tankmodels/cn_t_80ud_478be" || cls=="tankmodels/cn_type_59d" || cls=="tankmodels/cn_type_62" || cls=="tankmodels/cn_type_69_2a"
    return 16
  if cls=="tankmodels/cn_type_69_2g" || cls=="tankmodels/cn_type_86" || cls=="tankmodels/cn_vt_4" || cls=="tankmodels/cn_vt_4b" || cls=="tankmodels/cn_vt_5" || cls=="tankmodels/cn_wma_301" || cls=="tankmodels/cn_wz_1001"
    return 16
  if cls=="tankmodels/cn_zbd_04" || cls=="tankmodels/cn_zbd_04a" || cls=="tankmodels/cn_ztl_11" || cls=="tankmodels/cn_ztz_59a" || cls=="tankmodels/cn_ztz_88a" || cls=="tankmodels/cn_ztz_88b" || cls=="tankmodels/cn_ztz_96"
    return 16
  if cls=="tankmodels/cn_ztz_96a" || cls=="tankmodels/cn_ztz_96a_prot" || cls=="tankmodels/cn_ztz_96a_race" || cls=="tankmodels/cn_ztz_96b" || cls=="tankmodels/cn_ztz_99" || cls=="tankmodels/cn_ztz_99_w" || cls=="tankmodels/cn_ztz_99a"
    return 16
  if cls=="tankmodels/cn_ztz_99b" || cls=="tankmodels/fr_amx_10rc" || cls=="tankmodels/fr_amx_30" || cls=="tankmodels/fr_amx_30_1972" || cls=="tankmodels/fr_amx_30_acra" || cls=="tankmodels/fr_amx_30_auf_1" || cls=="tankmodels/fr_amx_30_b2"
    return 16
  if cls=="tankmodels/fr_amx_30_b2_brenus" || cls=="tankmodels/fr_amx_32" || cls=="tankmodels/fr_amx_32_105" || cls=="tankmodels/fr_amx_40" || cls=="tankmodels/fr_amx_50_1950" || cls=="tankmodels/fr_bat_chat_25t" || cls=="tankmodels/fr_cv_9035_nl"
    return 16
  if cls=="tankmodels/fr_leopard_1a5be" || cls=="tankmodels/fr_leopard_2a5nl" || cls=="tankmodels/fr_leopard_2a6nl" || cls=="tankmodels/fr_msc" || cls=="tankmodels/fr_vextra_105" || cls=="tankmodels/germ_bmp_1_ddr" || cls=="tankmodels/germ_boxer_3105"
    return 16
  if cls=="tankmodels/germ_boxer_swatrinf" || cls=="tankmodels/germ_kanonenjagdpanzer" || cls=="tankmodels/germ_kpz_70" || cls=="tankmodels/germ_kpz_t72m1" || cls=="tankmodels/germ_leopard_1a3" || cls=="tankmodels/germ_leopard_1a5" || cls=="tankmodels/germ_leopard_2a5"
    return 16
  if cls=="tankmodels/germ_leopard_2a5_yt_cup_2019" || cls=="tankmodels/germ_leopard_2a6" || cls=="tankmodels/germ_leopard_2a7v" || cls=="tankmodels/germ_leopard_2a8" || cls=="tankmodels/germ_leopard_2k" || cls=="tankmodels/germ_leopard_2pl" || cls=="tankmodels/germ_leopard_i"
    return 16
  if cls=="tankmodels/germ_leopard_i_a1" || cls=="tankmodels/germ_leopard_a1a1_120" || cls=="tankmodels/germ_leopard_c2_mexas" || cls=="tankmodels/germ_m109g" || cls=="tankmodels/germ_mkpz_m47" || cls=="tankmodels/germ_mkpz_m48a2c" || cls=="tankmodels/germ_mkpz_m48a2ga2"
    return 16
  if cls=="tankmodels/germ_mkpz_super_m48" || cls=="tankmodels/germ_pzh_2000" || cls=="tankmodels/germ_radpanzer_90" || cls=="tankmodels/germ_raketenjagdpanzer_2" || cls=="tankmodels/germ_sppz2_luchs_a2" || cls=="tankmodels/germ_spz_12_3" || cls=="tankmodels/germ_th_400"
    return 16
  if cls=="tankmodels/germ_thyssen_henschel_tam" || cls=="tankmodels/germ_thyssen_henschel_tam_2c" || cls=="tankmodels/germ_thyssen_henschel_tam_2ip" || cls=="tankmodels/germ_vilkas" || cls=="tankmodels/il_leopard_2a6_hel" || cls=="tankmodels/il_magach_3" || cls=="tankmodels/il_magach_6b"
    return 16
  if cls=="tankmodels/il_magach_6b_gal" || cls=="tankmodels/il_magach_6c" || cls=="tankmodels/il_magach_6m" || cls=="tankmodels/il_magach_6r" || cls=="tankmodels/it_ariete_amv_pt1" || cls=="tankmodels/it_b1_centauro" || cls=="tankmodels/it_btr_80a_hungary"
    return 16
  if cls=="tankmodels/it_c1_ariete" || cls=="tankmodels/it_c1_ariete_certezza" || cls=="tankmodels/it_c1_ariete_preserie" || cls=="tankmodels/it_c1_ariete_pso" || cls=="tankmodels/it_dardo_vcc" || cls=="tankmodels/it_kf_41" || cls=="tankmodels/it_leopard_1a2"
    return 16
  if cls=="tankmodels/it_leopard_1a5" || cls=="tankmodels/it_leopard_2a7_hungary" || cls=="tankmodels/it_m109g" || cls=="tankmodels/it_m60a1_ariete" || cls=="tankmodels/it_of_40_mk_1" || cls=="tankmodels/it_of_40_mk_2a" || cls=="tankmodels/it_of_40_mtca"
    return 16
  if cls=="tankmodels/it_palmaria" || cls=="tankmodels/it_pzh_2000" || cls=="tankmodels/it_pzh_2000_hu" || cls=="tankmodels/it_t_72m1" || cls=="tankmodels/it_vcc_80_hitfist_30" || cls=="tankmodels/it_vrcc_centauro" || cls=="tankmodels/jp_bmp_3f"
    return 16
  if cls=="tankmodels/jp_harimau" || cls=="tankmodels/jp_icv_ifv_prototype" || cls=="tankmodels/jp_icv_prototype" || cls=="tankmodels/jp_leopard_2ri" || cls=="tankmodels/jp_m60a3_tts" || cls=="tankmodels/jp_oplot_t" || cls=="tankmodels/jp_st_b1"
    return 16
  if cls=="tankmodels/jp_tkx_prot" || cls=="tankmodels/jp_type_10" || cls=="tankmodels/jp_type_10_prototype" || cls=="tankmodels/jp_type_16" || cls=="tankmodels/jp_type_16_mcv_prot" || cls=="tankmodels/jp_type_16_mod" || cls=="tankmodels/jp_type_61"
    return 16
  if cls=="tankmodels/jp_type_61_mod" || cls=="tankmodels/jp_type_74" || cls=="tankmodels/jp_type_74_c" || cls=="tankmodels/jp_type_74_f" || cls=="tankmodels/jp_type_74_mod_g_kai" || cls=="tankmodels/jp_type_74_red_star" || cls=="tankmodels/jp_type_87_rcv"
    return 16
  if cls=="tankmodels/jp_type_87_rcv_prot" || cls=="tankmodels/jp_type_89" || cls=="tankmodels/jp_type_90" || cls=="tankmodels/jp_type_90b" || cls=="tankmodels/jp_type_90b_camo" || cls=="tankmodels/jp_type_90b_sm" || cls=="tankmodels/sw_bmp_2md"
    return 16
  if cls=="tankmodels/sw_cv_9030_fin" || cls=="tankmodels/sw_cv_9035_dk" || cls=="tankmodels/sw_cv_90_mk4" || cls=="tankmodels/sw_ikv_91" || cls=="tankmodels/sw_ikv_91_105" || cls=="tankmodels/sw_leopard_2a6nl" || cls=="tankmodels/sw_leopard_2a8no"
    return 16
  if cls=="tankmodels/sw_patria_amv_ctcv_105" || cls=="tankmodels/sw_patria_bmp_3" || cls=="tankmodels/sw_strf_9056" || cls=="tankmodels/sw_strf_90b" || cls=="tankmodels/sw_strv_103a" || cls=="tankmodels/sw_strv_103c" || cls=="tankmodels/sw_strv_104"
    return 16
  if cls=="tankmodels/sw_strv_105" || cls=="tankmodels/sw_strv_121" || cls=="tankmodels/sw_strv_122" || cls=="tankmodels/sw_strv_122b_plss" || cls=="tankmodels/sw_strv_122b_plus" || cls=="tankmodels/sw_strv_81_rb52" || cls=="tankmodels/sw_t_54_1951"
    return 16
  if cls=="tankmodels/sw_t_55m" || cls=="tankmodels/sw_t_72m1" || cls=="tankmodels/sw_t_80u" || cls=="tankmodels/uk_ajax" || cls=="tankmodels/uk_arjun_mk1" || cls=="tankmodels/uk_boxer_crv_block2" || cls=="tankmodels/uk_centurion_mk_3_ss11"
    return 16
  if cls=="tankmodels/uk_challenger_1" || cls=="tankmodels/uk_challenger_1_mk_3_gulf" || cls=="tankmodels/uk_challenger_2_bn" || cls=="tankmodels/uk_challenger_2_lep" || cls=="tankmodels/uk_challenger_2_megatron" || cls=="tankmodels/uk_challenger_2_megatron_sm" || cls=="tankmodels/uk_challenger_2_tes"
    return 16
  if cls=="tankmodels/uk_challenger_2e" || cls=="tankmodels/uk_challenger_ii" || cls=="tankmodels/uk_challenger_ii_yt_cup_2019" || cls=="tankmodels/uk_challenger_mk_3" || cls=="tankmodels/uk_chieftain_mk_10" || cls=="tankmodels/uk_conqueror_mk_2" || cls=="tankmodels/uk_desert_warrior"
    return 16
  if cls=="tankmodels/uk_fv438_swingfire" || cls=="tankmodels/uk_fv510_isv" || cls=="tankmodels/uk_m1a1_aim_abrams" || cls=="tankmodels/uk_olifant_mk_1a" || cls=="tankmodels/uk_ratel_20" || cls=="tankmodels/uk_shir_2" || cls=="tankmodels/uk_t_90s_bheeshma"
    return 16
  if cls=="tankmodels/uk_vfm_5" || cls=="tankmodels/uk_vickers_mbt_mk_1" || cls=="tankmodels/uk_vickers_mk_11" || cls=="tankmodels/uk_vijayanta" || cls=="tankmodels/us_hstv_l" || cls=="tankmodels/us_m10_booker_late" || cls=="tankmodels/us_m1128_mgs"
    return 16
  if cls=="tankmodels/us_m1128_wolfpack" || cls=="tankmodels/us_m1134" || cls=="tankmodels/us_m1296_dragoon" || cls=="tankmodels/us_m1_abrams" || cls=="tankmodels/us_m1_abrams_kvt" || cls=="tankmodels/us_m1_ip_abrams" || cls=="tankmodels/us_m1a1_abrams"
    return 16
  if cls=="tankmodels/us_m1a1_abrams_yt_cup_2019" || cls=="tankmodels/us_m1a1_aim_abrams" || cls=="tankmodels/us_m1a1_hc_abrams" || cls=="tankmodels/us_m1a1_hc_usmc" || cls=="tankmodels/us_m1a1_hc_usmc_sm" || cls=="tankmodels/us_m3a3_bradley" || cls=="tankmodels/us_m60a1_rise_mod"
    return 16
  if cls=="tankmodels/us_m60a1_rise_passive_era" || cls=="tankmodels/us_m60a2" || cls=="tankmodels/us_m60a3_tts" || cls=="tankmodels/us_magach_3" || cls=="tankmodels/us_mbt_70" || cls=="tankmodels/us_rdf_lt" || cls=="tankmodels/ussr_2s19_m1"
    return 16
  if cls=="tankmodels/ussr_2s19_m2" || cls=="tankmodels/ussr_2s25m" || cls=="tankmodels/ussr_bmd_4" || cls=="tankmodels/ussr_bmd_4m" || cls=="tankmodels/ussr_bmd_4m2" || cls=="tankmodels/ussr_bmp_1" || cls=="tankmodels/ussr_bmp_2"
    return 16
  if cls=="tankmodels/ussr_bmp_3" || cls=="tankmodels/ussr_bmpt_72" || cls=="tankmodels/ussr_btr_80a" || cls=="tankmodels/ussr_btr_82at" || cls=="tankmodels/ussr_is_2_1944" || cls=="tankmodels/ussr_is_2_1944_321" || cls=="tankmodels/ussr_is_2_1944_revenge"
    return 16
  if cls=="tankmodels/ussr_is_2m_kit_4rank" || cls=="tankmodels/ussr_is_3" || cls=="tankmodels/ussr_is_4m" || cls=="tankmodels/ussr_su_122_54" || cls=="tankmodels/ussr_t_10a" || cls=="tankmodels/ussr_t_10m" || cls=="tankmodels/ussr_t_54_1947"
    return 16
  if cls=="tankmodels/ussr_t_54_1949" || cls=="tankmodels/ussr_t_54_1951" || cls=="tankmodels/ussr_t_55_am" || cls=="tankmodels/ussr_t_55_amd_1" || cls=="tankmodels/ussr_t_62m1" || cls=="tankmodels/ussr_t_64_b_1984" || cls=="tankmodels/ussr_t_72a"
    return 16
  if cls=="tankmodels/ussr_t_72av_turms" || cls=="tankmodels/ussr_t_72b" || cls=="tankmodels/ussr_t_72b3_2011" || cls=="tankmodels/ussr_t_72b3_2017_race" || cls=="tankmodels/ussr_t_72b3_arena" || cls=="tankmodels/ussr_t_72b3_arena_m" || cls=="tankmodels/ussr_t_72b_1989"
    return 16
  if cls=="tankmodels/ussr_t_72m2_moderna" || cls=="tankmodels/ussr_t_80b" || cls=="tankmodels/ussr_t_80bv_rm" || cls=="tankmodels/ussr_t_80bvm" || cls=="tankmodels/ussr_t_80u" || cls=="tankmodels/ussr_t_80u_yt_cup_2019" || cls=="tankmodels/ussr_t_80ud"
    return 16
  if cls=="tankmodels/ussr_t_80ue1" || cls=="tankmodels/ussr_t_80ue1_sm" || cls=="tankmodels/ussr_t_80uk" || cls=="tankmodels/ussr_t_80um2" || cls=="tankmodels/ussr_t_90a" || cls=="tankmodels/ussr_t_90m_2020" || cls=="tankmodels/ussr_t_90m_arena_m"
    return 16
  if cls=="tankmodels/ussr_type_62"
    return 16
  if cls=="tankmodels/il_eitan" || cls=="tankmodels/il_namer_rcws_30" || cls=="tankmodels/uk_a39_tortoise" || cls=="tankmodels/uk_marmon_herrington_mk_6_2pdr"
    return 24
  if cls=="tankmodels/cn_al_khalid_1" || cls=="tankmodels/cn_m1a2t" || cls=="tankmodels/cn_qn506" || cls=="tankmodels/fr_vbci2_mct30" || cls=="tankmodels/fr_vbci_philoctetes" || cls=="tankmodels/germ_marder_1a1" || cls=="tankmodels/germ_marder_1a3"
    return 32
  if cls=="tankmodels/il_centurion_mk_5_shot" || cls=="tankmodels/il_magach_3_idf" || cls=="tankmodels/il_sabra_mk1" || cls=="tankmodels/it_c1_ariete_hitfact_mk2" || cls=="tankmodels/it_centauro_2" || cls=="tankmodels/it_centauro_mgs_120" || cls=="tankmodels/it_centauro_rgo_120"
    return 32
  if cls=="tankmodels/it_freccia" || cls=="tankmodels/it_freccia_hitfist_ows" || cls=="tankmodels/it_vbc_pt2" || cls=="tankmodels/sw_leopard_1a5no" || cls=="tankmodels/uk_chieftain_900" || cls=="tankmodels/uk_chieftain_mk_3" || cls=="tankmodels/uk_chieftain_mk_5"
    return 32
  if cls=="tankmodels/uk_fv102_striker" || cls=="tankmodels/uk_khalid" || cls=="tankmodels/uk_m1a2_sep3_abrams" || cls=="tankmodels/uk_vickers_mbt_mk_3" || cls=="tankmodels/us_m1a2_abrams" || cls=="tankmodels/us_m1a2_sep2_abrams" || cls=="tankmodels/us_m1a2_sep2_abrams_trophy"
    return 32
  if cls=="tankmodels/us_m1a2_sep3_abrams" || cls=="tankmodels/us_m1a2_sep_abrams" || cls=="tankmodels/us_m60_120s" || cls=="tankmodels/us_m60a3_slep" || cls=="tankmodels/us_xm_803"
    return 32
  if cls=="tankmodels/germ_th_800_bismark"
    return 40
  if cls=="tankmodels/germ_leopard_2a5_pso" || cls=="tankmodels/il_centurion_shot_kal_d" || cls=="tankmodels/il_magach_5" || cls=="tankmodels/uk_centurion_shot_kal_d"
    return 48
  if cls=="tankmodels/il_namer_tsrikhon"
    return 56
  if cls=="tankmodels/il_magach_6b_gal_batash" || cls=="tankmodels/il_magach_7c" || cls=="tankmodels/il_merkava_mk_1" || cls=="tankmodels/us_merkava_mk_1" || cls=="tankmodels/ussr_bmpt"
    return 64
  if cls=="tankmodels/il_merkava_mk_4m"
    return 80
  if cls=="tankmodels/fr_jaguar_ebrc" || cls=="tankmodels/fr_vbci" || cls=="tankmodels/il_centurion_shot_kal_gimel" || cls=="tankmodels/il_merkava_mk_3_raam_segol" || cls=="tankmodels/il_merkava_mk_3b" || cls=="tankmodels/il_merkava_mk_3c" || cls=="tankmodels/us_merkava_mk_3d"
    return 96
  if cls=="tankmodels/cn_vn_20" || cls=="tankmodels/ussr_is_7"
    return 128
  if cls=="tankmodels/il_merkava_mk_1b" || cls=="tankmodels/il_merkava_mk_2b_early" || cls=="tankmodels/il_merkava_mk_2d" || cls=="tankmodels/il_merkava_mk_4_lic" || cls=="tankmodels/il_merkava_mk_4b" || cls=="tankmodels/us_merkava_mk_2b_late"
    return 160
  return 0

