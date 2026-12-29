-- Skip Spotify Free ads (macOS)
-- Stays open in the background and checks Spotify every 0.3 seconds.
-- When an ad starts (code "spotify:ad") it closes Spotify at once, opens it again hidden
-- without changing the active window, and presses play until the music starts again.
-- Writes what happens to ~/Library/Logs/SkipSpotifyAds.log.
-- It must be compiled as a "stay open" app (osacompile -s): install.sh does it.

property recentRestarts : {} -- times of the latest restarts (loop protection: 3 per minute at most)
property lastUrl : ""

on run
	writeLog("Started")
	-- check the permission to control Spotify right away
	if application "Spotify" is running then
		try
			tell application "Spotify" to set currentState to (player state as text)
			writeLog("Permission to control Spotify OK (state: " & currentState & ")")
		on error msg number n
			writeLog("ERROR, permission to control Spotify: " & msg & " (" & n & ")")
		end try
	else
		writeLog("Spotify is not open")
	end if
end run

on idle
	try
		if application "Spotify" is running then
			tell application "Spotify" to set trackUrl to spotify url of current track
			if trackUrl is not lastUrl then
				set lastUrl to trackUrl
				writeLog("Track: " & trackUrl)
			end if
			if trackUrl starts with "spotify:ad" then restartIfAllowed()
		end if
	on error msg number n
		writeLog("ERROR: " & msg & " (" & n & ")")
		return 2
	end try
	return 0.3 -- check again in 0.3 seconds
end idle

on restartIfAllowed()
	set currentTime to current date
	set keptTimes to {}
	repeat with i from 1 to count of recentRestarts
		set t to item i of recentRestarts
		if (currentTime - t) < 60 then set end of keptTimes to t
	end repeat
	set recentRestarts to keptTimes
	if (count of recentRestarts) >= 3 then
		writeLog("Already 3 restarts in the last minute: skipping")
		return
	end if
	set end of recentRestarts to currentTime
	writeLog("Ad detected: restarting Spotify")
	restartSpotify()
end restartIfAllowed

on restartSpotify()
	-- 1) close Spotify at once (without waiting for the normal quit)
	do shell script "killall Spotify >/dev/null 2>&1; for i in $(seq 1 40); do pgrep -xq Spotify || break; sleep 0.05; done; pgrep -xq Spotify && killall -9 Spotify; true"
	
	-- wait until macOS also sees it as closed (not only the process): 2 seconds at most
	repeat 40 times
		if application "Spotify" is not running then exit repeat
		delay 0.05
	end repeat
	
	-- 2) open it again hidden and in the background (-g does not bring it to the front, -j keeps it hidden).
	--    If macOS refuses because Spotify is still closing (error -600), try again every 0.2 s.
	set reopened to false
	repeat 15 times
		try
			do shell script "open -gj -a Spotify"
			set reopened to true
			exit repeat
		on error
			delay 0.2
		end try
	end repeat
	if not reopened then
		writeLog("ERROR: macOS did not reopen Spotify for 3 seconds")
		return
	end if
	
	-- 3) press play every 0.1 s until the music starts again (15 seconds at most)
	set startTime to current date
	repeat 150 times
		try
			tell application "Spotify"
				if player state is playing then
					my writeLog("Spotify is playing again")
					return
				end if
				play
			end tell
		end try
		delay 0.1
	end repeat
	writeLog("Spotify did not start again within 15 s")
end restartSpotify

on writeLog(logText)
	try
		set file_ to (POSIX path of (path to home folder)) & "Library/Logs/SkipSpotifyAds.log"
		set timeText to do shell script "date '+%H:%M:%S'"
		do shell script "echo " & quoted form of (timeText & "  " & logText) & " >> " & quoted form of file_
	end try
end writeLog
