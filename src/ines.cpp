#include <cstdio>
#include <cerrno>
#include <cstdlib>
#include "ines.hpp"

void iNES::expect(char c){
	int crom = std::fgetc(this->fp);

	if(crom == -1){
		if(std::feof(this->fp)){
			std::fprintf(stderr, "ROM inválida. EOF inesperado.\n");
			std::abort();
		}
	}

	if(crom != c) {
		std::fprintf(stderr, "ROM inválida. Esperava %x, mas obteve %x.\n", c, crom);
		std::abort();
	}
}

int iNES::next(void){
	int crom = std::fgetc(this->fp);

	if(crom == -1){
		if(std::feof(this->fp)){
			std::fprintf(stderr, "ROM inválida. EOF inesperado.\n");
			std::abort();
		}
	}

	return crom;
}

iNES::iNES(char *filename){
	this->fp = fopen(filename, "rb");

	if(this->fp == nullptr){
		perror("Erro ao ler ROM");
		std::abort();
	}

	expect('N');
	expect('E');
	expect('S');
	expect(0x1A);

	this->prg_rom_size = next() * 16;
	this->chr_rom_size = next() * 8;

	this->rom  = (char *) std::calloc(this->prg_rom_size, 1024);
	this->vrom = (char *) std::calloc(this->chr_rom_size, 1024);

	int flags6 = next();

	if((flags6 & 1) == 0)
		this->orientation = HORIZONTAL;
	else
		this->orientation = VERTICAL;

	if((flags6 & 0b10) >> 1 == 1)
		this->battery = true;
	else
		this->battery = false;

	if((flags6 & 0b100) >> 2 == 1)
		this->trainer = true;
	else
		this->trainer = false;

	if((flags6 & 0b1000) >> 3 == 1)
		this->altlayout= true;
	else
		this->altlayout = false;

	this->mapper_type = (flags6 & 0b11110000) >> 4;

	int flags7 = next();

	if((flags7 & 1) == 1)
		this->vs_system = true;
	else
		this->vs_system = false;

	this->mapper_type |= (flags7 & 0b11110000);

	this->prg_ram_size = 8 * next();

	if(this->prg_ram_size == 0)
		this->prg_ram_size = 8;

	if((next() & 1) == 1)
		this->tv_system = PAL;
	else
		this->tv_system = NTSC;

	for(int i = 0; i < 6; i++)
		next();

	if(this->trainer){
		if(std::fread(this->trainer_content, 1, 512, this->fp) != 512){
			std::fprintf(stderr, "EOF inesperado.\n");
			std::abort();
		}
	}

	if(std::fread(this->rom, 1, this->prg_rom_size * 1024, this->fp) != this->prg_rom_size * 1024){
		std::fprintf(stderr, "EOF inesperado.\n");
		std::abort();
	}

	if(std::fread(this->vrom, 1, this->chr_rom_size * 1024, this->fp) != this->chr_rom_size * 1024){
		std::fprintf(stderr, "EOF inesperado.\n");
		std::abort();
	}

	std::puts("ok.");
}

void iNES::info(void){
	std::printf("PRG ROM: %d kilobytes.\n", this->prg_rom_size * 16);
	std::printf("CHR ROM: %d kilobytes.\n", this->chr_rom_size * 16);

	if(this->orientation == HORIZONTAL)
		std::puts("Horizontal.");
	else
		std::puts("Vertical.");

	std::printf("Bateria: ");

	if(this->battery)
		std::puts("Sim.");
	else
		std::puts("Não.");

	std::printf("Trainer: ");

	if(this->trainer)
		std::puts("Sim.");
	else
		std::puts("Não.");

	std::printf("Layout alternativo: ");

	if(this->altlayout)
		std::puts("Sim.");
	else
		std::puts("Não.");

	std::printf("VS. System: ");

	if(this->vs_system)
		std::puts("Sim.");
	else
		std::puts("Não.");

	std::printf("PRG RAM: %d kilobytes.\n", this->prg_ram_size);

	std::printf("TV: ");

	if(this->tv_system == NTSC)
		std::puts("NTSC.");
	else
		std::puts("PAL.");

	std::printf("Mapper: ");

	switch(this->mapper_type){
	case NONE:
		std::puts("Nenhum.");
		break;
	case MMC1:
		std::puts("Nintendo MMC1.");
		break;
	case CNROM:
		std::puts("CNROM.");
		break;
	case UNROM:
		std::puts("UNROM.");
		break;
	case MMC3:
		std::puts("Nintendo MMC3.");
		break;
	case MMC5:
		std::puts("Nintendo MMC5.");
		break;
	case FFE_F4XXX:
		std::puts("Front Fareast.");
		break;
	case AOROM:
		std::puts("AOROM.");
		break;
	case FFE_F6XXX:
		std::puts("Front Fareast.");
		break;
	case CPROM:
		std::puts("CPROM.");
		break;
	case HUNDRED_IN_ONE:
		std::puts("100-in-1.");
		break;
	case BANDAI:
		std::puts("Bandai FGC.");
		break;
	case FFE_F8XXX:
		std::puts("Front Fareast.");
		break;
	case JALECO:
		std::puts("Jaleco SS88006.");
		break;
	case NAMCOT:
		std::puts("Namcot 106.");
		break;
	case DISKSYSTEM:
		std::puts("Nintendo DiskSystem.");
		break;
	case VRC4A:
		std::puts("Konami VRC4a.");
		break;
	case KONAMI_VRC2A:
	case VRC2A:
		std::puts("Konami VRC2a.");
		break;
	case VRC6:
		std::puts("Konami VCR6.");
		break;
	case VRC4B:
		std::puts("Konami VCR4b.");
		break;
	case G101:
		std::puts("Irem G-101.");
		break;
	case TAITO:
		std::puts("Taito TC0190/TC0350.");
		break;
	case NINA:
		std::puts("Nina-1.");
		break;
	case TANGEN:
		std::puts("Tangen RAMBO-1.");
		break;
	case H3001:
		std::puts("Irem H-3001.");
		break;
	case SUNSOFT3:
		std::puts("SunSoft3.");
		break;
	case SUNSOFT4:
		std::puts("SunSoft4.");
		break;
	case SUNSOFT5:
		std::puts("SunSoft5.");
		break;
	case CAMERICA:
		std::puts("Camerica.");
		break;
	case IREM_74HC161:
		std::puts("IREM 74HC161/32.");
		break;
	case NINA3:
		std::puts("AVE Nina-3.");
		break;
	case NINA6:
		std::puts("AVE Nina-6.");
		break;
	case HK_SF3:
		std::puts("HK-SF3.");
		break;
	}
}
