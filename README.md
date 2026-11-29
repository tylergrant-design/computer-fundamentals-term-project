# Place to store general notes and decisions

## Notes:
* Need to change Process 4 (Request attendance in the doc)
* Should we use the text reader on the capture to get the name or use the class list?
    * What if someone changes their name and the class list is not updated?
    * What if it reads it wrong on the card and now we mess up the name (this will happen much much more than someone changing their name)
    * Should we have a confidence in name similarity? if it is too far off then the student changed their name and it gets rewritten in registered list?
    * I think we should just use the class list to get the names and only scan the banner numbers

## General Decisions:
* made registering students search slow O(n) because registration mode is use much less frequently
* attendance mode / check-in should be fast and that is O(log n) for search
