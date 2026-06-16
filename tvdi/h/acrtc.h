/* acrtc.h */

/*
 * This file contains macros and constants to be used when accessing the
 * HD63484 Advanced CRT Controller (ACRTC).
 */

/* 1986-10-07, Peter Andersson, Dataindustrier DIAB AB */



/*
 * This macro returns the address to the address register.
 */
#define		Gaaddr()	(gt_hw.fg_usr.cf_regs.cf_areg)

/*
 * This macro returns the address to the status register.
 */
#define		Gsaddr()	(gt_hw.fg_usr.cf_regs.cf_sreg)

/*
 * This macro returns the address used to write to the command register.
 */
#define		Gcaddr()	(gt_hw.fg_usr.cf_regs.cf_creg)

/*
 * This macro returns the address used to read from the command register.
 */
#define		Gcraddr()	(gt_hw.fg_usr.cf_regs.cf_crreg)

/*
 * This macro returns the address to the DMA read port.
 */
#define		Gdraddr()	(gt_hw.fg_usr.cf_regs.cf_drd)

/*
 * This macro returns the address to the DMA status port.
 */
#define		Gdsaddr()	(gt_hw.fg_usr.cf_regs.cf_dstat)

/*
 * Bit in the DMA status port that, when zero, data can be read from the
 * DMA read port.
 */
#define		DMA_DRQ		(1 << 3)

/*
 * Wait until there is something to read from the DMA port.
 */
#define		Wtdma()		while (Inw(Gdsaddr()) & DMA_DRQ) ;

/*
 * Read from the DMA port.
 */
#define		Rddma()		Inw(Gdraddr())
#define		Arddma(daddr)	Inw(daddr)

/*
 * Wait until we can write one more word to the FIFO.
 * For the register version we must fool the compilator to not performing a
 * bittest.
 */
#define		Accwrdy()		while ((Inw(Gsaddr()) & SR_WFR) == 0) ;
#define		Aaccwrdy(saddr)		while ((Inw(saddr) & (SR_WFR | SR_CER)) == 0) ;

/*
 * Wait until the write FIFO is empty, i.e. we can write 8 words to it without
 * checking for full FIFO.
 * For the register version we must fool the compilator to not performing a
 * bittest.
 */
#define		Accwempty()		while ((Inw(Gsaddr()) & SR_WFE) == 0) ;
#define		Aaccwempty(saddr)	while ((Inw(saddr) & (SR_WFE | SR_CER)) == 0) ;

/*
 * Wait until all commands sent to the ACRTC has terminated.
 */
#define		Waitendcmd()	while ((Inw(Gsaddr()) & SR_CED) == 0) ;

/*
 * Read one word from the read FIFO.
 */
#define		Rdfifo()		Inw(Gcraddr())
#define		Ardfifo(craddr)		Inw(craddr)

/*
 * Empty the read FIFO.
 */
#define		Accrempty(dummy)		{ while (Inw(Gsaddr()) & SR_RFR) dummy = Rdfifo(); }
#define		Aaccrempty(dummy, saddr, caddr)	{ while (Inw(saddr) & SR_RFR) dummy = Ardfifo(caddr); }

/*
 * Wait until there is something to read from the read FIFO.
 */
#define		Accrready()		{ while ((Inw(Gsaddr()) & SR_RFR) == 0) ; }
#define		Aaccrready(saddr)	{ while ((Inw(saddr) & SR_RFR) == 0) ; }

/*
 * This macro has been inserted in the code when drawing parameter registers
 * are loaded. The ACRTC is fast enough to handle these commands without
 * waiting for it to become ready. However if a very fast processor is used
 * this may not be true. In this case define this macro as 'Accwempty()'.
 */
#define		Facwempty()		/* */
#define		Afacwempty(saddr)	/* */

/*
 * Write a command or parameter word to the write FIFO, but first wait until
 * the write FIFO is ready.
 * NOTE that it is supposed that the ADDRESS REGISTER has been set to zero.
 */
#define		Wtwcmd(cmd)			Accwrdy(); Wtcmd(cmd)
#define		Awtwcmd(cmd, saddr, caddr)	Aaccwrdy(saddr); Awtcmd(cmd, caddr)

