# Copyright (c) 2018-2021 The Hatch developers

project(hatch-qt-locale)

include(BrewHelper)
find_brew_prefix(QT5_PREFIX qt5)

find_package(Qt5LinguistTools HINTS "${QT5_PREFIX}")

if(Qt5LinguistTools_VERSION VERSION_GREATER_EQUAL 5.11)
	set(QT5_ADD_TRANSLATION_OPTIONS OPTIONS -silent)
endif()

qt5_add_translation(HATCH_QM_FILES
	hatch_af.ts
	hatch_af_ZA.ts
	hatch_ar.ts
	hatch_be_BY.ts
	hatch_bg_BG.ts
	hatch_bg.ts
	hatch_ca_ES.ts
	hatch_ca.ts
	hatch_ca@valencia.ts
	hatch_cs.ts
	hatch_cy.ts
	hatch_da.ts
	hatch_de.ts
	hatch_el_GR.ts
	hatch_el.ts
	hatch_en_GB.ts
	hatch_en.ts
	hatch_eo.ts
	hatch_es_AR.ts
	hatch_es_CL.ts
	hatch_es_CO.ts
	hatch_es_DO.ts
	hatch_es_ES.ts
	hatch_es_MX.ts
	hatch_es.ts
	hatch_es_UY.ts
	hatch_es_VE.ts
	hatch_et_EE.ts
	hatch_et.ts
	hatch_eu_ES.ts
	hatch_fa_IR.ts
	hatch_fa.ts
	hatch_fi.ts
	hatch_fr_CA.ts
	hatch_fr_FR.ts
	hatch_fr.ts
	hatch_gl.ts
	hatch_he.ts
	hatch_hi_IN.ts
	hatch_hr.ts
	hatch_hu.ts
	hatch_id_ID.ts
	hatch_it.ts
	hatch_ja.ts
	hatch_ka.ts
	hatch_kk_KZ.ts
	hatch_ko_KR.ts
	hatch_ku_IQ.ts
	hatch_ky.ts
	hatch_la.ts
	hatch_lt.ts
	hatch_lv_LV.ts
	hatch_mk_MK.ts
	hatch_mn.ts
	hatch_ms_MY.ts
	hatch_nb.ts
	hatch_ne.ts
	hatch_nl.ts
	hatch_pam.ts
	hatch_pl.ts
	hatch_pt_BR.ts
	hatch_pt_PT.ts
	hatch_ro_RO.ts
	hatch_ro.ts
	hatch_ru_RU.ts
	hatch_ru.ts
	hatch_sk.ts
	hatch_sl_SI.ts
	hatch_sq.ts
	hatch_sr@latin.ts
	hatch_sr.ts
	hatch_sv.ts
	hatch_sw.ts
	hatch_ta.ts
	hatch_th_TH.ts
	hatch_tr_TR.ts
	hatch_tr.ts
	hatch_uk.ts
	hatch_ur_PK.ts
	hatch_uz@Cyrl.ts
	hatch_vi.ts
	hatch_vi_VN.ts
	hatch_zh_HK.ts
	hatch_zh.ts
	hatch_zh_TW.ts
	${QT5_ADD_TRANSLATION_OPTIONS}
)

add_custom_target(locales DEPENDS ${HATCH_QM_FILES})
