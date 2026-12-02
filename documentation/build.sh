mkdir -p build/01_Interactive_Application/Number_Guessing_Engine
mkdir -p build/01_Interactive_Application/CrazyEights
rsync -av --exclude="documentation/build/" --exclude="cmake-build-debug" ../* build/01_Interactive_Application/CrazyEights
pandoc Documentation.md -o build/04_Supporting_Document.pdf --pdf-engine=weasyprint --css=https://example.com
pandoc WorkshopTasks.md -o build/02_Technical_Workshop_Tasks.pdf --pdf-engine=weasyprint --css=https://example.com
pandoc ReflectiveSummary.md -o build/05_Reflective_Learning_Summary.pdf --pdf-engine=weasyprint --css=https://example.com
git clone https://github.com/literallycat/NumberGuessingEngine build/01_Interactive_Application/Number_Guessing_Engine
cp Gameplay_Video.mp4 build/01_Interactive_Application/CrazyEights/