/*
 * Write a command or parameter word to the write FIFO.
 * NOTE that it is supposed that the ADDRESS REGISTER has been set to zero.
 */
#define		Wtcmd(cmd)		Outw(cmd, Gcaddr())
#define		Awtcmd(cmd, caddr)	Outw(cmd, caddr)

/*
 * Write a value to the register of the ACRTC specified by the address
 * register.
 */
#define		Wtacrtc(val)		Outw(val, Gcaddr())
#define		Awtacrtc(val, caddr)	Outw(val, caddr)

/*
 * Read a value from the register of the ACRTC specified by the address
 * register.
 */
#define		Rdacrtc()		Inw(Gcraddr())
#define		Ardacrtc(craddr)	Inw(craddr)

/*
 * Write a new address into the Address Register.
 */
#define		Addrreg(rn)		Outw(rn, Gaaddr())
#define		Aaddrreg(rn, aaddr)	Outw(rn, aaddr)

/*
 * This macro generates the pattern RAM coordinate for the Pattern Start,
 * Pattern End, or Pattern Point (current pattern pointer) coordinates.
 */
#define		Ptncoord(x,y)		(((y) << 12) | ((x) << 4))

/*
 * This macro generates the size word for the PTN command. The x and y sizes
 * shall be one less than the desired values.
 */
#define		Ptnsize(xs,ys)		(((ys) << 8) | (xs))

/*
 * The size (in words) of the read and write FIFO's.
 * Note that it is not enough to change the value of this constant if the size
 * of the FIFO's would change (it is OK to increase the size).
 */
#define		FIFOSIZE	8

/*
 * The width and height in pixels of the pattern RAM.
 */
#define		PRAMWIDTH	16		/* width */
#define		PRAMHEIGHT	16		/* height */

/*
 * Macros used to construct the command codes for the different ACRTC
 * commands.
 *
 * The ORG (origin) command.
 */
#define		Org()			(ORG)

/*
 * The WPR (write parameter register) command.
 * rn = register number (RN_CL0 - RN_CPY).
 */
#define		Wpr(rn)			(WPR | (rn))

/*
 * The RPR (read parameter register) command.
 * rn = register number (RN_CL0 - RN_CPY).
 */
#define		Rpr(rn)			(RPR | (rn))

/*
 * The WPTN (write pattern RAM) command.
 * pra = pattern RAM address (0x0 - 0xf).
 */
#define		Wptn(pra)		(WPTN | (pra))

/*
 * The RPTN (read pattern RAM) command.
 * pra = pattern RAM address (0x0 - 0xf).
 */
#define		Rptn(pra)		(RPTN | (pra))

/*
 * The DRD (DMA read) command.
 */
#define		Drd()			(DRD)

/*
 * The DWT (DMA write) command.
 */
#define		Dwt()			(DWT)

/*
 * The DMOD (DMA modify) command.
 * mm = modify mode (MM_RPLC - MM_EOR).
 */
#define		Dmod(mm)		(DMOD | (mm))

/*
 * The RD (read) command.
 */
#define		Rd()			(RD)

/*
 * The WT (write) command.
 */
#define		Wt()			(WT)

/*
 * The MOD (modify) command.
 * mm = modify mode (MM_RPLC - MM_EOR).
 */
#define		Mod(mm)			(MOD | (mm))

/*
 * The CLR (clear) command.
 */
#define		Clr()			(CLR)

/*
 * The SCLR (selective clear) command.
 * mm = modify mode (MM_RPLC - MM_EOR).
 */
#define		Sclr(mm)		(SCLR | (mm))

/*
 * The CPY (copy) command.
 * ssm = source scan mode (SSM_ROW, SSM_COL).
 * dsd = destination scan direction (DSD_RU - DSD_DL).
 */
#define		Cpy(ssm,dsd)		(CPY | (ssm) | (dsd))

/*
 * The SCPY (selective copy) command.
 * ssm = source scan mode (SSM_ROW, SSM_COL).
 * dsd = destination scan direction (DSD_RU - DSD_DL).
 * mm = modify mode (MM_RPLC - MM_EOR).
 */
#define		Scpy(ssm,dsd,mm)	(SCPY | (ssm) | (dsd) | (mm))

