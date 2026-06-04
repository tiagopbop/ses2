PROJECT_ROOT_FILE=main
PROJECT_BUILD_DIR=out

all:
	mkdir -p ${PROJECT_BUILD_DIR}
	pdflatex -output-directory=${PROJECT_BUILD_DIR} ${PROJECT_ROOT_FILE}.tex
	pdflatex -output-directory=${PROJECT_BUILD_DIR} ${PROJECT_ROOT_FILE}.tex
	mv ${PROJECT_BUILD_DIR}/${PROJECT_ROOT_FILE}.pdf ${PROJECT_ROOT_FILE}.pdf

clean:
	rm -rf ${PROJECT_BUILD_DIR}
