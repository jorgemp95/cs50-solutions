SELECT DISTINCT title FROM stars JOIN movies ON stars.movie_id = movies.id WHERE movie_id IN
(SELECT movie_id FROM stars JOIN people ON stars.person_id = people.id WHERE name = 'Bradley Cooper' INTERSECT
SELECT movie_id FROM stars JOIN people ON stars.person_id = people.id WHERE name = 'Jennifer Lawrence');

