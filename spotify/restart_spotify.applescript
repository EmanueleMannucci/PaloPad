on run {input, parameters}
	set errorText to ""
	
	-- 0) also open "Salta Pubblicita Spotify" (the ad skipping app) in the background, if it is not open yet
	try
		if application "Salta Pubblicita Spotify" is not running then launch application "Salta Pubblicita Spotify"
	end try
	
	-- 1) close Spotify completely, if it is open
	if application "Spotify" is running then
		tell application "Spotify" to quit
		repeat 50 times -- 5 seconds at most
			if application "Spotify" is not running then exit repeat
			delay 0.1
		end repeat
	end if
	
	-- 2) open it again without bringing it to the front
	try
		launch application "Spotify"
	on error msg
		set errorText to "launch: " & msg
	end try
	repeat 30 times -- wait for it to start (3 seconds at most)
		if application "Spotify" is running then exit repeat
		delay 0.1
	end repeat
	
	-- plan B: if it did not start, let the Finder open it
	if application "Spotify" is not running then
		try
			tell application "Finder" to open application file id "com.spotify.client"
		on error msg
			set errorText to errorText & " | Finder: " & msg
		end try
	end if
	
	-- 3) as soon as Spotify answers, press play (15 seconds at most)
	set isPlaying to false
	repeat 75 times
		delay 0.2
		try
			tell application "Spotify"
				play
				if player state is playing then
					set isPlaying to true
					exit repeat
				end if
			end tell
		on error msg
			set lastError to msg
		end try
	end repeat
	
	-- if something went wrong, show the reason in a notification
	if not isPlaying then
		if application "Spotify" is not running then set errorText to errorText & " | Spotify did not start"
		display notification errorText with title "Restart Spotify: it did not work"
	end if
	
	return input
end run
