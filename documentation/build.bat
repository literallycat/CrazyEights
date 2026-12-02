@echo off
pandoc Documentation.md -o build/04_Supporting_Document.pdf --pdf-engine=weasyprint --css=https://example.com
pandoc WorkshopTasks.md -o build/02_Technical_Workshop_Tasks.pdf --pdf-engine=weasyprint --css=https://example.com
pandoc ReflectiveSummary.md -o build/05_Reflective_Learning_Summary.pdf --pdf-engine=weasyprint --css=https://example.com