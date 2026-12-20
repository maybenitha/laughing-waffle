ifeq ($(strip $(PSL1GHT)),)
$(error "PSL1GHT is not set")
endif
include $(PSL1GHT)/ppu_rules
.RECIPEPREFIX := >

TARGET    := dawn_dodger
TITLE     := Dawn Dodger
APPID     := DAWN00001
CONTENTID := UP0001-$(APPID)_00-0000000000000000
SFOXML    := sfo.xml

CFLAGS  = -O2 -Wall -mcpu=cell $(MACHDEP) -I$(PORTLIBS)/include -I$(PORTLIBS)/include/SDL -I$(PSL1GHT)/ppu/include
LDFLAGS = $(MACHDEP)
LIBS    = -L$(PORTLIBS)/lib -L$(PSL1GHT)/ppu/lib -lSDL -laudio -lrsx -lgcm_sys -lio -lsysutil -lrt -llv2 -lm

all: $(TARGET).elf

main.o: source/main.c
> $(CC) $(CFLAGS) -c $< -o $@

$(TARGET).elf: main.o
> $(CC) $(LDFLAGS) $^ $(LIBS) -o $@

pkg: $(TARGET).elf
> mkdir -p pkg/USRDIR
> $(SELF_NPDRM) $(TARGET).elf pkg/USRDIR/EBOOT.BIN $(CONTENTID)
> $(SFO) --title "$(TITLE)" --appid "$(APPID)" -f $(SFOXML) pkg/PARAM.SFO
> $(PKG) --contentid $(CONTENTID) pkg/ $(TARGET).pkg

clean:
> rm -rf *.o *.elf *.self pkg *.pkg
