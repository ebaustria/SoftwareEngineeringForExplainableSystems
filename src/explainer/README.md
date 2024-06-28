# explainer package
<p>
This is the explainer package containing the explainer_server which answers 
requests from the user and parses the response from the hospital server.
</p>

## Data-Types
### User-Explainer-Request
int8 request_type: Specifies the request type, 0 = What are you currently doing, 1 = What was your last task?, ...
int8 permission_type: Specified the permission type: 0 = doctor (all), 1 = nurse (less), 2 = visitor (nearly nothing)

### User-Explainer-Response
string response_data: The data sent back to the user or the server encoded as JSON!