/*
 * The AMOVE (absolute move) command.
 */
#define		Amove()			(AMOVE)

/*
 * The RMOVE (relative move) command.
 */
#define		Rmove()			(RMOVE)

/*
 * The ALINE (absolute line) command.
 * area = area mode (AR_NCK - AR_DCIF).
 * col = colour mode (COL_01 - COL_PR).
 * opm = operation mode (OPM_RPL - OPM_CGT).
 */
#define		Aline(area,col,opm)	(ALINE | (area) | (col) | (opm))

/*
 * The RLINE (relative line) command.
 * area = area mode (AR_NCK - AR_DCIF).
 * col = colour mode (COL_01 - COL_PR).
 * opm = operation mode (OPM_RPL - OPM_CGT).
 */
#define		Rline(area,col,opm)	(RLINE | (area) | (col) | (opm))

/*
 * The ARCT (absolute rectangle) command.
 * area = area mode (AR_NCK - AR_DCIF).
 * col = colour mode (COL_01 - COL_PR).
 * opm = operation mode (OPM_RPL - OPM_CGT).
 */
#define		Arct(area,col,opm)	(ARCT | (area) | (col) | (opm))

/*
 * The RRCT (relative rectangle) command.
 * area = area mode (AR_NCK - AR_DCIF).
 * col = colour mode (COL_01 - COL_PR).
 * opm = operation mode (OPM_RPL - OPM_CGT).
 */
#define		Rrct(area,col,opm)	(RRCT | (area) | (col) | (opm))

/*
 * The APLL (absolute polyline) command.
 * area = area mode (AR_NCK - AR_DCIF).
 * col = colour mode (COL_01 - COL_PR).
 * opm = operation mode (OPM_RPL - OPM_CGT).
 */
#define		Apll(area,col,opm)	(APLL | (area) | (col) | (opm))

/*
 * The RPLL (relative polyline) command.
 * area = area mode (AR_NCK - AR_DCIF).
 * col = colour mode (COL_01 - COL_PR).
 * opm = operation mode (OPM_RPL - OPM_CGT).
 */
#define		Rpll(area,col,opm)	(RPLL | (area) | (col) | (opm))

/*
 * The APLG (absolute polygon) command.
 * area = area mode (AR_NCK - AR_DCIF).
 * col = colour mode (COL_01 - COL_PR).
 * opm = operation mode (OPM_RPL - OPM_CGT).
 */
#define		Aplg(area,col,opm)	(APLG | (area) | (col) | (opm))

/*
 * The RPLG (relative polygon) command.
 * area = area mode (AR_NCK - AR_DCIF).
 * col = colour mode (COL_01 - COL_PR).
 * opm = operation mode (OPM_RPL - OPM_CGT).
 */
#define		Rplg(area,col,opm)	(RPLG | (area) | (col) | (opm))

/*
 * The CRCL (circle) command.
 * c = draw direction (C_CCW, C_CW).
 * area = area mode (AR_NCK - AR_DCIF).
 * col = colour mode (COL_01 - COL_PR).
 * opm = operation mode (OPM_RPL - OPM_CGT).
 */
#define		Crcl(c,area,col,opm)	(CRCL | (c) | (area) | (col) | (opm))

/*
 * The ELPS (ellipse) command.
 * c = draw direction (C_CCW, C_CW).
 * area = area mode (AR_NCK - AR_DCIF).
 * col = colour mode (COL_01 - COL_PR).
 * opm = operation mode (OPM_RPL - OPM_CGT).
 */
#define		Elps(c,area,col,opm)	(ELPS | (c) | (area) | (col) | (opm))

/*
 * The AARC (absolute arc) command.
 * c = draw direction (C_CCW, C_CW).
 * area = area mode (AR_NCK - AR_DCIF).
 * col = colour mode (COL_01 - COL_PR).
 * opm = operation mode (OPM_RPL - OPM_CGT).
 */
#define		Aarc(c,area,col,opm)	(AARC | (c) | (area) | (col) | (opm))

/*
 * The RARC (relative arc) command.
 * c = draw direction (C_CCW, C_CW).
 * area = area mode (AR_NCK - AR_DCIF).
 * col = colour mode (COL_01 - COL_PR).
 * opm = operation mode (OPM_RPL - OPM_CGT).
 */
