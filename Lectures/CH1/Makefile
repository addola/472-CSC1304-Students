LATEX_MAKER=latexmk
TEX=pdflatex
BIB=bibtex
UNAME_S := $(shell uname)
PDF_VIEWER=evince
ifeq ($(UNAME_S),Linux)
	PDF_VIEWER=evince
endif

ifeq ($(UNAME_S),Darwin)
	PDF_VIEWER=open
endif


TEX_PARAMS=-pdf -shell-escape -interaction=nonstopmode -file-line-error

MAIN_TEX_FILE=slides

all:
	$(LATEX_MAKER) $(TEX_PARAMS) $(MAIN_TEX_FILE).tex

view:
	$(PDF_VIEWER) $(MAIN_TEX_FILE).pdf

clean:

	rm -rf _minted-paper/ _minted-slides
	latexmk -C
