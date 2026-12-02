# Branch naming and pull requests

Issue #31.

Pull main, then make the branch:

git checkout main
git pull
git checkout -b sprint1/equipment

Our branches so far are sprint0/build-and-test and sprint0/google-test, so this one is sprint1/equipment. The slides also showed names like feature/add-login, bugfix/order-total, and test/product-validation. Each branch should be one change.

Put the code and tests on the branch, then open a pull request into main. In the pull request, write Closes #4. Someone on the team approves it on GitHub before it gets merged.

## Pre-release review

Before publishing each Project 5 release, notify all current project teammates in Discord and ask them to review the release candidate. Include the candidate tag or commit, the release draft or PR, and the matching CI and test results. [Discord #project-5](https://discord.com/channels/1546915666207051836/1551781938086412308)

Give teammates time to review and follow the GitHub approval workflow above before publishing.