#define		Rarc(c,area,col,opm)	(RARC | (c) | (area) | (col) | (opm))

/*
 * The AEARC (absolute ellipse arc) command.
 * c = draw direction (C_CCW, C_CW).
 * area = area mode (AR_NCK - AR_DCIF).
 * col = colour mode (COL_01 - COL_PR).
 * opm = operation mode (OPM_RPL - OPM_CGT).
 */
#define		Aearc(c,area,col,opm)	(AEARC | (c) | (area) | (col) | (opm))

/*
 * The REARC (relative ellipse arc) command.
 * c = draw direction (C_CCW, C_CW).
 * area = area mode (AR_NCK - AR_DCIF).
 * col = colour mode (COL_01 - COL_PR).
 * opm = operation mode (OPM_RPL - OPM_CGT).
 */
#define		Rearc(c,area,col,opm)	(REARC | (c) | (area) | (col) | (opm))

/*
 * The AFRCT (absolute filled rectangle) command.
 * area = area mode (AR_NCK - AR_DCIF).
 * col = colour mode (COL_01 - COL_PR).
 * opm = operation mode (OPM_RPL - OPM_CGT).
 */
#define		Afrct(area,col,opm)	(AFRCT | (area) | (col) | (opm))

/*
 * The RFRCT (relative filled rectangle) command.
 * area = area mode (AR_NCK - AR_DCIF).
 * col = colour mode (COL_01 - COL_PR).
 * opm = operation mode (OPM_RPL - OPM_CGT).
 */
#define		Rfrct(area,col,opm)	(RFRCT | (area) | (col) | (opm))

/*
 * The PAINT (paint) command.
 * e = edge colour register interpretation flag (E_EDG, E_NEDG).
 * area = area mode (AR_NCK - AR_DCIF).
 */
#define		Paint(e,area)	(PAINT | (e) | (area))

/*
 * The DOT (dot) command.
 * area = area mode (AR_NCK - AR_DCIF).
 * col = colour mode (COL_01 - COL_PR).
 * opm = operation mode (OPM_RPL - OPM_CGT).
 */
#define		Dot(area,col,opm)	(DOT | (area) | (col) | (opm))

/*
 * The PTN (pattern) command.
 * sl = slanted or not slanted flag (SL_NO, SL_YES).
 * sd = scan direction (SD_RU - SD_DRT).
 * area = area mode (AR_NCK - AR_DCIF).
 * col = colour mode (COL_01 - COL_PR).
 * opm = operation mode (OPM_RPL - OPM_CGT).
 */
#define		Ptn(sl,sd,area,col,opm)	(PTN | (sl) | (sd) | (area) | (col) | (opm))

/*
 * The AGCPY (absolute graphic copy) command.
 * ssm = source scan mode (SSM_ROW, SSM_COL).
 * dsd = destination scan direction (DSD_RU - DSD_DL).
 * area = area mode (AR_NCK - AR_DCIF).
 * opm = operation mode (OPM_RPL - OPM_CGT).
 */
#define		Agcpy(ssm,dsd,area,opm)		(AGCPY | (ssm) | (dsd) | (area) | (opm))

/*
 * The RGCPY (relative graphic copy) command.
 * ssm = source scan mode (SSM_ROW, SSM_COL).
 * dsd = destination scan direction (DSD_RU - DSD_DL).
 * area = area mode (AR_NCK - AR_DCIF).
 * opm = operation mode (OPM_RPL - OPM_CGT).
 */
#define		Rgcpy(ssm,dsd,area,opm)		(RGCPY | (ssm) | (dsd) | (area) | (opm))



/*
 * Addresses to directly accessible registers.
 */
