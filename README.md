# Semester project LaTeX template

- main.tex assembles the report and generates the table of contents and Literature section.
- cover.tex contains the cover fields and layout.
- sections/ contains one file per numbered report section.
- references.bib contains the BibTeX entries.

Edit the cover fields and replace the bracketed prompts. Keep the key words at the end of the introduction. Rename the subsections to match your project specification.

Replace the sample entry in references.bib and use \cite{your-key} wherever you use a source. Cite every bibliography entry in the text and cite borrowed images in their captions. The current-state section includes a commented figure example. References are numbered in order of first citation.

## Compile

Upload the project files to Overleaf with the folder structure intact, select main.tex as the main document, and use pdfLaTeX. For a local build, open a terminal in this folder and run the following commands. The TeX installation needs the newtx package.

~~~sh
pdflatex main.tex
bibtex main
pdflatex main.tex
pdflatex main.tex
~~~
