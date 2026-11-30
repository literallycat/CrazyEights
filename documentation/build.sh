mkdir -p build
pandoc Documentation.md -o build/Documentation.pdf --pdf-engine=weasyprint --css=https://example.com
pandoc WorkshopTasks.md -o build/WorkshopTasks.pdf --pdf-engine=weasyprint --css=https://example.com
pandoc ReflectiveSummary.md -o build/ReflectiveSummary.pdf --pdf-engine=weasyprint --css=https://example.com