#define		R_FE		0x00		/* FIFO Entry */
#define		R_CCR		0x02		/* Command Control Register */
#define		R_OMR		0x04		/* Operation Mode Register */
#define		R_DCR		0x06		/* Display Control Register */
#define		R_RCR		0x80		/* Raster Count Register */
#define		R_HSR		0x82		/* Horizontal Sync Register */
#define		R_HDR		0x84		/* Horizontal Display Register */
#define		R_VSR		0x86		/* Vertical Sync Register */
#define		R_VDR		0x88		/* Vertical Display Register */
#define		R_SSW0		0x8a		/* Split Screen With register 0 */
#define		R_SSW1		0x8c		/* Split Screen With register 1 */
#define		R_SSW2		0x8e		/* Split Screen With register 2 */
#define		R_BCR		0x90		/* Blink Control Register */
#define		R_HWR		0x92		/* Horizontal Window display Register */
#define		R_VWR0		0x94		/* Vertical Window display Register word 0 */
#define		R_VWR1		0x96		/* Vertical Window display Register word 1 */
#define		R_GCR0		0x98		/* Graphic Cursor Register word 0 */
#define		R_GCR1		0x9a		/* Graphic Cursor Register word 1 */
#define		R_GCR2		0x9c		/* Graphic Cursor Register word 2 */
#define		R_RAR0		0xc0		/* Raster Address Register 0 */
#define		R_MWR0		0xc2		/* Memory Width Register 0 */
#define		R_SAR0		0xc4		/* Start Address Register 0 */
#define		R_RAR1		0xc8		/* Raster Address Register 1 */
#define		R_MWR1		0xca		/* Memory Width Register 1 */
#define		R_SAR1		0xcc		/* Start Address Register 1 */
#define		R_RAR2		0xd0		/* Raster Address Register 2 */
#define		R_MWR2		0xd2		/* Memory Width Register 2 */
#define		R_SAR2		0xd4		/* Start Address Register 2 */
#define		R_RAR3		0xd8		/* Raster Address Register 3 */
#define		R_MWR3		0xda		/* Memory Width Register 3 */
#define		R_SAR3		0xdc		/* Start Address Register 3 */
#define		R_BCUR10	0xe0		/* Block Cursor Register 1, word 0 */
#define		R_BCUR11	0xe2		/* Block Cursor Register 1, word 1 */
#define		R_BCUR20	0xe4		/* Block Cursor Register 2, word 0 */
#define		R_BCUR21	0xe6		/* Block Cursor Register 2, word 1 */
#define		R_CDR		0xe8		/* Cursor Definition Register */
#define		R_ZFR		0xea		/* Zoom Factor Register */
#define		R_LPAR0		0xec		/* Light Pen Address Register, word 0 */
#define		R_LPAR1		0xee		/* Light Pen Address Register, word 1 */



/*
 * Command codes for the ACRTC.
 */
#define		ORG		0x0400		/* origin */
#define		WPR		0x0800		/* write parameter register */
#define		RPR		0x0c00		/* read parameter register */
#define		WPTN		0x1800		/* write pattern RAM */
#define		RPTN		0x1c00		/* read pattern RAM */
#define		DRD		0x2400		/* DMA read */
#define		DWT		0x2800		/* DMA write */
#define		DMOD		0x2c00		/* DMA modify */
#define		RD		0x4400		/* read */
#define		WT		0x4800		/* write */
#define		MOD		0x4c00		/* modify */
#define		CLR		0x5800		/* clear */
#define		SCLR		0x5c00		/* selective clear */
#define		CPY		0x6000		/* copy */
#define		SCPY		0x7000		/* selective copy */
#define		AMOVE		0x8000		/* absolute move */
#define		RMOVE		0x8400		/* relative move */
#define		ALINE		0x8800		/* absolute line */
#define		RLINE		0x8c00		/* relative line */
#define		ARCT		0x9000		/* absolute rectangle */
#define		RRCT		0x9400		/* relative rectangle */
#define		APLL		0x9800		/* absolute polyline */
#define		RPLL		0x????		/* relative polyline */
#define		APLG		0xa000		/* absolute polygon */
#define		RPLG		0xa400		/* relative polygon */
#define		CRCL		0xa800		/* circle */
#define		ELPS		0xac00		/* ellipse */
#define		AARC		0xb000		/* absolute arc */
#define		RARC		0xb400		/* relative arc */
#define		AEARC		0xb800		/* absolute ellipse arc */
#define		REARC		0xbc00		/* relative ellipse arc */
#define		AFRCT		0xc000		/* absolute filled rectangle */
#define		RFRCT		0xc400		/* relative filled rectangle */
#define		PAINT		0xc800		/* paint */
#define		DOT		0xcc00		/* dot command */
#define		PTN		0xd000		/* pattern */
#define		AGCPY		0xe000		/* absolute graphic copy */
#define		RGCPY		0xf000		/* relative graphic copy */



