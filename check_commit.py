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
        with open("AGENTS.md", "r") as f:
            content = f.read()
        
        pattern = r"## Commit Message Convention(.*?)(?=\n##|$)"
        match = re.search(pattern, content, re.DOTALL)
        
        if match:
            return match.group(1).strip()
        else:
            return None
    except FileNotFoundError:
        return None

def check_message():
    if COMMIT_MSG.startswith("Merge branch") or COMMIT_MSG.startswith("Merge remote-tracking"):
        print("Skipping lint on merge commits.")
        return

    default_rules = """
    COMMIT RULES:
    1. Format: "<type>: <summary>"
    2. Allowed Types: feat, fix, docs, refactor, test, chore
    3. Punctuation: No period at the end
    4. Length: Summary under 50 chars
    5. Content: Must be meaningful (not "fix stuff")

    EXAMPLES:
    - PASS: "feat: Add user login"
    - FAIL: "added logic." (Missing type, wrong mood, has period)
    """
    
    rules = get_commit_rules() or default_rules

    prompt = f"""
    Rules:
    {rules}

    Commit Message to check: "{COMMIT_MSG}"

    Task: If the message follows all rules, reply ONLY with the word 'PASS'.
    If it fails, explain the violation and provide a refactored version.
    """

    response = requests.post("http://ollama-server:11434/api/generate", 
        json={
            "model": "tinyllama", 
            "prompt": prompt,
            "stream": False,
            "options": {
                "temperature": 0
            }
        })
    
    result = response.json().get("response", "").strip()

    if "PASS" == result.upper()[:4]:
        print("Commit message looks good")
    else:
        print("Commit message does not comply with convention... \n")
        post_comment(result)

def post_comment(feedback):
    url = f"{API_URL}/projects/{PROJECT_ID}/repository/commits/{COMMIT_SHA}/comments"
    headers = {"PRIVATE-TOKEN": TOKEN}
    data = {"note": f"**Commit Message Format Deviation Warning**\n\n{feedback}"}
    requests.post(url, headers=headers, data=data)
    print("See commit comment")

if __name__ == "__main__":
    check_message()