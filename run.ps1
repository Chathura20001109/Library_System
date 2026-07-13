# Run the Library Management System in a Docker container
Write-Host "Starting Library Management System inside Docker container..." -ForegroundColor Cyan
docker run -it --rm -v "${PWD}:/app" -w /app bmad-agent:latest make run