/*
 * The different drawing parameter registers.
 */
#define		RN_CL0		0x00		/* colour register 0 */
#define		RN_CL1		0x01		/* colour register 1 */
#define		RN_CCMP		0x02		/* colour comparision register */
#define		RN_EDG		0x03		/* edge colour register */
#define		RN_MASK		0x04		/* mask register */
#define		RN_PRC0		0x05		/* pattern RAM control register word 0 */
#define		RN_PRC1		0x06		/* pattern RAM control register word 1 */
#define		RN_PRC2		0x07		/* pattern RAM control register word 2 */
#define		RN_ADR0		0x08		/* area definition register word 0 */
#define		RN_ADR1		0x09		/* area definition register word 1 */
#define		RN_ADR2		0x0a		/* area definition register word 2 */
#define		RN_ADR3		0x0b		/* area definition register word 3 */
#define		RN_RWP0		0x0c		/* read write pointer word 0 */
#define		RN_RWP1		0x0d		/* read write pointer word 1 */
#define		RN_DP0		0x10		/* drawing pointer word 0 */
#define		RN_DP1		0x11		/* drawing pointer word 1 */
#define		RN_CPX		0x12		/* current pointer (CP) - x */
#define		RN_CPY		0x13		/* current pointer (CP) - y */



/*
 * Modify mode logical operations.
 */
#define		MM_RPLC		0		/* replace */
#define		MM_OR		1		/* OR operation */
#define		MM_AND		2		/* AND operation */
#define		MM_EOR		3		/* EOR operation */



/*
 * Source scan modes (used by CPY etc).
 */
#define		SSM_ROW		0x000		/* scan rowwise */
#define		SSM_COL		0x800		/* scan columnwise */



/*
 * Destination scan directions (used by CPY etc).
 */
#define		DSD_RU		0x000		/* right - up scan */
#define		DSD_RD		0x100		/* right - down scan */
#define		DSD_LU		0x200		/* left - up scan */
#define		DSD_LD		0x300		/* left - down scan */
#define		DSD_UR		0x400		/* up - right scan */
#define		DSD_DR		0x500		/* down - right scan */
#define		DSD_UL		0x600		/* up - left scan */
#define		DSD_DL		0x700		/* down - left scan */



/*
 * Area modes (user's manual pp. 154).
 */
#define		AR_NCK		0x00		/* no area check */
#define		AR_DSOF		0x20		/* drawing stops if come out-
						   side area, flags are set */
#define		AR_DCON		0x40		/* drawing suppressed outside
						   area but continues, flag
						   not set */
#define		AR_DCOF		0x60		/* drawing suppressed outside
						   area but continues, flag
						   set */
#define		AR_DSIF		0xa0		/* drawing stops if come in-
						   side area, flags are set */
#define		AR_DCIN		0xc0		/* drawing suppressed inside
						   area but continues, flag
						   not set */
#define		AR_DCIF		0xe0		/* drawing suppressed inside
						   area but continues, flag
						   set */



/*
 * Colour modes (user's manual pp. 148).
 */
#define		COL_01		0x00		/* pattern RAM data determines colour register */
#define		COL_1		0x08		/* colour register 1 used when pattern RAM data = 1 */
#define		COL_0		0x10		/* colour register 0 used when pattern RAM data = 0 */
#define		COL_PR		0x18		/* pattern RAM contents used directly */



/*
 * Operation modes (user's manual pp. 138).
 */
#define		OPM_RPL		0		/* replace */
#define		OPM_OR		1		/* OR operation */
#define		OPM_AND		2		/* AND operation */
#define		OPM_EOR		3		/* EOR operation */
#define		OPM_CEQ		4		/* conditional replace, equal */
#define		OPM_CNE		5		/* conditional replace, not equal */
#define		OPM_CLT		6		/* conditional replace, less than */
#define		OPM_CGT		7		/* conditional replace, greater than */



/*
 * Flags indicating if circles, arcs, ellipses, and ellipse arcs shall be
 * drawn clockwise or counterclockwise.
 */
