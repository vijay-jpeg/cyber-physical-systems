import os
import requests
import re

COMMIT_MSG = os.getenv("CI_COMMIT_MESSAGE")
PROJECT_ID = os.getenv("CI_PROJECT_ID")
COMMIT_SHA = os.getenv("CI_COMMIT_SHA")
API_URL = os.getenv("CI_API_V4_URL")
TOKEN = os.getenv("GITLAB_COMMIT_TOKEN") 

def get_commit_rules():
    try:
        with open("AGENT.md", "r") as f:
            content = f.read()
        
        pattern = r"## Commit Message Convention(.*?)(?=\n##|$)"
        match = re.search(pattern, content, re.DOTALL)
        
        if match:
            return match.group(1).strip()
        else:
            return "Follow standard git commit conventions."
    except FileNotFoundError:
        return "No rules found."

def check_message():
    rules = get_commit_rules()
    
    response = requests.post("http://ollama-server:11434/api/generate", 
        json={
            "model": "tinyllama", 
            "prompt": f"You are a git expert. Check this commit against these rules {rules}. If it's good, say 'PASS'. If bad, refactor the message to fit the rules",
            "stream": False
        })
    
    result = response.json().get("response", "")

    if "PASS" not in result.upper():
        print("Commit message does not comply with convention... \n")
        post_comment(result)
    
    else: print("Commit message looks good")

def post_comment(feedback):
    url = f"{API_URL}/projects/{PROJECT_ID}/repository/commits/{COMMIT_SHA}/comments"
    headers = {"PRIVATE-TOKEN": TOKEN}
    data = {"note": f"**Commit Message Lint Warning**\n\n{feedback}"}
    requests.post(url, headers=headers, data=data)
    print("See commit comment")

if __name__ == "__main__":
    check_message()