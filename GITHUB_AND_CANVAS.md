# GitHub and Canvas submission steps

Target repository: https://github.com/kevinnguyen64/Restaurant-management

## GitHub repository access (already granted)

Open https://github.com/apps/chatgpt-codex-connector/installations/select_target
Select the GitHub account `kevinnguyen64`, then authorize access to `Restaurant-management` (or the intended final project repository).
Once the GitHub app has repository access, the assistant can retry uploading the files through the connector. The code and text documentation have been published. The PDF, PowerPoint, and MP4 are separate submission attachments.

## Upload from VS Code on Windows

Open this extracted folder in VS Code, then open Terminal. Run:

    git init
    git branch -M main
    git add .
    git commit -m "CS210 final restaurant management project"
    git remote add origin https://github.com/kevinnguyen64/Restaurant-management.git
    git push -u origin main
    git rev-parse HEAD

If `origin` already exists, replace `git remote add origin ...` with:

    git remote set-url origin https://github.com/kevinnguyen64/Restaurant-management.git

Do not use force-push. If the remote contains unrelated commits, use `git clone` and copy the files into the clone instead.
If Git needs an author identity, set `git config --global user.name` and `git config --global user.email` using your real GitHub account details.

## Canvas final discussion

- Attach exactly one five-page final report: Nguyen_TruongDuy_FinalReport.pdf
- Attach five-slide presentation: Restaurant_Management_Presentation.pdf or .pptx
- Record and attach an <=5-minute video showing actual compilation and execution. The included MP4 is a narrated example with captured output, not a personal live screen recording. Use VIDEO_SCRIPT.md to record a compliant personal video.
- Link the GitHub repository and paste its real full commit SHA.
- Paste the complete `main.cpp` code into the initial Canvas post in formatted code blocks. CANVAS_DISCUSSION_POST.md includes a draft with the code.
- Reply substantively to two classmates based on their actual work. See PEER_REPLY_GUIDE.md for guidance.

GitHub upload does not submit the Canvas discussion for you.