#define		C_CCW		0x000		/* counterclockwise */
#define		C_CW		0x100		/* clockwise */



/*
 * Flags indicating how the edge colour register shall be interpreted when
 * painting.
 */
#define		E_EDG		0x000		/* edge colour is in EDG register */
#define		E_NEDG		0x100		/* edge colour are all but that in EDG register */



/*
 * Slanted or not slanted flags (used by the PTN command).
 */
#define		SL_NO		0x000		/* not slanted */
#define		SL_YES		0x800		/* slanted */



/*
 * Scan directions (used by the PTN command).
 */
#define		SD_RU		0x000		/* right - up scan */
#define		SD_RUT		0x100		/* right - up scan, tilted */
#define		SD_UL		0x200		/* up - left scan */
#define		SD_ULT		0x300		/* up - left scan, tilted */
#define		SD_LD		0x400		/* left - down scan */
#define		SD_LDT		0x500		/* left - down scan, tilted */
#define		SD_DR		0x600		/* down - right scan */
#define		SD_DRT		0x700		/* down - right scan, tilted */



/*
 * Different flags (bits) in the status register (SR).
 */
#define		SR_WFE		(1 << 0)	/* write FIFO empty */
#define		SR_WFR		(1 << 1)	/* write FIFO ready */
#define		SR_RFR		(1 << 2)	/* read FIFO ready */
#define		SR_RFF		(1 << 3)	/* read FIFO full */
#define		SR_LPD		(1 << 4)	/* light pen detect */
#define		SR_CED		(1 << 5)	/* command end */
#define		SR_ARD		(1 << 6)	/* area detect flag */
#define		SR_CER		(1 << 7)	/* command error flag */



/*
 * Different bits and fields in the command control register (CCR).
 */
#define		CCR_WEE		(1 << 0)	/* write FIFO empty interrupt enable */
#define		CCR_WRE		(1 << 1)	/* write FIFO ready interrupt enable */
#define		CCR_RRE		(1 << 2)	/* read FIFO ready interrupt enable */
#define		CCR_RFE		(1 << 3)	/* read FIFO full interrupt enable */
#define		CCR_LPE		(1 << 4)	/* light pen strobe interrupt enable */
#define		CCR_CEE		(1 << 5)	/* command end interrupt enable */
#define		CCR_ARE		(1 << 6)	/* area detect interrupt enable */
#define		CCR_CRE		(1 << 7)	/* command error interrupt enable */
#define		CCR_GBM		0x0700		/* graphic bit mode field */
#define		CCR_DRC		(1 << 11)	/* DMA request control */
#define		CCR_CDM		(1 << 12)	/* command DMA mode */
#define		CCR_DDM		(1 << 13)	/* data DMA mode */
#define		CCR_PSE		(1 << 14)	/* pause */
#define		CCR_ABT		(1 << 15)	/* abort */



/*
 * The graphic bit mode (GBM) field in the command control register (CCR).
 */
#define		GBM_1		0x000		/* 1 bit/pixel */
#define		GBM_2		0x100		/* 2 bits/pixel */
#define		GBM_4		0x200		/* 4 bits/pixel */
#define		GBM_8		0x300		/* 8 bits/pixel */
#define		GBM_16		0x400		/* 16 bits/pixel */



/*
 * Different bits and fields in the operation mode register (OMR).
 */
#define		OMR_RSM		0x0003		/* master scan mode field */
#define		OMR_ACM		0x000c		/* access mode field */
#define		OMR_GAI		0x0070		/* graphic address increment mode field */
#define		OMR_RAM		(1 << 7)	/* RAM mode bit */
#define		OMR_DSK		0x0300		/* DISP skew field */
#define		OMR_CSK		0x0c00		/* cursor display skew field */
#define		OMR_WSS		(1 << 12)	/* window smooth scroll bit */
#define		OMR_ACP		(1 << 13)	/* access priority bit */
#define		OMR_STR		(1 << 14)	/* start bit */
#define		OMR_MS		(1 << 15)	/* master/slave bit */



/*
 * The raster scan mode (RSM) field in the operation mode register (OMR).
 */
