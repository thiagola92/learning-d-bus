# extra 00
This examples shows you how to interact with XDG Desktop Portal.  

After compiling, we need to have a valid Desktop Entry so we can use the portal:  

```bash
# Copy our Desktop Entry to the correct location.
sudo install -D com.thiagola92.desktop /usr/share/applications/

# Copy our application icon to the correct location.
sudo install -D com.thiagola92.svg /home/thiagola92/.local/share/icons/hicolor/scalable/apps/

# Copy our executable to the correct location.
sudo install -D main /home/thiagola92/.local/bin/
```

While we did copy the executable, you don't need to do every time. We just needed an executable and icon so it becomes a valid Desktop Entry.

## xdg desktop portal
It's much more complex than my simple examples before because you need:  

1. A Desktop Entry to use the portal
2. Register yourself at `org.freedesktop.host.portal.Registry`
3. Request a session (which gives you a `Request` object)
4. Wait `Response` signal from `Request` object to know the session
5. Call the method you want passing the session (which gives you a `Request` object)
6. Wait `Response` signal from `Request` object to know answer

Their documentation explains why many methods give you a `Request` object instead of the result:  
https://flatpak.github.io/xdg-desktop-portal/docs/requests.html
