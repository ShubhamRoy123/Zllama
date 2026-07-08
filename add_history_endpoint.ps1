# Add /history endpoint to main.cpp
$file = "src/main.cpp"
$content = Get-Content $file -Raw

# Add history endpoint after queue-status in online mode
$historyEndpointCode = @'
            server.Get("/history", [&](const httplib::Request& req, httplib::Response& res) {
                std::string sid = ensure_session_id(req);
                std::lock_guard<std::mutex> lock(history_mutex);
                std::ostringstream body;
                body << "{\"session_id\":\"" << json_escape(sid) << "\",\"messages\":[";
                if (histories.find(sid) != histories.end()) {
                    bool first = true;
                    for (const auto& msg : histories[sid]) {
                        if (!first) body << ",";
                        first = false;
                        body << "{\"role\":\"" << json_escape(msg.first) << "\",\"content\":\"" << json_escape(msg.second) << "\"}"; 
                    }
                }
                body << "]}";
                apply_server_headers(res, sid);
                res.set_content(body.str(), "application/json");
            });
'@

# Insert after first queue-status (online API mode)
$pattern1 = 'server\.Get\("/queue-status".*?\}\);'
if ($content -match $pattern1) {
    $match = $matches[0]
    $replacement = $match + "`n" + $historyEndpointCode
    $content = $content -replace [regex]::Escape($pattern1), $replacement.Replace('$', '$$'), 1
    Write-Host "Added /history endpoint to online API mode"
}

Set-Content $file $content
Write-Host "File updated successfully"