#define		RSM_NIM		0		/* non-interlace mode */
#define		RSM_ISM		2		/* interlace sync mode */
#define		RSM_ISV		3		/* interlace sync & video mode */



/*
 * The access mode (ACM) field in the operation mode register (OMR).
 */
#define		ACM_SAM		0x0		/* single access mode */
#define		ACM_IAM		0x8		/* interleaved access mode */
#define		ACM_SIA		0xc		/* superimposed access mode */



/*
 * The graphic address increment mode (GAI) field in the operation mode
 * register (OMR).
 */
#define		GAI_1I1		0x00		/* increment by 1 every display cycle */
#define		GAI_1I2		0x10		/* increment by 2 every display cycle */
#define		GAI_1I4		0x20		/* increment by 4 every display cycle */
#define		GAI_1I8		0x30		/* increment by 8 every display cycle */
#define		GAI_NI		0x40		/* not incremented */
#define		GAI_2I1		0x70		/* increment by 1 every two display cycles */



/*
 * The DISP skew (DSK) field in the operation mode register (OMR).
 */
#define		DSK_NS		0x000		/* no skew */
#define		DSK_1		0x100		/* skewed by one memory cycle */
#define		DSK_2		0x200		/* skewed by two memory cycles */
#define		DSK_3		0x300		/* skewed by three memory cycles */



/*
 * The cursor display skew (CSK) field in the operation mode register (OMR).
 */
#define		CSK_NS		0x000		/* no skew */
#define		CSK_1		0x400		/* skewed by one memory cycle */
#define		CSK_2		0x800		/* skewed by two memory cycles */
#define		CSK_3		0xc00		/* skewed by three memory cycles */



/*
 * Different bits and fields in the display control register (DCR).
 */
#define		DCR_ATR		0x00ff		/* attribute control field */
#define		DCR_SE3		0x0300		/* split enable 3 (window) field */
#define		DCR_SE2		0x0c00		/* split enable 2 (lower) field */
#define		DCR_SE0		0x3000		/* split enable 0 (upper) field */
#define		DCR_SE1		(1 << 14)	/* split enable 1 (base) bit */
#define		DCR_DSP		(1 << 15)	/* DISP signal control bit */



/*
 * The split enable 3 (SE3) field in the display control register (DCR).
 */
#define		SE3_DIS		0x000		/* disables the window screen */
#define		SE3_BLA		0x200		/* blanks the window screen */
#define		SE3_ENA		0x300		/* enables the window screen */



/*
 * The split enable 2 (SE2) field in the display control register (DCR).
 */
#define		SE2_DIS		0x000		/* disables the lower split screen */
#define		SE2_BLA		0x800		/* blanks the lower split screen */
#define		SE2_ENA		0xc00		/* enables the lower split screen */



/*
 * The split enable 0 (SE0) field in the display control register (DCR).
 */
#define		SE0_DIS		0x0000		/* disables the upper split screen */
#define		SE0_BLA		0x2000		/* blanks the upper split screen */
#define		SE0_ENA		0x3000		/* enables the upper split screen */



/*
 * Flags in the memory width registers (MWR).
 */
#define		MWR_CHR		(1 << 15)	/* character/graphic flag (character if set) */



/*
 * Fields in the cursor definition register (CDR).
 */
#define		CDR_CM		0xc000		/* cursor mode */



/*
 * The cursor mode (CM) field in the cursor definition register (CDR).
 */
#define		CM_BCM		0x0000		/* block cursor mode */
#define		CM_GCM		0x8000		/* graphic cursor mode */
#define		CM_CCM		0xc000		/* crosshair cursor mode */



/*
 * Bits in the light pen address register (LPAR).
 */
#define		LPAR_CH		(1 << 7)	/* graphic/character screen address (character if set) */



/*
 * Fields in the read write pointer (RWP) and in the drawing pointer (DP).
 */
#define		RWP_DN		0xc000		/* display number */



/*
 * The display number (DN) field of the read write pointer (RWP) and of the
 * drawing pointer (DP).
 */
#define		DN_US		0x0000		/* upper screen */
#define		DN_BS		0x4000		/* base screen */
#define		DN_LS		0x8000		/* lower screen */
#define		DN_WS		0xc000		/* window screen */
