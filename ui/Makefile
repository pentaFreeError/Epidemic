all: pythonInstall

pythonInstall:
	@python_command=$$( \
	    if command -v python3 >/dev/null 2>&1; then \
	        echo "python3"; \
	    elif command -v python >/dev/null 2>&1; then \
	        echo "python"; \
	    else \
	        echo ""; \
	    fi \
	); \
	pip_command=$$( \
	    if command -v pip3 >/dev/null 2>&1; then \
	        echo "pip3"; \
	    elif command -v pip >/dev/null 2>&1; then \
	        echo "pip"; \
	    else \
	        echo ""; \
	    fi \
	); \
	if [ -z "$${python_command}" ]; then \
	    printf "\n[ERROR] Python is not available in your PATH. Please install Python3 to proceed.\n\n"; \
			printf "Ubuntu/Debian :\n"; \
			printf "sudo apt update\nsudo apt install python3\n\n"; \
			printf "Archlinux :\n"; \
			printf "sudo pacman -S python\n\n"; \
	    exit 1; \
	fi; \
	if [ -z "$${pip_command}" ]; then \
	    printf "\n[ERROR] Neither pip nor pip3 is available in your PATH. Please install one of them to proceed.\n\n"; \
			printf "Ubuntu/Debian :\n"; \
			printf "sudo apt update\nsudo apt install python3-pip\n\n"; \
			printf "Archlinux :\n"; \
			printf "sudo pacman -S python-pip\n\n"; \
	    exit 1; \
	fi; \
	printf "[INFO] Using $${python_command} and $${pip_command}\n"; \
	if $${python_command} -c "import tkinter" >/dev/null 2>&1; then \
		printf "[INFO] tkinter is already installed!\n"; \
	else \
		printf "\n[ERROR] You don't have tkinter on your machine. Please install it:\n"; \
		printf "\nDebian/Ubuntu:\n"; \
		printf "sudo apt update\nsudo apt install python3-tk\n\n"; \
		printf "\nArch Linux:\n"; \
		printf "sudo pacman -S tk\n"; \
		exit 1; \
	fi; \
	if $${python_command} -c "import matplotlib" >/dev/null 2>&1; then \
	    printf "[INFO] matplotlib is already installed!\n"; \
	else \
		printf "\n[ERROR] You don't have matplotlib on your machine. Please install it:\n"; \
		printf "\nDebian/Ubuntu:\n"; \
		printf "sudo apt update\nsudo apt install python3-matplotlib\n\n"; \
		printf "\nArch Linux:\n"; \
		printf "sudo pacman -S python-matplotlib\n"; \
		exit 1; \
	fi; \

.PHONY: all pythonInstall
