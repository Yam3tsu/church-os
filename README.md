# Church OS
This is an amateur operating system

At the moment it looks like it doesn't do anything. By running it you will only see a "desktop".

This project is a journey in learning how stuff works at lower level. It uses the legacy BIOS and no premade bootloader (no GRUB or similar). So I had to implement the bootloader itself starting from real mode and transitioning into long mode.

At this moment I implemented a minimal hard disk driver, I needed it to load the kernel when the project become bigger than a couple of sectors. I also implemented keyboard interrupts and a minimal graphic driver that I used to render the desktop

I'm doing this just for learning purposes and I'm publishing it to track my progress and to give me a reason to write good code that someone can understand instead of a big mess that that even I won't understand after a few days off.

P.S. The commit messages are written in Italian because I didn't plan on publishing the project when I first started.