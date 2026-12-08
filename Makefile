# Define the variables
sourcedir = src
outputdir = binaries

main = $(sourcedir)/main.c
output = $(outputdir)/myNotes.exe

# Build the executable
$(output): $(main) binaries obj/Resource.o
	x86_64-w64-mingw32-gcc -std=c11 -Wall -Wextra -g -mwindows $(main) -o "$@" -luser32 -lgdi32 -ldwmapi -municode -lcomctl32 -Iinclude obj/Resource.o

# Build the Resources
obj/Resource.o: obj res/resources.rc res/myNotes.manifest
	x86_64-w64-mingw32-windres -i res/resources.rc -o obj/Resource.o

# Create binaries folder
binaries:
	mkdir binaries

obj:
	mkdir obj

.PHONY: clean
clean:
	rm -f $(output)
	rm -rf binaries
	rm -rf obj
