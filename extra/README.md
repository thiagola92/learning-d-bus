# extra
After compiling, we need to have a valid Desktop Entry so we can use XDG Desktop Portal:  

```bash
# Copy our Desktop Entry to the correct location.
sudo install -D com.thiagola92.desktop /usr/share/applications/

# Copy our application icon to the correct location.
sudo install -D com.thiagola92.svg /home/thiagola92/.local/share/icons/hicolor/scalable/apps/

# Copy our executable to the correct location.
sudo install -D main /home/thiagola92/.local/bin/
```
