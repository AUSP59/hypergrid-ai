import json, urllib.request
def post(url, obj):
    data = json.dumps(obj).encode('utf-8')
    req = urllib.request.Request(url, data=data, headers={'Content-Type':'application/json'})
    return json.loads(urllib.request.urlopen(req).read().decode('utf-8'))

print(post('http://localhost:8080/version', {}))
print(post('http://localhost:8080/astar', {"map":"W=7 H=7\n.......\n", "start":[0,0], "goal":[3,-3]}))
print(post('http://localhost:8080/cbs', {"map":"W=7 H=7\n.......\n","agents":{"agents":[{"start":{"q":0,"r":0},"goal":{"q":3,"r":-3}},{"start":{"q":1,"r":0},"goal":{"q":4,"r":-4}}]}}))
