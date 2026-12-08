# Define the variables
main = src/main.c
output = binaries/myNotes.exe

# Compile the program
$(output): $(main) binaries
	echo "hello"
	x86_64-w64-mingw32-gcc -std=c11 -Wall -Wextra -g -mwindows $(main) -o $(output) -luser32 -lgdi32 -ldwmapi -municode -lcomctl32

# Create necessary folders
binaries:
	mkdir binaries

.PHONY: clean
clean:
	rm -f $(output)
	rm -rf binaries
