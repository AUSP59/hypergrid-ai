from locust import HttpUser, task, between
class HGUser(HttpUser):
    wait_time = between(0.1, 0.5)
    @task
    def astar(self):
        self.client.post("/astar", json={"start":[0,0],"goal":[20,20],"width":50,"height":50})
