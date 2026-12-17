/*
See LICENSE file in root folder
*/
#ifndef ___SDW_Swizzle_H___
#define ___SDW_Swizzle_H___

/**
*\file
*\brief
*	Macros defining the vector swizzle member functions, and swizzle call shortcuts.
*/

/**
*\brief
*	Defines a swizzle member function.
*\param[in] Input
*	The vector type (unused).
*\param[in] Output
*	The swizzle result type.
*\param[in] Name
*	The swizzle name (matches an ast::expr::SwizzleKind value).
*/
#define Writer_Swizzle( Input, Output, Name )\
	ReturnWrapperT< Output > Name()const\
	{\
		auto & shader = sdw::findWriterMandat( *this );\
		return ReturnWrapperT< Output >{ shader\
			, sdw::makeSwizzle( makeExpr( shader, this->getExpr() )\
				, sdw::expr::SwizzleKind{ sdw::expr::SwizzleKind::e##Name } )\
			, this->isEnabled() };\
	}

/**
*\brief
*	Defines the first swizzle member function of a series, same as Writer_Swizzle.
*\param[in] Input
*	The vector type (unused).
*\param[in] Output
*	The swizzle result type.
*\param[in] Name
*	The swizzle name.
*/
#define Writer_FirstSwizzle( Input, Output, Name )\
	Writer_Swizzle( Input, Output, Name )

/**
*\brief
*	Defines the last swizzle member function of a series, same as Writer_Swizzle.
*\param[in] Input
*	The vector type (unused).
*\param[in] Output
*	The swizzle result type.
*\param[in] Name
*	The swizzle name.
*/
#define Writer_LastSwizzle( Input, Output, Name )\
	Writer_Swizzle( Input, Output, Name )

/**
*\name
*	Swizzle shortcuts.
*/
/**@{*/
#define Swizzle_X x() //!< Expands to the x() swizzle call.
#define Swizzle_Y y() //!< Expands to the y() swizzle call.
#define Swizzle_Z z() //!< Expands to the z() swizzle call.
#define Swizzle_W w() //!< Expands to the w() swizzle call.
#define Swizzle_R r() //!< Expands to the r() swizzle call.
#define Swizzle_G g() //!< Expands to the g() swizzle call.
#define Swizzle_B b() //!< Expands to the b() swizzle call.
#define Swizzle_A a() //!< Expands to the a() swizzle call.
#define Swizzle_XY xy() //!< Expands to the xy() swizzle call.
#define Swizzle_XZ xz() //!< Expands to the xz() swizzle call.
#define Swizzle_XW xw() //!< Expands to the xw() swizzle call.
#define Swizzle_YX yx() //!< Expands to the yx() swizzle call.
#define Swizzle_YZ yz() //!< Expands to the yz() swizzle call.
#define Swizzle_YW yw() //!< Expands to the yw() swizzle call.
#define Swizzle_ZX zx() //!< Expands to the zx() swizzle call.
#define Swizzle_ZY zy() //!< Expands to the zy() swizzle call.
#define Swizzle_ZW zw() //!< Expands to the zw() swizzle call.
#define Swizzle_WX wx() //!< Expands to the wx() swizzle call.
#define Swizzle_WY wy() //!< Expands to the wy() swizzle call.
#define Swizzle_WZ wz() //!< Expands to the wz() swizzle call.
#define Swizzle_RG rg() //!< Expands to the rg() swizzle call.
#define Swizzle_RB rb() //!< Expands to the rb() swizzle call.
#define Swizzle_RA ra() //!< Expands to the ra() swizzle call.
#define Swizzle_GR gr() //!< Expands to the gr() swizzle call.
#define Swizzle_GB gb() //!< Expands to the gb() swizzle call.
#define Swizzle_GA ga() //!< Expands to the ga() swizzle call.
#define Swizzle_BR br() //!< Expands to the br() swizzle call.
#define Swizzle_BG bg() //!< Expands to the bg() swizzle call.
#define Swizzle_BA ba() //!< Expands to the ba() swizzle call.
#define Swizzle_AR ar() //!< Expands to the ar() swizzle call.
#define Swizzle_AG ag() //!< Expands to the ag() swizzle call.
#define Swizzle_AB ab() //!< Expands to the ab() swizzle call.
#define Swizzle_XYZ xyz() //!< Expands to the xyz() swizzle call.
#define Swizzle_XYW xyw() //!< Expands to the xyw() swizzle call.
#define Swizzle_XZY xzy() //!< Expands to the xzy() swizzle call.
#define Swizzle_XZW xzw() //!< Expands to the xzw() swizzle call.
#define Swizzle_XWY xwy() //!< Expands to the xwy() swizzle call.
#define Swizzle_XWZ xwz() //!< Expands to the xwz() swizzle call.
#define Swizzle_YXZ yxz() //!< Expands to the yxz() swizzle call.
#define Swizzle_YXW yxw() //!< Expands to the yxw() swizzle call.
#define Swizzle_YZX yzx() //!< Expands to the yzx() swizzle call.
#define Swizzle_YZW yzw() //!< Expands to the yzw() swizzle call.
#define Swizzle_YWX ywx() //!< Expands to the ywx() swizzle call.
#define Swizzle_YWZ ywz() //!< Expands to the ywz() swizzle call.
#define Swizzle_ZXY zxy() //!< Expands to the zxy() swizzle call.
#define Swizzle_ZXW zxw() //!< Expands to the zxw() swizzle call.
#define Swizzle_ZYX zyx() //!< Expands to the zyx() swizzle call.
#define Swizzle_ZYW zyw() //!< Expands to the zyw() swizzle call.
#define Swizzle_ZWX zwx() //!< Expands to the zwx() swizzle call.
#define Swizzle_ZWY zwy() //!< Expands to the zwy() swizzle call.
#define Swizzle_WXY wxy() //!< Expands to the wxy() swizzle call.
#define Swizzle_WXZ wxz() //!< Expands to the wxz() swizzle call.
#define Swizzle_WYX wyx() //!< Expands to the wyx() swizzle call.
#define Swizzle_WYZ wyz() //!< Expands to the wyz() swizzle call.
#define Swizzle_WZX wzx() //!< Expands to the wzx() swizzle call.
#define Swizzle_WZY wzy() //!< Expands to the wzy() swizzle call.
#define Swizzle_RGB rgb() //!< Expands to the rgb() swizzle call.
#define Swizzle_RGA rga() //!< Expands to the rga() swizzle call.
#define Swizzle_RBG rbg() //!< Expands to the rbg() swizzle call.
#define Swizzle_RBA rba() //!< Expands to the rba() swizzle call.
#define Swizzle_RAG rag() //!< Expands to the rag() swizzle call.
#define Swizzle_RAB rab() //!< Expands to the rab() swizzle call.
#define Swizzle_GRB grb() //!< Expands to the grb() swizzle call.
#define Swizzle_GRA gra() //!< Expands to the gra() swizzle call.
#define Swizzle_GBR gbr() //!< Expands to the gbr() swizzle call.
#define Swizzle_GBA gba() //!< Expands to the gba() swizzle call.
#define Swizzle_GAR gar() //!< Expands to the gar() swizzle call.
#define Swizzle_GAB gab() //!< Expands to the gab() swizzle call.
#define Swizzle_BRG brg() //!< Expands to the brg() swizzle call.
#define Swizzle_BRA bra() //!< Expands to the bra() swizzle call.
#define Swizzle_BGR bgr() //!< Expands to the bgr() swizzle call.
#define Swizzle_BGA bga() //!< Expands to the bga() swizzle call.
#define Swizzle_BAR bar() //!< Expands to the bar() swizzle call.
#define Swizzle_BAG bag() //!< Expands to the bag() swizzle call.
#define Swizzle_ARG arg() //!< Expands to the arg() swizzle call.
#define Swizzle_ARB arb() //!< Expands to the arb() swizzle call.
#define Swizzle_AGR agr() //!< Expands to the agr() swizzle call.
#define Swizzle_AGB agb() //!< Expands to the agb() swizzle call.
#define Swizzle_ABR abr() //!< Expands to the abr() swizzle call.
#define Swizzle_ABG abg() //!< Expands to the abg() swizzle call.
#define Swizzle_XYZW xyzw() //!< Expands to the xyzw() swizzle call.
#define Swizzle_XYWW xyww() //!< Expands to the xyww() swizzle call.
#define Swizzle_XYWZ xywz() //!< Expands to the xywz() swizzle call.
#define Swizzle_XZYW xzyw() //!< Expands to the xzyw() swizzle call.
#define Swizzle_XZWY xzwy() //!< Expands to the xzwy() swizzle call.
#define Swizzle_XWYZ xwyz() //!< Expands to the xwyz() swizzle call.
#define Swizzle_XWZY xwzy() //!< Expands to the xwzy() swizzle call.
#define Swizzle_YXZW yxzw() //!< Expands to the yxzw() swizzle call.
#define Swizzle_YXWZ yxwz() //!< Expands to the yxwz() swizzle call.
#define Swizzle_YZXW yzxw() //!< Expands to the yzxw() swizzle call.
#define Swizzle_YZWX yzwx() //!< Expands to the yzwx() swizzle call.
#define Swizzle_YWXZ ywxz() //!< Expands to the ywxz() swizzle call.
#define Swizzle_YWZX ywzx() //!< Expands to the ywzx() swizzle call.
#define Swizzle_ZXYW zxyw() //!< Expands to the zxyw() swizzle call.
#define Swizzle_ZXWY zxwy() //!< Expands to the zxwy() swizzle call.
#define Swizzle_ZYXW zyxw() //!< Expands to the zyxw() swizzle call.
#define Swizzle_ZYWX zywx() //!< Expands to the zywx() swizzle call.
#define Swizzle_ZWXY zwxy() //!< Expands to the zwxy() swizzle call.
#define Swizzle_ZWYX zwyx() //!< Expands to the zwyx() swizzle call.
#define Swizzle_WXYZ wxyz() //!< Expands to the wxyz() swizzle call.
#define Swizzle_WXZY wxzy() //!< Expands to the wxzy() swizzle call.
#define Swizzle_WYXZ wyxz() //!< Expands to the wyxz() swizzle call.
#define Swizzle_WYZX wyzx() //!< Expands to the wyzx() swizzle call.
#define Swizzle_WZXY wzxy() //!< Expands to the wzxy() swizzle call.
#define Swizzle_WZYX wzyx() //!< Expands to the wzyx() swizzle call.
#define Swizzle_RGBA rgba() //!< Expands to the rgba() swizzle call.
#define Swizzle_RGAB rgab() //!< Expands to the rgab() swizzle call.
#define Swizzle_RBGA rbga() //!< Expands to the rbga() swizzle call.
#define Swizzle_RBAG rbag() //!< Expands to the rbag() swizzle call.
#define Swizzle_RAGB ragb() //!< Expands to the ragb() swizzle call.
#define Swizzle_RABG rabg() //!< Expands to the rabg() swizzle call.
#define Swizzle_GRBA grba() //!< Expands to the grba() swizzle call.
#define Swizzle_GRAB grab() //!< Expands to the grab() swizzle call.
#define Swizzle_GBRA gbra() //!< Expands to the gbra() swizzle call.
#define Swizzle_GBAR gbar() //!< Expands to the gbar() swizzle call.
#define Swizzle_GARB garb() //!< Expands to the garb() swizzle call.
#define Swizzle_GABR gabr() //!< Expands to the gabr() swizzle call.
#define Swizzle_BRGA brga() //!< Expands to the brga() swizzle call.
#define Swizzle_BRAG brag() //!< Expands to the brag() swizzle call.
#define Swizzle_BGRA bgra() //!< Expands to the bgra() swizzle call.
#define Swizzle_BGAR bgar() //!< Expands to the bgar() swizzle call.
#define Swizzle_BARG barg() //!< Expands to the barg() swizzle call.
#define Swizzle_BAGR bagr() //!< Expands to the bagr() swizzle call.
#define Swizzle_ARGB argb() //!< Expands to the argb() swizzle call.
#define Swizzle_ARBG arbg() //!< Expands to the arbg() swizzle call.
#define Swizzle_AGRB agrb() //!< Expands to the agrb() swizzle call.
#define Swizzle_AGBR agbr() //!< Expands to the agbr() swizzle call.
#define Swizzle_ABRG abrg() //!< Expands to the abrg() swizzle call.
#define Swizzle_ABGR abgr() //!< Expands to the abgr() swizzle call.
/**@}*/

#endif
