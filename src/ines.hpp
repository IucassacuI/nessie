#ifndef INES
#define INES
#include <cstdio>

enum {
	HORIZONTAL,
	VERTICAL
};

enum {
	PAL,
	NTSC
};

enum {
	NONE,
	MMC1,
	CNROM,
	UNROM,
	MMC3,
	MMC5,
	FFE_F4XXX,
	AOROM,
	FFE_F3XXX,
	MMC2,
	MMC4,
	COLORDREAMS,
	FFE_F6XXX,
	CPROM,
	HUNDRED_IN_ONE,
	BANDAI,
	FFE_F8XXX,
	JALECO,
	NAMCOT,
	DISKSYSTEM,
	VRC4A,
	KONAMI_VRC2A,
	VRC2A,
	VRC6,
	VRC4B,
	G101 = 32,
	TAITO,
	NINA,
	TANGEN = 64,
	H3001,
	GNROM,
	SUNSOFT3,
	SUNSOFT4,
	SUNSOFT5,
	CAMERICA = 71,
	IREM_74HC161 = 78,
	NINA3,
	NINA6 = 81,
	HK_SF3 = 91
};

class iNES {
	FILE *fp;
	int prg_rom_size;
	int chr_rom_size;
	int orientation;
	int prg_ram_size;
	int mapper_type;
	int tv_system;
	bool battery;
	bool trainer;
	bool altlayout;
	bool vs_system;
	char *rom, *vrom;
	char trainer_content[512];

	void expect(char c);
	int next(void);
public:
	iNES(char *filename);
	void info(void);
};

#endif
