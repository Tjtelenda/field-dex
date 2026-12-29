#pragma once
// Five short stories, each with three authored continuations. The follow-up
// is chosen by the player's actual response, never by its screen position.
enum {Q_KIND,Q_BOLD,Q_STEADY,Q_CURIOUS,Q_PATIENT,Q_RESTLESS,Q_TRAITS,Q_ROUNDS=10};
typedef struct {const char *line[2],*answer[3];uint8_t trait[3];} PartnerPrompt;
#define PQ(a,b,c,d,e,x,y,z) {{a,b},{c,d,e},{Q_##x,Q_##y,Q_##z}}
static const PartnerPrompt stories[][4]={
{
 PQ("A ferry is leaving.","One spot left.","Give it away","Race aboard","Wait for low tide",KIND,RESTLESS,PATIENT),
 PQ("The last passenger","waves you over.","Share a bench","Wait on shore","Try a raft",KIND,PATIENT,BOLD),
 PQ("You made it. Your","hat went flying.","Catch it","Make a new one","Let it sail",RESTLESS,CURIOUS,PATIENT),
 PQ("At low tide a path","appears. Now what?","Try it first","Mark the way","Get the others",BOLD,STEADY,KIND)
},{
 PQ("A storm knocks out","the camp lights.","Dash to fuse box","Tell a story","Start a fire",RESTLESS,KIND,STEADY),
 PQ("A nest is tucked","by the wires.","Build a shelter","Wait for help","Take a closer look",KIND,PATIENT,CURIOUS),
 PQ("A tiny voice joins","your story.","Ask its name","Act out a chase","Let it finish",CURIOUS,RESTLESS,PATIENT),
 PQ("The fire draws a","pair of eyes.","Stand your ground","Offer a snack","Check for tracks",BOLD,KIND,CURIOUS)
},{
 PQ("An old bell hangs","above a ravine.","Ring it","Read the marks","Keep walking",BOLD,CURIOUS,RESTLESS),
 PQ("A second bell rings","back from below.","Call down","Count the echoes","Lower a rope",BOLD,CURIOUS,STEADY),
 PQ("The marks trace a","hidden staircase.","Run up","Test each stair","Sketch a map",RESTLESS,STEADY,CURIOUS),
 PQ("You find a trail of","fallen bells.","Hang them again","Listen for wind","Follow the trail",KIND,PATIENT,RESTLESS)
},{
 PQ("A rival challenges","you to a night run.","Accept at once","Study the course","Wait for the group",BOLD,STEADY,PATIENT),
 PQ("At the bend your","rival stumbles.","Stop to help","Sprint ahead","Signal the judge",KIND,RESTLESS,STEADY),
 PQ("A shortcut crosses","a narrow ridge.","Take the ridge","Stay on course","Watch others try",BOLD,STEADY,PATIENT),
 PQ("One runner has no","partner yet.","Pair up","Race them solo","Invent a relay",KIND,BOLD,CURIOUS)
},{
 PQ("A seed in your bag","starts to glow.","Plant it","Wrap it safely","Race to a friend",CURIOUS,STEADY,RESTLESS),
 PQ("A vine shoots into","the clouds.","Climb it","Watch it grow","Build a ladder",BOLD,PATIENT,STEADY),
 PQ("The bundle begins","to hum.","Hum along","Listen closely","Take it outside",KIND,PATIENT,RESTLESS),
 PQ("Your friend has a","matching seed.","Trade seeds","Compare colors","Grow both slowly",BOLD,CURIOUS,PATIENT)
},{
 PQ("A mountain hut has","one spare hour.","Mend the roof","Try the summit","Take a nap",STEADY,BOLD,PATIENT),
 PQ("Under a loose tile","lies a tiny note.","Decode it","Find its owner","Put it back",CURIOUS,KIND,STEADY),
 PQ("Fog rolls across","the last climb.","Push ahead","Wait for sun","Mark a safe route",BOLD,PATIENT,STEADY),
 PQ("You wake to fresh","snow outside.","Go sledding","Clear the path","Study paw prints",RESTLESS,KIND,CURIOUS)
},{
 PQ("You hear music in","an empty station.","Follow the tune","Dance","Sit and listen",CURIOUS,RESTLESS,PATIENT),
 PQ("A player hides in","the ticket booth.","Ask for a lesson","Leave a tip","Join the song",CURIOUS,KIND,BOLD),
 PQ("A train pulls in.","People applaud.","Take a bow","Get on board","Invite a dancer",BOLD,RESTLESS,KIND),
 PQ("The song fades to","a steady ticking.","Keep the beat","Find the clock","Wait for more",STEADY,CURIOUS,PATIENT)
},{
 PQ("A friend loses a","lucky stone.","Lend yours","Search the trail","Make a plan",KIND,RESTLESS,STEADY),
 PQ("Your stone changes","color in their hand.","Try it again","Let them keep it","See what happens",CURIOUS,KIND,PATIENT),
 PQ("You spot a glint","across the creek.","Jump across","Build a bridge","Wait for low tide",BOLD,STEADY,PATIENT),
 PQ("The map shows two","possible routes.","Split the search","Stay together","Try the wild path",RESTLESS,KIND,BOLD)
},{
 PQ("Your map ends at","a wall of ivy.","Look for a door","Pull it aside","Wait for daylight",CURIOUS,BOLD,PATIENT),
 PQ("A keyhole shaped","like a star glints.","Make a key","Ask a local","Peek through",STEADY,KIND,CURIOUS),
 PQ("A flock scatters","from the leaves.","Follow them","Fix their nest","Stay very still",RESTLESS,KIND,PATIENT),
 PQ("Dawn lights up a","trail of arrows.","Race along it","Copy the pattern","Lead the group",RESTLESS,CURIOUS,BOLD)
},{
 PQ("The village needs","a festival act.","Try a stunt","Gather a choir","Build a float",BOLD,KIND,STEADY),
 PQ("The stage is much","smaller than usual.","Improvise","Practice again","Move outdoors",BOLD,STEADY,RESTLESS),
 PQ("One singer is too","shy to start.","Sing beside them","Give them time","Try a new part",KIND,PATIENT,CURIOUS),
 PQ("A wheel comes off","near the finish.","Roll it by hand","Fix the axle","Turn it into art",RESTLESS,STEADY,CURIOUS)
},{
 PQ("An egg rocks in an","abandoned basket.","Keep it warm","Look for tracks","Watch from afar",KIND,CURIOUS,PATIENT),
 PQ("The basket starts","rolling downhill.","Chase it","Block the slope","Shout a warning",RESTLESS,STEADY,BOLD),
 PQ("The tracks circle","back to your camp.","Draw the trail","Check each tent","Leave food out",CURIOUS,RESTLESS,KIND),
 PQ("A shadow swoops","over the basket.","Stand guard","Stay hidden","Step into view",STEADY,PATIENT,BOLD)
},{
 PQ("A comet will pass","over camp tonight.","Wake your pals","Find a high spot","Set up a camera",BOLD,RESTLESS,STEADY),
 PQ("Only one friend","wants to come.","Bring blankets","Explore the woods","Tell tall tales",KIND,RESTLESS,BOLD),
 PQ("The view is best","from an old tower.","Climb to the top","Check the beams","Wait on the steps",BOLD,STEADY,PATIENT),
 PQ("Your lens catches","a second light.","Follow the light","Zoom in","Watch it drift",RESTLESS,CURIOUS,PATIENT)
}};
#undef PQ
enum {Q_STORIES=sizeof stories/sizeof *stories};
static struct {uint32_t rng;uint16_t used,match;uint8_t arc,branch,round,cursor,rotation,score[Q_TRAITS],style;} pq;
static uint32_t quizRandom(void){
 pq.rng^=pq.rng<<13;pq.rng^=pq.rng>>17;pq.rng^=pq.rng<<5;return pq.rng;
}
static const PartnerPrompt *partnerQuestion(void){return &stories[pq.arc][pq.branch];}
static void quizStory(void){
 int n=quizRandom()%(Q_STORIES-pq.round/2);
 for(int i=0;i<Q_STORIES;i++)if(!(pq.used&(1u<<i))&&!n--){
  pq.used|=1u<<i;pq.arc=i;break;
 }
 pq.branch=0;
}
static void quizStart(uint32_t seed){
 memset(&pq,0,sizeof pq);pq.rng=birthMix(seed)|1u;quizStory();pq.rotation=quizRandom()%3;
}
static const char *quizTrait(void){
 static const char *const names[]={"KIND","BOLD","STEADY","CURIOUS","PATIENT","RESTLESS"};
 return names[pq.style];
}
static const char *quizAffinity(void){
 static const char *const names[]={"HP","ATTACK","DEFENSE","SP ATTACK","SP DEFENSE","SPEED"};
 return names[pq.style];
}
// Each style corresponds to a base stat, not total power. Rank by the
// fraction of the species' own top stat. This keeps hatchlings competitive
// with legendary species. Minor type affinities act as a secondary signal.
static int quizFit(int id,bool requireStrength){
 static const uint8_t typeStyle[]={Q_KIND,Q_BOLD,Q_PATIENT,Q_RESTLESS,Q_KIND,Q_PATIENT,Q_BOLD,Q_CURIOUS,Q_STEADY,Q_RESTLESS,Q_CURIOUS,Q_RESTLESS,Q_STEADY,Q_CURIOUS,Q_BOLD,Q_PATIENT,Q_STEADY,Q_KIND};
 const uint8_t *r=record(id);
 int peak=1,fit=0;
 for(int i=0;i<Q_TRAITS;i++){
  if(r[10+i]>peak)peak=r[10+i];
  fit+=pq.score[i]*r[10+i];
 }
 // A displayed affinity must be a real strength, even on a lucky draw.
 if(requireStrength&&5*r[10+pq.style]<4*peak)return 0;
 int typeFit=0;
 for(int i=3;i<=4;i++)if(r[i]<18&&pq.score[typeStyle[r[i]]]>typeFit)typeFit=pq.score[typeStyle[r[i]]];
 return (fit*4+60*r[10+pq.style])/peak+2*typeFit;
}
static int quizMatch(void){
 int first=quizRandom()%Q_TRAITS;
 pq.style=first;
 for(int i=1;i<Q_TRAITS;i++){
  int k=(first+i)%Q_TRAITS;
  if(pq.score[k]>pq.score[pq.style])pq.style=k;
 }
 // Weighted reservoir over the complete hatch pool. In a near tie both
 // candidates remain possible. Every ten fit points double the weight.
 unsigned total=0;int pick=0;
 for(int i=0;i<442;i++){
  int id=eggSpecies(i),fit=quizFit(id,true);
  if(!fit)continue;
  unsigned weight=(10u+fit%10)<<(fit/10);
  total+=weight;if(quizRandom()%total<weight)pick=id;
 }
 return pick;
}
static int quizPress(bool yes){
 if(pq.match)return pq.match;
 if(!yes){pq.cursor=(pq.cursor+1)%3;return 0;}
 int a=(pq.cursor+pq.rotation)%3;
 pq.score[partnerQuestion()->trait[a]]++;pq.round++;
 if(pq.round==Q_ROUNDS){pq.match=quizMatch();return pq.match;}
 if(pq.branch)quizStory();else pq.branch=a+1;
 pq.cursor=0;pq.rotation=quizRandom()%3;
 return 0;
}
static void partnerQuizDraw(int tick){
 const PartnerPrompt *q=partnerQuestion();
 header("PARTNER QUIZ");
 int n=pq.round<Q_ROUNDS?pq.round:Q_ROUNDS-1;
 for(int j=0;j<Q_ROUNDS;j++){
  int x=5+12*j;
  rect(x,20,10,3,j<n?TEAL:j==n?SUN:DIM);
  if(j==n)rect(x+waveTri(tick/3,8),19,2,5,IVORY);
 }
 pr(29,IVORY,"%s",q->line[0]);pr(40,IVORY,"%s",q->line[1]);
 for(int j=0;j<3;j++){
  int y=54+j*20;bool chosen=j==pq.cursor;
  rect(3,y,122,17,chosen?SUN:DIM);
  if(chosen)text(5+waveTri(tick/5,2),y+5,">",1,BG);
  text(15,y+5,q->answer[(j+pq.rotation)%3],1,chosen?BG:IVORY);
 }
 keysBar("Next","Select");
}
