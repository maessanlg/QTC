prog:libqtc
	make -f makeprog

libqtc:
	make -f makelib

clean:
	make -f makelib clean

cleanall:
	make -f makelib cleanall
	make -f makeprog cleanall
