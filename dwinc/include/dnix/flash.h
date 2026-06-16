/* flash.h */

/*
 * VME-HR1 graphic card colour flash definitions and declarations.
 */
 
#define		MAXCOLOUR	8	/* max number of colour to flash */
#define		MAXFLASH	16	/* max number of flash entries */

/*
 * Structure used with ioctl command.
 */
#define		MIOFLASH	(('m' << 8) | 2)

/*
 * Mouse flash structure.
 */
struct mouseflash {
	unsigned int	index;			/* palette index */
	struct mousecolour {
		unsigned long	time;		/* time period for this colour */
		unsigned int	red;		/* value for colour red */
		unsigned int	green;		/* value for colour green */
		unsigned int	blue;		/* value for colour blue */
	} colour[MAXCOLOUR];
};
